# FIG Price Importer

Standalone Windows desktop tool for updating existing backtesting price CSVs from downloaded eSignal chart exports. The project uses .NET 10 Windows Forms. The self-contained published executable does not require FIGCharts, ChartDirector, Python, or a separate .NET installation.

Build with `powershell -NoProfile -File .\PriceImporter\Build.ps1` from the FIGCharts folder, then launch `bin\PriceImporter\PriceImporter.exe`. Development builds require the .NET 10 Desktop Runtime and their accompanying output files.

Alternatively, open `FIGCharts.slnx` or `FIGAutoTrader.sln` in Visual Studio and build the **PriceImporter** project (Debug or Release, x64). Set it as the startup project to run or debug it. Both solutions reference the same project. Building requires a .NET 10-compatible SDK and Windows Forms tooling.

To publish, reload the project or reopen the solution after the project-format update, right-click **PriceImporter > Publish**, select **FolderProfile**, and click **Publish**. The profile creates a self-contained Windows x64 single executable at `bin\PriceImporter\publish\PriceImporter.exe`; copy that executable to the destination computer. Equivalent command: `powershell -NoProfile -File .\PriceImporter\Build.ps1 -Publish`. The profile includes the native runtime libraries for extraction when the executable runs and disables trimming for Windows Forms compatibility.

1. Browse for the downloaded **eSignal export**.
2. Browse for the existing **price file to update**.
3. Select the export's clock time zone. The supplied NQ examples use **Eastern Standard Time**, including automatic historical daylight-saving conversion. UTC Unix timestamps are written to the destination.
4. Leave the NQ/CME closure checkbox enabled for NQ; disable it for continuous markets or other schedules. Set the price warning percentage if needed (default 10%).
5. Select **Validate and import**. Review the detected interval, time coverage, replacement/addition counts and any unusual-price warning, then confirm the update.

The importer accepts strictly ascending or descending eSignal data with `Date,Time,Open,High,Low,Close,Vol` columns; extra eSignal columns are ignored. Dates must be `yyyy-MM-dd`; times may be 12-hour with AM/PM or 24-hour, including seconds. The destination must have exactly `RawTime,Open,High,Low,Close,Volume` in ascending time order. CSV quoting and UTF-8 BOMs are supported. Invalid numbers, OHLC bounds, volume, duplicate timestamps, malformed rows and non-monotonic data stop the import. Ambiguous/nonexistent daylight-saving times stop the import; use a UTC export for those periods.

Intervals are inferred from the most frequent consecutive time difference, requiring at least 60% support and no tie. Files need at least two bars; very sparse or irregular exports are rejected. Intervals must match, and source timestamps must align with the existing timestamp grid. No resampling occurs.

Gap validation checks the merged coverage, including the join to existing history. Existing bars fill holes in the export. Gaps already present between adjacent existing timestamps are preserved, including during overlap replacement; they are not repaired or certified. Newly introduced gaps stop the import unless every missing bar falls inside an enabled routine NQ closure (17:00–18:00 Eastern Monday–Friday, Friday evening through Sunday 18:00). Holidays, special sessions, and other exchange calendars are not inferred. Export a wider range when a gap is reported. No synthetic prices are generated.

Imported OHLC levels are compared against matching existing bars, or neighboring bars for additions. A change above the warning threshold requires a separate Yes/No confirmation, defaulting to No. This is a heuristic, not symbol verification; the CSVs do not provide reliable symbol metadata. Confirm the correct symbol/contract and time zone yourself.

All imported timestamps replace matching bars or are inserted in time order. Other existing bars remain unchanged in value. Values are written with invariant decimal formatting. Validation runs in the background; cancellation at confirmation leaves the destination untouched. The existing file is held against writes while validation and preview run. Saving writes and flushes a temporary file beside the destination, then uses Windows atomic file replacement with a uniquely named `.bak` backup. The destination filename stays unchanged. Sufficient free space is needed for the complete output plus retained backups. No download or external data service is involved.

Regression tests: run the executable with `--self-test <test-directory>` and inspect `<test-directory>\result.txt` (exit code 0 on success). Test fixtures are written only in that directory. Read-only validation: `PriceImporter.exe --validate <esignal.csv> <prices.csv> <report.txt>` uses Eastern time and the NQ closure schedule and never commits an import.
