# FIGCharts handoff: typed JSON studies and per-bar details panel

Implement viewer support in C:\Users\Imad\source\FIGCollection\FIGCharts. Writer and MarketTrend payload changes are already implemented. Keep existing numeric Text/non-overlay studies in their small lower chart. JSON studies instead use a details panel below the chart, following the highlighted/selected bar.

## Source locations

- src/FigDataReader.h currently accepts only version 1 and types 1..4, and skips text studies.
- src/CsvData.h currently has numeric Series only. Add structured studies alongside them.
- src/StudyUi.h, src/ChartView.h, src/LegendGrid.h, src/AppUi.h, src/main.cpp: integrate selection and active-bar tracking with the details panel.
- src/FigDataTests.h: extend reader tests.
- STUDY_HISTORY_FORMAT.txt and About text: update format documentation.

No FIGCharts source has been modified by this task.

## Wire contract

All fields are little endian. Magic remains FIGDATA followed by a zero byte. Header and descriptors remain 128 bytes.

Header offsets:
- 8: uint32 version; accept 1 and 2. Writer emits 2 only when JSON columns exist, otherwise 1.
- 16: uint64 rowCount.
- 24: uint32 columnCount; 28: uint32 descriptorBytes=128.
- 32: uint64 columnsOffset. Respect this; late columns can relocate the table.
- 40: uint64 stringsOffset; 48: uint64 stringsBytes.
- 56: uint64 fileBytes. Existing finalization/bounds/timestamp checks still apply.

Descriptor offsets:
- 0: uint64 nameOffset relative to stringsOffset; 8: uint32 nameBytes.
- 12: uint32 type: existing 1=Int64, 2=Float64, 3=UInt32, 4=DictionaryText; NEW 5=DictionaryJson (v2 only).
- 28: uint32 role; JSON study role=7.
- 32/40: uint64 dataOffset/dataBytes.
- 48/56: uint64 validityOffset/validityBytes.
- 64/72: uint64 dictionaryOffset/dictionaryBytes.
- 80: uint32 display: existing 0=None, 1=PriceOverlay, 2=StudyPanel; NEW 3=StructuredPanel.
- All other fields/reserved bytes are unchanged.

DictionaryJson storage is identical to DictionaryText:
1. Each row stores a uint32 dictionary index; dataBytes=rowCount*4.
2. Dictionary: uint32 entryCount, then repeated uint32 UTF-8 byteLength and that many bytes.
3. Each type-5 entry is a JSON object or array. Parse once per distinct dictionary entry, not per bar.
4. Validity uses bit row%8 in byte row/8, LSB first. No bitmap means all valid. Missing rows are NOT dictionary index zero.
5. Late-added columns mark earlier rows missing. Column types cannot change.

Validate bounds, dictionary codes on valid rows, UTF-8/JSON and lengths. Reject type 5 in v1 and reject nonnumeric price roles. Ordinary type-4 text remains text even if it resembles JSON.

## TrendScore payload

Example (property ordering is insignificant):

    {
      "Overall": 10,
      "TagScores": [
        {"Tag":"LongSlopeTrend","Direction":"LONG","Trend":1,"Weight":1.0,"Score":10}
      ],
      "Type": "TrendScore",
      "SchemaVersion": 1,
      "Display": {
        "Mode": "DetailsPanel",
        "ValueField": "Overall",
        "SeriesField": "TagScores",
        "SeriesKeyField": "Tag",
        "SeriesValueField": "Score"
      }
    }

Used by MT_TrendScore, MT_PositiveTrendScore and MT_NegativeTrendScore.
SchemaVersion describes the payload, independently of binary version.
Display names refer to direct object properties, not executable expressions. Preserve unknown properties.

## Required UI behavior

- List JSON columns as selectable studies. Selecting/highlighting one opens a details panel BELOW the chart, not an overlay or a numeric plot of dictionary indices.
- Follow the active/highlighted bar on mouse movement, keyboard navigation, scrolling and selection. Show that bar's timestamp.
- For Type=TrendScore and SchemaVersion=1: show Overall and a table of Tag, Direction, Trend, Weight, Score. Use Tag as stable row identity. Support multiple tags and both directions.
- Zero is zero; missing rows show "No data for this bar" and clear stale values. Empty TagScores means an empty table.
- Preserve negative signs and supplied precision; do not recompute totals.
- Unknown Type/SchemaVersion and generic objects/arrays use a property-tree/details view with raw JSON inspection/copy. Never silently omit the study.
- Existing numeric Text/non-overlay selections keep their small lower chart. Switching to/from JSON must change the lower-panel renderer and clear stale content.
- Retain dictionaries and per-row codes, avoiding full strings duplicated for every bar.

## Existing v1 files

Existing files are unchanged. Their MT_*TrendScore columns are type 4 with untyped JSON. Optional backward compatibility: recognize ONLY the three exact score column names above when entries parse as objects with numeric Overall and array TagScores, then use the same details panel. Do not convert arbitrary text.

The reported file was C:\Roots\Backtesting\MarketTrend\output\.reports-staging\run-0001-chart.figdata; it may move to output when the batch finishes.

## Test artifacts and deployment

New v2 sample:
C:\Roots\Backtesting\MarketTrend\figdata-v2-preview\sample-details-output\run-0001-chart.figdata

It contains 2,500 real-price bars, all three type-5 columns, LONG Overall transitions between 0 and 10, and an empty SHORT tag list. Writer tests cover late columns, missing rows, dictionary deduplication, ordinary text, and v1 scalar output.

Add reader/UI tests for v1/v2, per-bar 0-to-10 changes, negative/multiple-tag payloads, missing/late values, unknown schemas, malformed JSON, invalid dictionary codes/bounds, and numeric/JSON selection switching.

Staged binaries, not installed over live binaries:
C:\Roots\Backtesting\MarketTrend\figdata-v2-preview\FIGSignalBacktest.exe
C:\Roots\Backtesting\MarketTrend\figdata-v2-preview\FIG.StudyCollections.MarketTrend.dll
Preview also contains FIG.Studies.Common.dll.

After FIGCharts v2 support passes tests, deploy the viewer and staged backtester/plugin together with no optimizer running. Back up existing binaries first. Re-export/re-run for typed v2 files; existing files do not acquire metadata automatically. Older FIGCharts rejects v2 by design.
