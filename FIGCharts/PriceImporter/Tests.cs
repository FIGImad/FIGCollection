using System;
using System.IO;
using System.Linq;
using System.Globalization;

namespace FigPriceImporter
{
    static class Tests
    {
        static string root;
        static int passed;
        static readonly long Start = new DateTimeOffset(2026, 10, 20, 14, 0, 0, TimeSpan.Zero).ToUnixTimeSeconds();
        static void Assert(bool value, string message) { if (!value) throw new Exception(message); }
        static string Row(long t, int price) { return t + "," + price + "," + (price + 1) + "," + (price - 1) + "," + price + ",10"; }
        static Options Fixture(int[] oldMinutes, int[] newMinutes, int price)
        {
            string old = Path.Combine(root, "prices.csv"), fresh = Path.Combine(root, "esignal.csv");
            File.WriteAllLines(old, new[] { ImportPlan.Header }.Concat(oldMinutes.Select(m => Row(Start + m * 60, 100))));
            File.WriteAllLines(fresh, new[] { "Date,Time,Bar#,Bar Index,Tick Range,Open,High,Low,Close,Vol" }.Concat(newMinutes.Select(m =>
                DateTimeOffset.FromUnixTimeSeconds(Start + m * 60).ToString("yyyy-MM-dd,hh:mm:ss tt", CultureInfo.InvariantCulture) + ",1,0,1," + price + "," + (price + 1) + "," + (price - 1) + "," + price + ",10")));
            return new Options { Source = fresh, Destination = old, Zone = TimeZoneInfo.Utc, FuturesClosures = false };
        }
        static void Reject(Options o, string expected)
        {
            byte[] before = File.ReadAllBytes(o.Destination);
            bool rejected = false;
            try { using (var plan = ImportPlan.Prepare(o, delegate { })) { } }
            catch (InvalidDataException ex) { rejected = ex.Message.IndexOf(expected, StringComparison.OrdinalIgnoreCase) >= 0; if (!rejected) throw; }
            Assert(rejected, "Expected rejection: " + expected);
            Assert(before.SequenceEqual(File.ReadAllBytes(o.Destination)), "Rejected import changed the destination"); passed++;
        }
        public static int Run(string directory)
        {
            root = Path.GetFullPath(directory); Directory.CreateDirectory(root);
            try
            {
                var o = Fixture(new[] { 0, 1, 2 }, new[] { 4, 3, 2, 1 }, 101);
                byte[] original = File.ReadAllBytes(o.Destination);
                using (var plan = ImportPlan.Prepare(o, delegate { }))
                {
                    Assert(plan.Interval == 60 && plan.Replaced == 2 && plan.Added == 2 && plan.Total == 5, "Wrong merge counts");
                    string backup = plan.Commit();
                    Assert(original.SequenceEqual(File.ReadAllBytes(backup)), "Backup differs from original");
                    string[] rows = File.ReadAllLines(o.Destination);
                    Assert(rows.Length == 6 && rows[1] == Row(Start, 100) && rows[2] == Row(Start + 60, 101) && rows[5] == Row(Start + 240, 101), "Wrong merged data"); passed++;
                }
                Reject(Fixture(new[] { 0, 1, 2 }, new[] { 27, 28, 29 }, 100), "gap");
                Reject(Fixture(new[] { 0, 1, 2 }, new[] { 2, 3, 4, 7, 8, 9 }, 100), "gap");
                Reject(Fixture(new[] { 0, 1, 2 }, new[] { 0, 5, 10, 15 }, 100), "intervals differ");
                Reject(Fixture(new[] { 0, 1, 2 }, new[] { 1, 2, 2, 3 }, 100), "duplicate");
                Reject(Fixture(new[] { 0, 1, 2 }, new[] { 1, 3, 2, 4 }, 100), "out-of-order");
                Reject(Fixture(new[] { 0, 1, 2 }, new[] { 2 }, 100), "at least two");
                o = Fixture(new[] { 0, 1, 2 }, new[] { 1, 2, 3 }, 1000);
                original = File.ReadAllBytes(o.Destination);
                using (var plan = ImportPlan.Prepare(o, delegate { })) Assert(plan.Warning != null, "Missing price warning");
                Assert(original.SequenceEqual(File.ReadAllBytes(o.Destination)), "Preview modified prices"); passed++;
                o = Fixture(new[] { 0, 1, 2 }, new[] { 1, 2, 3 }, 100);
                File.AppendAllText(o.Source, "bad,row\r\n"); Reject(o, "columns");
                o = Fixture(new[] { 0, 1, 2 }, new[] { 1, 2, 3 }, 100);
                File.WriteAllText(o.Source, File.ReadAllText(o.Source).Replace(",100,101,99,100,10", ",100,90,99,100,10")); Reject(o, "OHLC");
                o = Fixture(new[] { 0, 1, 2 }, new[] { 1, 2, 3 }, 100);
                File.WriteAllText(o.Source, File.ReadAllText(o.Source).Replace("Close,Vol", "Close,Missing")); Reject(o, "Missing column");
                o = Fixture(new[] { 0, 1, 2, 10, 11, 12 }, new[] { 0, 1, 2, 10, 11, 12 }, 100);
                using (var plan = ImportPlan.Prepare(o, delegate { })) Assert(plan.Replaced == 6, "Existing historical gaps should be preserved"); passed++;
                o = Fixture(new[] { 0, 1, 2, 3, 4, 5 }, new[] { 1, 2, 4, 5 }, 100);
                using (var plan = ImportPlan.Prepare(o, delegate { })) Assert(plan.Total == 6, "Existing coverage should fill source gaps"); passed++;
                // NQ's daily maintenance closure: 16:59 ET to 18:00 ET.
                o = Fixture(new[] { 417, 418, 419 }, new[] { 480, 481, 482 }, 100); o.FuturesClosures = true;
                using (var plan = ImportPlan.Prepare(o, delegate { })) Assert(plan.Added == 3, "Routine closure rejected"); passed++;
                o.FuturesClosures = false; Reject(o, "gap");
                // Same eSignal clock time maps four hours later when interpreted in Eastern daylight time.
                o = Fixture(new[] { 240, 241, 242 }, new[] { 0, 1, 2 }, 100); o.Zone = TimeZoneInfo.FindSystemTimeZoneById("Eastern Standard Time");
                using (var plan = ImportPlan.Prepare(o, delegate { })) Assert(plan.Replaced == 3, "Eastern UTC conversion failed"); passed++;
                o = Fixture(new[] { 0, 1, 2 }, new[] { 0, 1, 2 }, 100);
                File.WriteAllText(o.Source, File.ReadAllText(o.Source).Replace(":00 PM", ":30 PM")); Reject(o, "align");
                o = Fixture(new[] { 0, 1, 1 }, new[] { 0, 1, 2 }, 100); Reject(o, "existing price file");
                o = Fixture(new[] { 0, 1, 2 }, new[] { 0, 1, 2 }, 100);
                File.WriteAllText(o.Source, File.ReadAllText(o.Source).Replace("2026-10-20,02:", "2026-11-01,01:").Replace(" PM", " AM"));
                o.Zone = TimeZoneInfo.FindSystemTimeZoneById("Eastern Standard Time"); Reject(o, "ambiguous");
                o = Fixture(new[] { 0, 1, 2 }, new[] { 0, 1, 2 }, 100);
                File.WriteAllText(o.Source, ""); Reject(o, "empty");
                o = Fixture(new[] { 0, 1, 2 }, new[] { 0, 1, 2 }, 100);
                using (var plan = ImportPlan.Prepare(o, delegate { }))
                {
                    bool locked = false;
                    try { using (var stream = new FileStream(o.Destination, FileMode.Open, FileAccess.Write)) { } }
                    catch (IOException) { locked = true; }
                    Assert(locked, "Destination not protected during preview"); passed++;
                }
                File.WriteAllText(Path.Combine(root, "result.txt"), passed + " tests passed."); return 0;
            }
            catch (Exception ex) { File.WriteAllText(Path.Combine(root, "result.txt"), ex.ToString()); return 1; }
        }
    }
}
