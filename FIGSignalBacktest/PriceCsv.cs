using System.Globalization;
using Microsoft.VisualBasic.FileIO;

namespace FIGSignalBacktest;

public static class PriceCsv
{
    public static List<Price> Read(string path, int maxBars) => Stream(path, maxBars).ToList();
    internal static IEnumerable<Price> Stream(string path, int maxBars)
    {
        using var csv = new TextFieldParser(path) { TextFieldType = FieldType.Delimited, HasFieldsEnclosedInQuotes = true };
        csv.SetDelimiters(",");
        var header = csv.ReadFields() ?? throw new InvalidDataException("Price CSV has no header.");
        var columns = new Dictionary<string, int>(StringComparer.OrdinalIgnoreCase);
        for (int i = 0; i < header.Length; i++)
            if (!columns.TryAdd(header[i].Trim(), i)) throw new InvalidDataException("Duplicate price CSV column: " + header[i]);
        foreach (var name in new[] { "RawTime", "Open", "High", "Low", "Close", "Volume" })
            if (!columns.ContainsKey(name)) throw new InvalidDataException("Missing price CSV column: " + name);
        int count = 0; Price previous = default;
        while (!csv.EndOfData && (maxBars == 0 || count < maxBars))
        {
            var line = csv.LineNumber; Price price;
            try
            {
                var fields = csv.ReadFields()!;
                if (fields.Length != header.Length) throw new InvalidDataException("Wrong number of fields.");
                string Text(string name) => fields[columns[name]];
                double Number(string name) => double.Parse(Text(name), NumberStyles.Float, CultureInfo.InvariantCulture);
                int Optional(string name, int fallback) => columns.ContainsKey(name) ? int.Parse(Text(name), CultureInfo.InvariantCulture) : fallback;
                price = new Price(Optional("Id", -1), Optional("DataSetId", 0), long.Parse(Text("RawTime"), CultureInfo.InvariantCulture),
                    Number("Open"), Number("High"), Number("Low"), Number("Close"), long.Parse(Text("Volume"), CultureInfo.InvariantCulture));
                price.Validate();
                if (count > 0 && (price.Time <= previous.Time || price.DataSetId != previous.DataSetId))
                    throw new InvalidDataException("Rows must have increasing RawTime and belong to one dataset.");
                previous = price; count++;
            }
            catch (Exception ex) when (ex is FormatException or OverflowException or InvalidDataException or MalformedLineException)
            {
                throw new InvalidDataException($"Price CSV line {line}: {ex.Message}", ex);
            }
            yield return price;
        }
        if (count == 0) throw new InvalidDataException("Price CSV has no data rows.");

    }
}
