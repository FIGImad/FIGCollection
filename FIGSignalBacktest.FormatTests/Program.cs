using System.Diagnostics;
using System.Text;
using System.Text.Json;
using FIGSignalBacktest;
using FormatTests;

var output = args.Length == 0 ? Path.Combine(Path.GetTempPath(), "figdata-v3-tests") : Path.GetFullPath(args[0]);
Directory.CreateDirectory(output);
SelfTests.Run();
// Exercise block boundaries, null prefixes spanning blocks, JSON fidelity,
// signed zero, arbitrary finite doubles, signals, constant and empty columns.
const int count = 14001;
var random = new Random(123);
var noise = Enumerable.Range(0, count).Select(_ => BitConverter.UInt64BitsToDouble(0x3FF0000000000000UL | ((ulong)random.NextInt64() & 0x000FFFFFFFFFFFFFUL))).ToArray();
StudyRow Row(int i)
{
    var numbers = new SortedDictionary<string, double?>(StringComparer.Ordinal)
    {
        ["Constant"] = -7.25, ["AllNull"] = null, ["Signal"] = i / 800 % 3 - 1,
        ["Integers"] = i % 9 - 4, ["Arbitrary"] = noise[i], ["Xor"] = BitConverter.UInt64BitsToDouble(0x3FF0000000000000UL + (ulong)i),
        ["SignedZero"] = i % 2 == 0 ? -0d : 0d, ["Holes"] = i % 19 == 0 ? null : i / 7d
    };
    if (i >= 9001) numbers["Late"] = i % 7 == 0 ? null : i;
    var text = new SortedDictionary<string, string>(StringComparer.Ordinal);
    if (i % 7 != 0) text["Metadata"] = i % 2 == 0 ? "{\"label\":\"é😀\",\"number\":1.2300}" : "[true,null,1.00]";
    if (i >= 9001 && i % 11 != 0) text["LateJson"] = "{}";
    text["PlainText"] = "plain";
    var json = text.Keys.Where(k => k != "PlainText").ToHashSet();
    return new(new(i, 5, 1700000000 + i * 300L, 100, 102, 98, 101, i), numbers, text) { JsonColumns = json };
}
foreach (int version in new[] { 2, 3 })
{
    using var writer = new FigDataWriter(Path.Combine(output, $"fixture-v{version}.figdata"), count, 300, "MT", version);
    for (int i = 0; i < count; i++) writer.Write(Row(i));
    writer.Finish();
}
FormatFile.Compare(Path.Combine(output, "fixture-v2.figdata"), Path.Combine(output, "fixture-v3.figdata"));

if (args.Length > 1)
{
    // Replay a completed real file through each writer; calculation is deliberately
    // excluded so this measures export time and file size without rerunning trades.
    using var source = new FormatFile(args[1]);
    var decoded = source.Columns.ToDictionary(c => c.Name, c => source.Decode(c));
    var dictionaries = source.Columns.Where(c => c.Type >= 4).ToDictionary(c => c.Name, c =>
    {
        using var reader = new BinaryReader(new MemoryStream(c.Dictionary), Encoding.UTF8);
        int n = reader.ReadInt32(); return Enumerable.Range(0, n).Select(_ => Encoding.UTF8.GetString(reader.ReadBytes(reader.ReadInt32()))).ToArray();
    });
    bool Valid(FormatFile.Column c, int row) => c.Validity.Length == 0 || (c.Validity[row / 8] & (1 << row % 8)) != 0;
    double Number(string key, int row) => BitConverter.ToDouble(decoded[key], row * 8);
    long Integer(string key, int row) => BitConverter.ToInt64(decoded[key], row * 8);
    var numberColumns = source.Columns.Where(c => c.Role == 7 && c.Type == 2).ToArray();
    var textColumns = source.Columns.Where(c => c.Type >= 4).ToArray();
    // This fixture represents MT; its reserved color columns are all missing.
    if (source.Columns.Where(c => c.Role is 9 or 10).Any(c => c.Validity.Length == 0)) throw new Exception("Benchmark expects MT colors");
    var timings = new List<object>();
    foreach (int version in new[] { 2, 3, 3, 2 })
    {
        string path = Path.Combine(output, $"real-v{version}.figdata");
        using var writer = new FigDataWriter(path, (long)source.Rows, 300, "MT", version);
        long ticks = 0, allocated = 0;
        for (int i = 0; i < (int)source.Rows; i++)
        {
            var numbers = new SortedDictionary<string, double?>(StringComparer.Ordinal);
            foreach (var c in numberColumns) numbers[c.Name] = Valid(c, i) ? Number(c.Name, i) : null;
            var text = new SortedDictionary<string, string>(StringComparer.Ordinal); var json = new HashSet<string>();
            foreach (var c in textColumns) if (Valid(c, i)) { text[c.Name] = dictionaries[c.Name][BitConverter.ToUInt32(decoded[c.Name], i * 4)]; if (c.Type == 5) json.Add(c.Name); }
            var row = new StudyRow(new((int)Integer("Id", i), (int)Integer("DataSetId", i), Integer("RawTime", i),
                Number("Open", i), Number("High", i), Number("Low", i), Number("Close", i), Integer("Volume", i)), numbers, text) { JsonColumns = json };
            long bytes = GC.GetAllocatedBytesForCurrentThread(), start = Stopwatch.GetTimestamp(); writer.Write(row);
            ticks += Stopwatch.GetTimestamp() - start; allocated += GC.GetAllocatedBytesForCurrentThread() - bytes;
        }
        long finish = Stopwatch.GetTimestamp(); writer.Finish(); ticks += Stopwatch.GetTimestamp() - finish;
        var result = new { version, rows = source.Rows, milliseconds = ticks * 1000d / Stopwatch.Frequency, bytes = new FileInfo(path).Length, allocated };
        timings.Add(result); Console.WriteLine(JsonSerializer.Serialize(result));
    }
    FormatFile.Compare(Path.Combine(output, "real-v2.figdata"), Path.Combine(output, "real-v3.figdata"));
    // Source dictionaries can have a different order because the replay predeclares
    // all columns. The independently decoded v2/v3 replays must match bit-for-bit.
    File.WriteAllText(Path.Combine(output, "export-benchmark.json"), JsonSerializer.Serialize(timings, new JsonSerializerOptions { WriteIndented = true }));
}
