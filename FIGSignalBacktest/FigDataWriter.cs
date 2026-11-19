using System.Text;
using System.Buffers.Binary;
namespace FIGSignalBacktest;

// FIGDATA v1 for scalar/text data; v2 adds DictionaryJson=5 and StructuredPanel=3.
// v3 keeps those descriptors and replaces each data region with a block index.
public sealed class FigDataWriter : IDisposable
{
    private sealed class Column(string name, uint type, uint role, uint display, long count)
    {
        public string Name = name; public uint Type = type, Role = role, Display = display, Color;
        public long Offset, Size, Written, ValidityOffset, DictionaryOffset, DictionarySize, NameOffset;
        public bool Missing; public byte[] Validity = new byte[checked((int)((count + 7) / 8))];
        public MemoryStream Buffer = new(8192);
        public Dictionary<string, uint> Codes = new(StringComparer.Ordinal); public List<string> Dictionary = [];
        public readonly List<Block> Blocks = [];
        public bool BlockHasValid;
    }
    private readonly record struct Block(ulong First, ulong Offset, uint Rows, uint Bytes, uint Encoding);
    private readonly FileStream stream; private readonly BinaryWriter writer;
    private readonly List<Column> columns = []; private string[] numeric = [], text = [];
    private readonly long count; private readonly uint interval; private readonly string collection;
    private long rows, first, last, dataEnd; private bool finished;
    private bool expanded;
    private readonly bool compact;
    private readonly byte[] runBuffer = new byte[FigDataBlockCodec.Rows * 12];
    private readonly byte[] xorBuffer = new byte[FigDataBlockCodec.Rows * 12];
    private readonly byte[] integerBuffer = new byte[FigDataBlockCodec.Rows * 12];
    private readonly Dictionary<string, Column> studyColumns = new(StringComparer.Ordinal);
    public FigDataWriter(string path, long count, int interval, string collection, int formatVersion = 3)
    {
        if (count <= 0 || count > int.MaxValue) throw new ArgumentException("Invalid FIGDATA row count");
        if (formatVersion is not (2 or 3)) throw new ArgumentException("FIGDATA version must be 2 (legacy auto v1/v2) or 3.");
        compact = formatVersion == 3;
        this.count = count; this.interval = checked((uint)interval); this.collection = collection;
        stream = new FileStream(path, FileMode.Create, FileAccess.ReadWrite, FileShare.None); writer = new(stream, Encoding.UTF8, true); writer.Write(new byte[128]);
    }
    private void Initialize(StudyRow row)
    {
        void Add(string name, uint type, uint role, uint display = 0) => columns.Add(new(name, type, role, display, count));
        Add("Id", 1, 8); Add("DataSetId", 1, 8); Add("RawTime", 1, 1); Add("Open", 2, 2); Add("High", 2, 3); Add("Low", 2, 4); Add("Close", 2, 5); Add("Volume", 1, 6);
        Add("SignalColor", 3, 8); Add("PriceBarColor", 3, 9); Add("BackgroundColor", 3, 10);
        numeric = row.Numbers.Keys.ToArray(); text = row.Text.Keys.ToArray();
        foreach (var name in numeric)
        {
            bool overlay = collection == "LADX2" && name is "LADX2_PriceMA" or "LADX2_GuideMA" or "LADX2_GuideUB" or "LADX2_GuideLB";
            Add(name, 2, 7, overlay ? 1u : 2u); if (overlay) columns[^1].Color = name == "LADX2_PriceMA" ? 0xFF90EE90u : 0xFFEE82EEu;
        }
        foreach (var name in text) Add(name, row.JsonColumns.Contains(name) ? 5u : 4u, 7, row.JsonColumns.Contains(name) ? 3u : 0u);
        dataEnd = compact ? 128 : 128 + 128L * columns.Count;
        foreach (var c in columns) { c.Offset = dataEnd; c.Size = count * (c.Type is 1 or 2 ? 8 : 4); if (!compact) dataEnd = checked(dataEnd + c.Size); }
        foreach (var c in columns.Skip(11)) studyColumns.Add(c.Name, c);
    }
    private void EnsureColumn(string name, uint type)
    {
        if (studyColumns.TryGetValue(name, out var existing))
        {
            if (existing.Type != type) throw new InvalidDataException("FIGDATA study type changed: " + name);
            return;
        }
        if (columns.Take(11).Any(c => c.Name == name)) throw new InvalidDataException("Reserved FIGDATA column: " + name);
        var column = new Column(name, type, 7, type == 5 ? 3u : type == 4 ? 0u : 2u, count)
        {
            Offset = dataEnd, Size = checked(count * (type == 2 ? 8 : 4)),
            Written = checked(rows * (type == 2 ? 8 : 4)), Missing = rows > 0
        };
        // Earlier rows are sparse zero-filled data with unset validity bits.
        if (!compact) dataEnd = checked(dataEnd + column.Size);
        else for (long start = 0; start < rows; start += FigDataBlockCodec.Rows)
            column.Blocks.Add(new((ulong)start, 0, (uint)Math.Min(FigDataBlockCodec.Rows, rows - start), 0, FigDataBlockCodec.Null));
        columns.Add(column); studyColumns.Add(name, column); expanded = true;
    }
    private void Flush(Column c)
    {
        if (c.Buffer.Length == 0) return;
        if (!compact) { stream.Position = c.Offset + c.Written; c.Buffer.WriteTo(stream); }
        else
        {
            int stride = c.Type <= 2 ? 8 : 4;
            uint encoding = FigDataBlockCodec.Null;
            ReadOnlySpan<byte> payload = c.BlockHasValid
                ? FigDataBlockCodec.Encode(c.Buffer.GetBuffer().AsSpan(0, (int)c.Buffer.Length), c.Type, runBuffer, xorBuffer, integerBuffer, out encoding)
                : ReadOnlySpan<byte>.Empty;
            c.Blocks.Add(new((ulong)(c.Written / stride), payload.IsEmpty ? 0 : (ulong)stream.Position,
                (uint)(c.Buffer.Length / stride), (uint)payload.Length, encoding));
            writer.Write(payload);
        }
        c.Written += c.Buffer.Length; c.Buffer.SetLength(0); c.BlockHasValid = false;
    }
    private void Append(int index, long value, bool valid = true)
    { Span<byte> bytes = stackalloc byte[8]; BinaryPrimitives.WriteInt64LittleEndian(bytes, value); Append(index, bytes, valid); }
    private void Append(int index, double value, bool valid = true) => Append(index, BitConverter.DoubleToInt64Bits(value), valid);
    private void Append(int index, uint value, bool valid = true)
    { Span<byte> bytes = stackalloc byte[4]; BinaryPrimitives.WriteUInt32LittleEndian(bytes, value); Append(index, bytes, valid); }
    private void Append(int index, ReadOnlySpan<byte> bytes, bool valid = true)
    {
        var c = columns[index]; c.Buffer.Write(bytes);
        if (valid) { c.Validity[rows / 8] |= (byte)(1 << (int)(rows % 8)); c.BlockHasValid = true; } else c.Missing = true;
        if (c.Buffer.Length >= (compact ? FigDataBlockCodec.Rows * (c.Type <= 2 ? 8 : 4) : 8192)) Flush(c);
    }
    public void Write(StudyRow row)
    {
        if (finished || rows >= count) throw new InvalidOperationException("Too many FIGDATA rows");
        if (row.JsonColumns.Any(name => !row.Text.ContainsKey(name)))
            throw new InvalidDataException("JSON column has no payload.");
        if (columns.Count == 0) Initialize(row);
        foreach (var name in row.Numbers.Keys) EnsureColumn(name, 2);
        foreach (var name in row.Text.Keys) EnsureColumn(name, row.JsonColumns.Contains(name) ? 5u : 4u);
        var p = row.Price; if (rows > 0 && p.Time <= last) throw new InvalidDataException("FIGDATA timestamps must increase");
        if (rows == 0) first = p.Time; last = p.Time;
        Append(0, (long)p.Id); Append(1, (long)p.DataSetId); Append(2, p.Time);
        Append(3, p.Open); Append(4, p.High); Append(5, p.Low); Append(6, p.Close); Append(7, p.Volume);
        bool colors = collection == "LADX2"; uint color = 0, background = 0;
        if (colors)
        {
            double Value(string key) => row.Numbers.GetValueOrDefault(key) ?? 0;
            double side = Value("LADX2_SIDE"); color = Math.Abs(side - 1.1) < 1e-9 ? 0xFF228B22u : Math.Abs(side - 1.2) < 1e-9 ? 0xFFBEBE00u : 0xFFFFFFFFu;
            double trend = Value("MarketTrend_READY") == 1 ? Value("MarketTrend") : 0; background = trend > 0 ? 0xFF00280Au : trend < 0 ? 0xFF28000Au : 0xFF000000u;
        }
        Append(8, color, colors); Append(9, color, colors); Append(10, background, colors);
        for (int index = 11; index < columns.Count; index++)
        {
            var c = columns[index];
            if (c.Type == 2)
            {
                var v = row.Numbers.GetValueOrDefault(c.Name);
                Append(index, v ?? 0, v.HasValue);
            }
            else if (row.Text.TryGetValue(c.Name, out var value))
            {
                if (!c.Codes.TryGetValue(value, out var code))
                {
                    if (c.Type == 5)
                    {
                        using var document = System.Text.Json.JsonDocument.Parse(value);
                        if (document.RootElement.ValueKind is not (System.Text.Json.JsonValueKind.Object or System.Text.Json.JsonValueKind.Array))
                            throw new InvalidDataException("JSON study payload must be an object or array: " + c.Name);
                    }
                    code = checked((uint)c.Dictionary.Count); c.Codes.Add(value, code); c.Dictionary.Add(value);
                }
                Append(index, code);
            }
            else Append(index, 0u, false);
        }
        rows++;
    }
    public void Finish()
    {
        if (finished || rows != count) throw new InvalidOperationException("Incomplete FIGDATA row count");
        foreach (var c in columns) Flush(c);
        if (compact) dataEnd = stream.Position;
        else stream.Position = dataEnd;
        // A larger descriptor table cannot overwrite existing column data.
        // FIGDATA v1 explicitly stores its offset in the header.
        long descriptorsOffset = compact || expanded ? dataEnd : 128;
        if (expanded || compact)
        {
            var ordered = columns.Take(11).Concat(columns.Skip(11).OrderBy(c => c.Type).ThenBy(c => c.Name, StringComparer.Ordinal)).ToArray();
            columns.Clear(); columns.AddRange(ordered);
            stream.Position = checked(descriptorsOffset + 128L * columns.Count);
        }
        using var strings = new MemoryStream();
        foreach (var c in columns)
        {
            if (compact)
            {
                c.Offset = stream.Position; c.Size = c.Blocks.Count * 32L;
                foreach (var block in c.Blocks)
                {
                    writer.Write(block.First); writer.Write(block.Offset); writer.Write(block.Rows);
                    writer.Write(block.Bytes); writer.Write(block.Encoding); writer.Write(0u);
                }
            }
            if (c.Missing) { c.ValidityOffset = stream.Position; writer.Write(c.Validity); }
            if (c.Type is 4 or 5) { c.DictionaryOffset = stream.Position; writer.Write((uint)c.Dictionary.Count); foreach (var s in c.Dictionary) { var data = Encoding.UTF8.GetBytes(s); writer.Write((uint)data.Length); writer.Write(data); } c.DictionarySize = stream.Position - c.DictionaryOffset; }
            c.NameOffset = strings.Position; strings.Write(Encoding.UTF8.GetBytes(c.Name));
        }
        long stringsOffset = stream.Position; strings.WriteTo(stream); long fileBytes = stream.Position;
        stream.Position = descriptorsOffset;
        foreach (var c in columns)
        {
            writer.Write((ulong)c.NameOffset); writer.Write((uint)Encoding.UTF8.GetByteCount(c.Name)); writer.Write(c.Type);
            writer.Write(0UL); writer.Write(0u); writer.Write(c.Role);
            writer.Write((ulong)c.Offset); writer.Write((ulong)c.Size); writer.Write((ulong)c.ValidityOffset); writer.Write(c.Missing ? (ulong)c.Validity.Length : 0UL);
            writer.Write((ulong)c.DictionaryOffset); writer.Write((ulong)c.DictionarySize);
            writer.Write(c.Display); writer.Write(c.Color); writer.Write(0u); writer.Write(0u); writer.Write(new byte[32]);
        }
        stream.Position = 0; writer.Write("FIGDATA\0"u8); writer.Write(compact ? 3u : columns.Any(c => c.Type == 5) ? 2u : 1u); writer.Write(128u); writer.Write((ulong)count);
        writer.Write((uint)columns.Count); writer.Write(128u); writer.Write((ulong)descriptorsOffset); writer.Write((ulong)stringsOffset); writer.Write((ulong)strings.Length); writer.Write((ulong)fileBytes);
        writer.Write(first); writer.Write(last); writer.Write(interval); writer.Write(0u); writer.Write(new byte[40]); writer.Flush(); stream.Flush(true); finished = true;
    }
    public void Dispose() { writer.Dispose(); stream.Dispose(); foreach (var c in columns) c.Buffer.Dispose(); }
}
