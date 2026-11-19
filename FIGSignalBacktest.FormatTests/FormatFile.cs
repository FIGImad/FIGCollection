using System.Buffers.Binary;
using System.Text;

namespace FormatTests;

// Independent reference decoder used only by tests. Compares raw stored words,
// including metadata/color columns that the chart UI does not display.
sealed class FormatFile : IDisposable
{
    readonly FileStream stream;
    readonly BinaryReader reader;
    public readonly ulong Rows;
    public readonly uint Version;
    public readonly List<Column> Columns = [];
    public sealed record Column(string Name, uint Type, uint Role, uint Display, uint Color, ulong Offset, ulong Bytes, byte[] Validity, byte[] Dictionary);
    public FormatFile(string path)
    {
        stream = File.OpenRead(path); reader = new(stream, Encoding.UTF8);
        stream.Position = 8; Version = reader.ReadUInt32(); stream.Position = 16; Rows = reader.ReadUInt64();
        uint count = reader.ReadUInt32(), stride = reader.ReadUInt32();
        ulong table = reader.ReadUInt64(), strings = reader.ReadUInt64();
        for (uint i = 0; i < count; i++)
        {
            stream.Position = (long)(table + i * stride);
            ulong nameOffset = reader.ReadUInt64(); uint nameBytes = reader.ReadUInt32(), type = reader.ReadUInt32();
            stream.Position += 12; uint role = reader.ReadUInt32();
            ulong data = reader.ReadUInt64(), bytes = reader.ReadUInt64(), valid = reader.ReadUInt64(), validBytes = reader.ReadUInt64();
            ulong dict = reader.ReadUInt64(), dictBytes = reader.ReadUInt64();
            uint display = reader.ReadUInt32(), color = reader.ReadUInt32();
            Columns.Add(new(Encoding.UTF8.GetString(Read(strings + nameOffset, nameBytes)), type, role, display, color,
                data, bytes, Read(valid, validBytes), Read(dict, dictBytes)));
        }
    }
    byte[] Read(ulong offset, ulong count)
    {
        stream.Position = checked((long)offset);
        var bytes = new byte[checked((int)count)]; stream.ReadExactly(bytes); return bytes;
    }
    public byte[] Decode(Column c)
    {
        int stride = c.Type <= 2 ? 8 : 4;
        if (Version < 3) return Read(c.Offset, c.Bytes);
        var result = new byte[checked((int)Rows * stride)];
        var index = Read(c.Offset, c.Bytes);
        ulong covered = 0;
        for (int i = 0; i < index.Length; i += 32)
        {
            ulong first = BitConverter.ToUInt64(index, i), offset = BitConverter.ToUInt64(index, i + 8);
            uint count = BitConverter.ToUInt32(index, i + 16), size = BitConverter.ToUInt32(index, i + 20), codec = BitConverter.ToUInt32(index, i + 24);
            if (first != covered || count == 0 || count > 4096 || count > Rows - first) throw new Exception("Block coverage");
            var payload = Read(offset, size); int pos = 0;
            ulong Word() { ulong word = stride == 8 ? BitConverter.ToUInt64(payload, pos) : BitConverter.ToUInt32(payload, pos); pos += stride; return word; }
            ulong Varint() { ulong value = 0; for (int shift = 0; shift < 64; shift += 7) { byte b = payload[pos++]; value |= (ulong)(b & 127) << shift; if (b < 128) return value; } throw new Exception("Varint overflow"); }
            void Store(uint row, ulong value)
            {
                var output = result.AsSpan(checked((int)(first + row) * stride));
                if (stride == 8) BinaryPrimitives.WriteUInt64LittleEndian(output, value);
                else BinaryPrimitives.WriteUInt32LittleEndian(output, checked((uint)value));
            }
            switch (codec)
            {
                case 0: payload.CopyTo(result, checked((int)first * stride)); pos = payload.Length; break;
                case 1: { ulong value = Word(); for (uint row = 0; row < count; row++) Store(row, value); break; }
                case 2: for (uint row = 0; row < count;) { ulong run = Varint(), value = Word(); if (run == 0 || run > count - row) throw new Exception("Run length"); for (ulong j = 0; j < run; j++) Store(row++, value); } break;
                case 3: { ulong value = Word(); Store(0, value); for (uint row = 1; row < count; row++) { value ^= Varint(); Store(row, value); } break; }
                case 4: for (uint row = 0; row < count; row++) { ulong z = Varint(); long value = unchecked((long)((z >> 1) ^ (0UL - (z & 1)))); Store(row, c.Type == 2 ? BitConverter.DoubleToUInt64Bits((double)value) : unchecked((ulong)value)); } break;
                case 5: break;
                default: throw new Exception("Unknown codec");
            }
            if (pos != payload.Length) throw new Exception("Trailing payload");
            covered += count;
        }
        if (covered != Rows) throw new Exception("Missing rows");
        return result;
    }
    public static void Compare(string expected, string actual)
    {
        using var old = new FormatFile(expected); using var next = new FormatFile(actual);
        if (old.Rows != next.Rows || old.Columns.Count != next.Columns.Count) throw new Exception("Schema mismatch");
        foreach (var a in old.Columns)
        {
            var b = next.Columns.Single(c => c.Name == a.Name);
            if ((a.Type, a.Role, a.Display, a.Color) != (b.Type, b.Role, b.Display, b.Color)
                || !a.Validity.SequenceEqual(b.Validity) || !a.Dictionary.SequenceEqual(b.Dictionary)
                || !old.Decode(a).SequenceEqual(next.Decode(b))) throw new Exception("Bitwise column mismatch: " + a.Name);
        }
        Console.WriteLine($"PASS all {old.Columns.Count} columns, {old.Rows:N0} rows: bitwise data, masks, dictionaries and metadata");
    }
    public void Dispose() => reader.Dispose();
}
