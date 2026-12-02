using System;
using System.Collections.Generic;
using System.Drawing;
using System.Globalization;
using System.IO;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows.Forms;
using Microsoft.VisualBasic.FileIO;

namespace FigPriceImporter
{
    struct Bar
    {
        public long Time;
        public decimal Open, High, Low, Close, Volume;
        public string Csv()
        {
            return string.Join(",", new string[] { Time.ToString(CultureInfo.InvariantCulture),
                Open.ToString(CultureInfo.InvariantCulture), High.ToString(CultureInfo.InvariantCulture),
                Low.ToString(CultureInfo.InvariantCulture), Close.ToString(CultureInfo.InvariantCulture),
                Volume.ToString(CultureInfo.InvariantCulture) });
        }
    }

    sealed class Options
    {
        public string Source, Destination;
        public TimeZoneInfo Zone = TimeZoneInfo.FindSystemTimeZoneById("Eastern Standard Time");
        public bool FuturesClosures = true;
        public decimal WarningPercent = 10;
    }

    sealed class CsvReader : IDisposable
    {
        readonly TextFieldParser parser;
        readonly Dictionary<string, int> columns = new Dictionary<string, int>(StringComparer.OrdinalIgnoreCase);
        readonly bool source;
        readonly TimeZoneInfo zone;
        int width;
        long row = 1;
        public CsvReader(Stream stream, bool isSource, TimeZoneInfo timeZone)
        {
            source = isSource; zone = timeZone;
            parser = new TextFieldParser(stream, Encoding.UTF8, true, true);
            parser.TextFieldType = FieldType.Delimited;
            parser.SetDelimiters(","); parser.HasFieldsEnclosedInQuotes = true;
            try
            {
                string[] header = parser.ReadFields();
                if (header == null) throw new InvalidDataException("The CSV file is empty.");
                width = header.Length;
                for (int i = 0; i < width; i++)
                {
                    string name = header[i].Trim().TrimStart('\ufeff');
                    if (columns.ContainsKey(name)) throw new InvalidDataException("Duplicate CSV column: " + name);
                    columns.Add(name, i);
                }
                string[] required = source ? new[] { "Date", "Time", "Open", "High", "Low", "Close", "Vol" }
                    : new[] { "RawTime", "Open", "High", "Low", "Close", "Volume" };
                foreach (string name in required)
                    if (!columns.ContainsKey(name)) throw new InvalidDataException("Missing column '" + name + "'. Choose the " + (source ? "eSignal chart export" : "backtesting price") + " CSV.");
                if (!source && (width != 6 || !header.SequenceEqual(required)))
                    throw new InvalidDataException("The destination must have exactly RawTime,Open,High,Low,Close,Volume, in that order. Extra columns cannot be safely replaced.");
            }
            catch { parser.Dispose(); throw; }
        }
        decimal Number(string[] fields, string name)
        {
            decimal value;
            if (!decimal.TryParse(fields[columns[name]], NumberStyles.Float, CultureInfo.InvariantCulture, out value))
                throw new InvalidDataException("Invalid " + name + " at row " + row + ". Use finite numeric values with a decimal point.");
            return value;
        }
        public bool Read(out Bar bar)
        {
            bar = new Bar();
            if (parser.EndOfData) return false;
            string[] fields;
            try { fields = parser.ReadFields(); }
            catch (MalformedLineException) { throw new InvalidDataException("Malformed CSV near row " + (row + 1) + ". Please export the file again."); }
            row++;
            if (fields == null) return false;
            if (fields.Length != width) throw new InvalidDataException("Wrong number of columns at row " + row + ".");
            if (source)
            {
                DateTime local;
                string value = fields[columns["Date"]] + " " + fields[columns["Time"]];
                if (!DateTime.TryParseExact(value, new[] { "yyyy-MM-dd hh:mm:ss tt", "yyyy-MM-dd h:mm:ss tt", "yyyy-MM-dd HH:mm:ss" },
                    CultureInfo.InvariantCulture, DateTimeStyles.None, out local))
                    throw new InvalidDataException("Invalid eSignal date/time at row " + row + ". Expected yyyy-MM-dd and a time such as 10:37:00 PM.");
                local = DateTime.SpecifyKind(local, DateTimeKind.Unspecified);
                if (zone.IsInvalidTime(local) || zone.IsAmbiguousTime(local))
                    throw new InvalidDataException("The time at row " + row + " is missing or ambiguous during a daylight-saving change. Export in UTC and select UTC as the export time zone.");
                bar.Time = new DateTimeOffset(TimeZoneInfo.ConvertTimeToUtc(local, zone)).ToUnixTimeSeconds();
            }
            else if (!long.TryParse(fields[columns["RawTime"]], NumberStyles.Integer, CultureInfo.InvariantCulture, out bar.Time))
                throw new InvalidDataException("Invalid RawTime at row " + row + ". Expected UTC Unix seconds.");
            try { DateTimeOffset.FromUnixTimeSeconds(bar.Time); }
            catch (ArgumentOutOfRangeException) { throw new InvalidDataException("Timestamp outside the supported date range at row " + row + "."); }
            bar.Open = Number(fields, "Open"); bar.High = Number(fields, "High");
            bar.Low = Number(fields, "Low"); bar.Close = Number(fields, "Close");
            bar.Volume = Number(fields, source ? "Vol" : "Volume");
            if (bar.Low > bar.High || bar.Open < bar.Low || bar.Open > bar.High || bar.Close < bar.Low || bar.Close > bar.High || bar.Volume < 0 || decimal.Truncate(bar.Volume) != bar.Volume)
                throw new InvalidDataException("Invalid OHLC prices or volume at row " + row + ". High/low must contain open/close, and volume must be a nonnegative whole number.");
            return true;
        }
        public void Dispose() { parser.Dispose(); }
    }

    sealed class Cadence
    {
        readonly Dictionary<long, int> counts = new Dictionary<long, int>();
        public void Add(long delta)
        {
            int n; counts.TryGetValue(delta, out n); counts[delta] = n + 1;
        }
        public long Detect(string label)
        {
            if (counts.Count == 0) throw new InvalidDataException(label + " needs at least two bars to detect its interval.");
            var ranked = counts.OrderByDescending(x => x.Value).ThenBy(x => x.Key).ToArray();
            long interval = ranked[0].Key;
            if (interval <= 0 || interval > 86400 || (ranked.Length > 1 && ranked[0].Value == ranked[1].Value) || ranked[0].Value < counts.Values.Sum() * 0.6)
                throw new InvalidDataException("Cannot reliably detect a regular time interval in " + label + ". Export regular time bars with more consecutive data.");
            return interval;
        }
    }

    sealed class ImportPlan : IDisposable
    {
        public const string Header = "RawTime,Open,High,Low,Close,Volume";
        readonly Options options;
        readonly FileStream destination;
        readonly List<Bar> incoming;
        public long Interval, ExistingCount, Replaced, Added, Total;
        public string Warning;
        public string Summary;
        bool committed;
        ImportPlan(Options settings, FileStream file, List<Bar> bars) { options = settings; destination = file; incoming = bars; }

        public static ImportPlan Prepare(Options options, Action<string> progress)
        {
            if (string.Equals(Path.GetFullPath(options.Source), Path.GetFullPath(options.Destination), StringComparison.OrdinalIgnoreCase))
                throw new InvalidDataException("Choose different source and destination files.");
            progress("Validating eSignal export...");
            var bars = new List<Bar>(); var cadence = new Cadence(); int direction = 0;
            using (var stream = new FileStream(options.Source, FileMode.Open, FileAccess.Read, FileShare.Read))
            using (var csv = new CsvReader(stream, true, options.Zone))
            {
                Bar b;
                while (csv.Read(out b))
                {
                    if (bars.Count > 0)
                    {
                        long delta = b.Time - bars[bars.Count - 1].Time;
                        int sign = Math.Sign(delta);
                        if (sign == 0 || (direction != 0 && sign != direction)) throw new InvalidDataException("The eSignal export has duplicate or out-of-order times. Export one symbol with strictly ascending or descending bars.");
                        direction = sign; cadence.Add(Math.Abs(delta));
                    }
                    bars.Add(b);
                    if (bars.Count % 250000 == 0) progress("Validated " + bars.Count.ToString("N0") + " eSignal bars...");
                }
            }
            long sourceInterval = cadence.Detect("the eSignal export");
            if (direction < 0) bars.Reverse();
            // Deny writes and deletion for the whole preview/confirmation/commit transaction.
            var file = new FileStream(options.Destination, FileMode.Open, FileAccess.Read, FileShare.Read);
            var plan = new ImportPlan(options, file, bars);
            try
            {
                progress("Validating existing prices...");
                var existingCadence = new Cadence(); Bar previous = new Bar();
                using (var csv = new CsvReader(file, false, options.Zone))
                {
                    Bar b;
                    while (csv.Read(out b))
                    {
                        if (plan.ExistingCount > 0)
                        {
                            if (b.Time <= previous.Time) throw new InvalidDataException("The existing price file contains duplicate or out-of-order times. It has not been changed.");
                            existingCadence.Add(b.Time - previous.Time);
                        }
                        previous = b; plan.ExistingCount++;
                    }
                }
                plan.Interval = existingCadence.Detect("the existing price file");
                if (sourceInterval != plan.Interval) throw new InvalidDataException("Time intervals differ: existing prices use " + plan.Interval + " seconds; eSignal uses " + sourceInterval + " seconds. Export the same bar interval and try again.");
                foreach (Bar b in bars)
                    if ((b.Time - previous.Time) % plan.Interval != 0) throw new InvalidDataException("The eSignal bar times do not align with the existing bar interval. Check the export time zone and bar settings.");
                progress("Checking coverage and price levels...");
                plan.Merge(null, true);
                plan.Summary = string.Format(CultureInfo.InvariantCulture,
                    "Interval: {0} seconds\r\nImport (UTC): {1} to {2}\r\nExisting bars: {3:N0}\r\nReplace matching bars: {4:N0}\r\nAdd bars: {5:N0}\r\nResult: {6:N0} bars", plan.Interval, Stamp(bars[0].Time), Stamp(bars[bars.Count - 1].Time), plan.ExistingCount, plan.Replaced, plan.Added, plan.Total);
                return plan;
            }
            catch { plan.Dispose(); throw; }
        }

        static string Stamp(long time) { return DateTimeOffset.FromUnixTimeSeconds(time).ToString("yyyy-MM-dd HH:mm:ss 'UTC'"); }
        static readonly TimeZoneInfo Eastern = TimeZoneInfo.FindSystemTimeZoneById("Eastern Standard Time");
        static bool IsClosed(long time)
        {
            DateTime local = TimeZoneInfo.ConvertTime(DateTimeOffset.FromUnixTimeSeconds(time), Eastern).DateTime;
            return local.DayOfWeek == DayOfWeek.Saturday || (local.DayOfWeek == DayOfWeek.Friday && local.Hour >= 17)
                || (local.DayOfWeek == DayOfWeek.Sunday && local.Hour < 18) || (local.DayOfWeek != DayOfWeek.Sunday && local.Hour == 17);
        }
        void CheckGap(long before, long after)
        {
            if (after - before <= Interval) return;
            for (long missing = before + Interval; missing < after; missing += Interval)
            {
                if (options.FuturesClosures && Interval < 86400 && IsClosed(missing)) continue;
                throw new InvalidDataException("A price gap was found between " + Stamp(before) + " and " + Stamp(after) + ".\r\nFirst missing bar: " + Stamp(missing) + ". Expected interval: " + Interval + " seconds.\r\nExport a wider date range that covers the missing bars and try again. No prices were changed. Holiday and special-session closures require a verified export; they are not automatically exempted.");
            }
        }
        void Compare(Bar old, Bar fresh)
        {
            if (Warning != null) return;
            decimal[] a = { old.Open, old.High, old.Low, old.Close }, b = { fresh.Open, fresh.High, fresh.Low, fresh.Close };
            for (int i = 0; i < a.Length; i++)
            {
                decimal difference = Math.Abs(b[i] - a[i]);
                if (difference > Math.Max(Math.Abs(a[i]), 0.000001m) * options.WarningPercent / 100m)
                {
                    Warning = "Imported price levels differ by more than " + options.WarningPercent + "% from matching or neighboring existing bars.\r\nExisting close: " + old.Close + " at " + Stamp(old.Time) + "\r\nImported close: " + fresh.Close + " at " + Stamp(fresh.Time) + "\r\nCheck the symbol, contract, adjustment and export time zone before continuing.";
                    return;
                }
            }
        }

        void Merge(StreamWriter writer, bool validate)
        {
            destination.Position = 0;
            using (var csv = new CsvReader(destination, false, options.Zone))
            {
                Bar old; bool hasOld = csv.Read(out old); int index = 0;
                Bar previous = new Bar(); bool hasPrevious = false, previousNew = false, previousKnown = false;
                long first = incoming[0].Time, last = incoming[incoming.Count - 1].Time;
                while (hasOld || index < incoming.Count)
                {
                    Bar next; bool isNew = false, known = false;
                    if (index < incoming.Count && (!hasOld || incoming[index].Time <= old.Time))
                    {
                        next = incoming[index++]; isNew = true;
                        if (hasOld && next.Time == old.Time)
                        {
                            known = true;
                            if (validate) { Replaced++; Compare(old, next); }
                            hasOld = csv.Read(out old);
                        }
                        else if (validate)
                        {
                            Added++;
                            if (hasOld) Compare(old, next);
                            else if (hasPrevious) Compare(previous, next);
                        }
                    }
                    else { next = old; known = true; hasOld = csv.Read(out old); }
                    if (validate)
                    {
                        // Preserve pre-existing gaps outside the imported range; validate every affected seam.
                        if (hasPrevious && !(known && previousKnown) && (isNew || previousNew || (previous.Time >= first && next.Time <= last))) CheckGap(previous.Time, next.Time);
                        Total++;
                    }
                    if (writer != null) writer.WriteLine(next.Csv());
                    previous = next; previousNew = isNew; previousKnown = known; hasPrevious = true;
                }
            }
        }

        public string Commit()
        {
            if (committed) throw new InvalidOperationException("This import has already been saved.");
            string target = Path.GetFullPath(options.Destination);
            string suffix = DateTime.Now.ToString("yyyyMMdd-HHmmss") + "-" + Guid.NewGuid().ToString("N");
            string temp = target + ".import-" + suffix + ".tmp";
            string backup = target + "." + suffix + ".bak";
            try
            {
                using (var stream = new FileStream(temp, FileMode.CreateNew, FileAccess.Write, FileShare.None))
                {
                    using (var writer = new StreamWriter(stream, new UTF8Encoding(false), 65536, true))
                    { writer.WriteLine(Header); Merge(writer, false); writer.Flush(); }
                    stream.Flush(true);
                }
                // Release the read lock only for the atomic replacement. The backup is the exact replaced file.
                destination.Dispose();
                File.Replace(temp, target, backup);
                committed = true;
                return backup;
            }
            finally { if (File.Exists(temp)) File.Delete(temp); }
        }
        public void Dispose() { destination.Dispose(); }
    }

    sealed class ImportWindow : Form
    {
        readonly TextBox source = new TextBox(), destination = new TextBox(), log = new TextBox();
        readonly ComboBox zone = new ComboBox();
        readonly CheckBox closures = new CheckBox();
        readonly NumericUpDown threshold = new NumericUpDown();
        readonly Button import = new Button();
        readonly TableLayoutPanel layout = new TableLayoutPanel();
        bool busy;
        public ImportWindow()
        {
            Icon = Icon.ExtractAssociatedIcon(Application.ExecutablePath);
            Text = "FIG Price Importer"; MinimumSize = new Size(760, 580); Size = new Size(900, 680);
            StartPosition = FormStartPosition.CenterScreen; Font = new Font("Segoe UI", 10);
            layout.Dock = DockStyle.Fill; layout.Padding = new Padding(20); layout.ColumnCount = 3;
            layout.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 160)); layout.ColumnStyles.Add(new ColumnStyle(SizeType.Percent, 100)); layout.ColumnStyles.Add(new ColumnStyle(SizeType.Absolute, 100));
            Controls.Add(layout);
            var intro = new Label { Text = "Update a backtesting CSV from an eSignal chart export. Matching timestamps are replaced; other history is preserved. A backup is created before replacement.", AutoSize = true, MaximumSize = new Size(800, 0), Margin = new Padding(0, 0, 0, 20) };
            layout.Controls.Add(intro, 0, 0); layout.SetColumnSpan(intro, 3);
            AddFile("eSignal export", source, 1); AddFile("Price file to update", destination, 2);
            layout.Controls.Add(new Label { Text = "Export time zone", AutoSize = true }, 0, 3);
            zone.DropDownStyle = ComboBoxStyle.DropDownList; zone.Dock = DockStyle.Fill;
            foreach (var z in TimeZoneInfo.GetSystemTimeZones()) zone.Items.Add(z);
            zone.DisplayMember = "DisplayName";
            zone.SelectedItem = zone.Items.Cast<TimeZoneInfo>().First(z => z.Id == "Eastern Standard Time");
            layout.Controls.Add(zone, 1, 3); layout.SetColumnSpan(zone, 2);
            closures.Text = "Allow NQ/CME daily (17:00–18:00 ET) and weekend closures"; closures.Checked = true; closures.AutoSize = true;
            layout.Controls.Add(closures, 1, 4); layout.SetColumnSpan(closures, 2);
            layout.Controls.Add(new Label { Text = "Price warning (%)", AutoSize = true }, 0, 5);
            threshold.Minimum = 1; threshold.Maximum = 100; threshold.Value = 10; layout.Controls.Add(threshold, 1, 5);
            import.Text = "Validate and import"; import.AutoSize = true; import.Padding = new Padding(14, 6, 14, 6); import.Margin = new Padding(0, 15, 0, 15);
            layout.Controls.Add(import, 1, 6); import.Click += async delegate { await RunImport(); };
            log.Multiline = true; log.ReadOnly = true; log.ScrollBars = ScrollBars.Vertical; log.Dock = DockStyle.Fill; log.BackColor = Color.White;
            layout.Controls.Add(log, 0, 7); layout.SetColumnSpan(log, 3);
            for (int i = 0; i < 7; i++) layout.RowStyles.Add(new RowStyle(SizeType.AutoSize));
            layout.RowStyles.Add(new RowStyle(SizeType.Percent, 100));
            log.Text = "Choose the downloaded eSignal CSV and the existing backtesting price CSV.\r\nThe supplied examples use Eastern time. Set this to the time zone used by your eSignal export.\r\nGap checks are strict outside the selected routine market closures.";
            FormClosing += delegate(object sender, FormClosingEventArgs e) { if (busy) { e.Cancel = true; MessageBox.Show(this, "Please wait for validation or saving to finish.", Text); } };
        }
        void AddFile(string label, TextBox box, int row)
        {
            layout.Controls.Add(new Label { Text = label, AutoSize = true }, 0, row); box.Dock = DockStyle.Fill; layout.Controls.Add(box, 1, row);
            var browse = new Button { Text = "Browse...", AutoSize = true }; layout.Controls.Add(browse, 2, row);
            browse.Click += delegate
            {
                using (var dialog = new OpenFileDialog { Filter = "CSV files (*.csv)|*.csv|All files (*.*)|*.*", CheckFileExists = true, Title = label })
                {
                    if (Directory.Exists(@"C:\Roots\Backtesting\PriceData")) dialog.InitialDirectory = @"C:\Roots\Backtesting\PriceData";
                    if (dialog.ShowDialog(this) == DialogResult.OK) box.Text = dialog.FileName;
                }
            };
        }
        void Progress(string message) { BeginInvoke((Action)(() => { log.Text = message; })); }
        async Task RunImport()
        {
            if (!File.Exists(source.Text) || !File.Exists(destination.Text)) { MessageBox.Show(this, "Please browse for both CSV files before importing.", Text, MessageBoxButtons.OK, MessageBoxIcon.Information); return; }
            var options = new Options { Source = source.Text, Destination = destination.Text, Zone = (TimeZoneInfo)zone.SelectedItem, FuturesClosures = closures.Checked, WarningPercent = threshold.Value };
            busy = true; layout.Enabled = false;
            try
            {
                using (ImportPlan plan = await Task.Run(() => ImportPlan.Prepare(options, Progress)))
                {
                    log.Text = plan.Summary;
                    if (plan.Warning != null && MessageBox.Show(this, plan.Warning + "\r\n\r\nContinue with these prices?", "Unusual price levels", MessageBoxButtons.YesNo, MessageBoxIcon.Warning, MessageBoxDefaultButton.Button2) != DialogResult.Yes)
                    { log.AppendText("\r\n\r\nImport canceled. No prices were changed."); return; }
                    if (MessageBox.Show(this, plan.Summary + "\r\n\r\nUpdate this file?\r\n" + options.Destination + "\r\nA backup will be saved beside it.", "Confirm price update", MessageBoxButtons.OKCancel, MessageBoxIcon.Question) != DialogResult.OK)
                    { log.AppendText("\r\n\r\nImport canceled. No prices were changed."); return; }
                    log.AppendText("\r\n\r\nSaving prices and backup...");
                    string backup = await Task.Run(() => plan.Commit());
                    log.Text = plan.Summary + "\r\n\r\nImport complete. Updated:\r\n" + options.Destination + "\r\n\r\nBackup:\r\n" + backup;
                }
            }
            catch (Exception ex)
            {
                log.Text = "Import stopped.\r\n" + ex.Message;
                MessageBox.Show(this, log.Text, "Unable to import prices", MessageBoxButtons.OK, MessageBoxIcon.Warning);
            }
            finally { busy = false; layout.Enabled = true; }
        }
    }

    static class Program
    {
        [STAThread]
        static int Main(string[] args)
        {
            if (args.Length >= 2 && args[0] == "--self-test") return Tests.Run(args[1]);
            if (args.Length == 4 && args[0] == "--validate")
            {
                try { using (var plan = ImportPlan.Prepare(new Options { Source = args[1], Destination = args[2] }, delegate { })) File.WriteAllText(args[3], plan.Summary + "\r\n" + plan.Warning); return 0; }
                catch (Exception ex) { File.WriteAllText(args[3], ex.ToString()); return 1; }
            }
            Application.EnableVisualStyles(); Application.SetCompatibleTextRenderingDefault(false);
            Application.Run(new ImportWindow()); return 0;
        }
    }
}
