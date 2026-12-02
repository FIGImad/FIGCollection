MarketTrend2 v1 — staged research implementation

Separate collection MT2. Native plugin: C:/Roots/Backtesting/FIG.StudyCollections.MarketTrend2.dll. Managed build in MarketTrend2/managed. Original MarketTrend is unchanged.
Run Run_markettrend2_optimizer.bat. Default markettrend2_params.json is stage01, a neutral starting preset, not an optimized recommendation. Change SearchParams.BaseParameters to a parameters/*.json file to compare stages.

RULES
A single simple moving average of closes defines direction via (MA_now-MA_lookback)/(lookback*WilderATR). Donchian entry requires close beyond the PRECEDING Length bars, plus BufferATR*current completed ATR. Optional efficiency=abs(net close change)/sum(abs(close changes)); zero movement gives zero efficiency. Exit occurs on a previously established stop touched by completed-bar high/low, or slope crossing zero. There is no same-bar re-entry. Trail always ratchets; stage04 uses ATR frozen at signal entry.
TIMING
Requires host bars aggregated to IntervalSeconds (default300). Does not silently resample other host intervals. A completed bar is evaluated on receipt of the next bar. The ledger fills at that next bar close. Stops are indicators, NOT guaranteed stop-price executions; slippage/gaps can exceed theoretical protection. The final input bar is not used as a completed signal bar; comparison forces the portfolio flat at its close.
NORMALIZATION
All signal magnitude thresholds are ATR units or dimensionless efficiency. No ticker-specific multiplier enters indicator logic. Tick size and contract multiplier remain in the execution/accounting layer. Long and short use mirrored rules. No promise of identical profitability across tickers.

STAGES (cumulative, fixed before comparison, not optimized)
01: simplified ATR slope + Donchian breakout + ratcheting ATR trail + slope reversal.
02: add 0.1 ATR breakout buffer.
03: enable 20-bar efficiency filter, threshold0.3.
04: freeze ATR at entry for trailing distance.
05: analytical sizing only, same stage04 signals: risk budget0.25% of initial capital divided by3*entry ATR*multiplier, capped at1x initial-capital notional. Fractional contracts used for comparable diagnostics; not live order sizing.

EVALUATION
NQ/ES 2016-01-01 through2026-10-26 UTC; 5min; capital$1.2m; multipliers20/50; commission$1.60 per contract per side; slippage0. Stages01-04 use fractional constant$1.2m notional per entry for fair comparison. Native integer-contract results also saved. DD is marked to market at each5min close. Risk sizing does not change indicator/trade timestamps.

NQ
01-core: NAV 160.9926; DD 24.4584%; trades 7961; minimum/year 598; commissions $156340.03
02-breakout-buffer: NAV 163.4111; DD 25.5114%; trades 7630; minimum/year 560; commissions $150918.24
03-efficiency: NAV 149.7663; DD 22.6966%; trades 6170; minimum/year 456; commissions $122083.54
04-frozen-atr: NAV 153.9192; DD 20.7792%; trades 5923; minimum/year 428; commissions $117176.80
05-risk-sizing: NAV 149.8877; DD 7.6112%; trades 5923; minimum/year 428; commissions $101059.75

ES
01-core: NAV 122.7332; DD 22.6676%; trades 7609; minimum/year 578; commissions $163871.36
02-breakout-buffer: NAV 118.0461; DD 23.5035%; trades 7471; minimum/year 560; commissions $161329.86
03-efficiency: NAV 102.9300; DD 24.5821%; trades 5982; minimum/year 458; commissions $129465.08
04-frozen-atr: NAV 108.3873; DD 17.9755%; trades 5803; minimum/year 450; commissions $125615.05
05-risk-sizing: NAV 109.6734; DD 9.6390%; trades 5803; minimum/year 450; commissions $113702.13

VALIDATION
Training2016-2020, validation2021-2023, descriptive test2024-2026. No parameter selection done. NQ/ES and these periods have been examined before; they are not untouched holdouts. Per-window metrics are in comparison.json. Future generalization claims require unseen tickers or prospective data, fixed budget, equal market weighting and parameter-neighborhood checks before selection.

RESULT
Simplification did not improve on the optimized original strategy. Buffer/efficiency did not improve both markets in these presets. Frozen ATR improved NAV/DD in both relative to stage03; volatility sizing lowered DD but failed4% in both. This is an implementation and ablation baseline, not a profitable/generalized strategy claim.

TESTS
Native self-test: LONG/SHORT, scale invariance, stop cannot widen, current-bar correction/timing, flat bars, invalid configuration. Managed: LONG/SHORT scale invariance, serialized checkpoints, correction, timing and validation. Six native/managed outputs matched within1e-9 on400bars for each direction.

OPTIONAL EFFICIENCY CONTROLS (2026-11-20)
ChopFilter.Smoothing: EMA period 1..10000, default 1 (exact raw value).
ChopFilter.Hysteresis: 0..MinEfficiency, default 0.
Gate opens when smoothed efficiency >= MinEfficiency; closes below MinEfficiency-Hysteresis. EMA seeds on first valid raw efficiency. State updates on completed bars even during positions; gate affects entries only. Defaults preserve previous behavior and reproduced Rank 1 full-history metrics exactly.
Outputs added: MT2_EFFICIENCY_SMOOTHED and MT2_EFFICIENCY_PASS. Raw MT2_EFFICIENCY unchanged. Managed checkpoint schema is mt2-v2; old checkpoints require fresh replay.
Native/managed LONG and SHORT parity passed on 400 bars with all eight outputs; smoothing/hysteresis boundary, checkpoint and correction tests passed.
32 adaptive trials and controlled ablations: C:\Roots\Backtesting\MarketTrend2\efficiency-tpe-20261120\export\report.txt
New test DLL: C:\Roots\Backtesting\MarketTrend2\efficiency-build\FIG.StudyCollections.MarketTrend2.dll
Rank 1 increased both market NAVs but did not meet 4% DD. Rank 3 fails the ES 60-trades/year minimum. No automatic production parameter replacement.

ADX TREND (2026-11-20)
Optional ADXTrend section; EnableEntry and EnableExit default false. Existing MT2 configurations remain valid. Wilder directional movement uses Length transitions (default14); ADX seeds from Smoothing DX observations (default14), then Wilder smoothing. First ADX is ready after Length+Smoothing completed bars. Zero-range flat data produces DI=ADX=0. Strength does not determine direction: signed ADXBIAS=PLUSDI-MINUSDI.
Parameters: EnableEntry, EnableExit, Length, Smoothing, MinADX (0..100, default0), EntryBiasThreshold and ExitBiasThreshold (-100..100, default0), RequireEntryAdxBiasChange (defaultfalse), ConfirmationBars_Entry and ConfirmationBars_Exit (positive integers, default1).
Entry: LONG bias>=EntryBiasThreshold; SHORT bias<=EntryBiasThreshold; ADX>=MinADX; optional strictly improving directional bias on each qualifying bar. Consecutive entry confirmations update on all completed bars and combine with existing slope/breakout/efficiency gates. Full ADX warmup required for entry even with MinADX=0.
Exit: LONG bias<=ExitBiasThreshold; SHORT bias>=ExitBiasThreshold, confirmed consecutively while holding. ADX exit is independent of other exits, reason4. ADX exit takes reason priority on simultaneous exits. No same-bar reentry. Entry and exit thresholds are signed, not automatically negated for SHORT. Dynamic bias exits are not implemented in MT2; unsupported fields are rejected.
Outputs: MT2_ADX, MT2_ADXBIAS, MT2_PLUSDI, MT2_MINUSDI (null until respective warmup completes). Price scaling does not change these dimensionless values. Managed checkpoint schema mt2-v3 requires fresh replay of older checkpoints.
Built native DLL: C:\Roots\Backtesting\MarketTrend2\adx-build\FIG.StudyCollections.MarketTrend2.dll
Example LONG configuration: C:\Roots\Backtesting\MarketTrend2\adx-build\example-parameters.json (starter settings, not optimized).
Tests: known monotonic/flat/mirrored numerical vectors and warmup; native self-test; managed checkpoint/correction/completed-bar tests; native/managed parity on all12 outputs over400 bars in LONG and SHORT; disabled-mode original fixture outputs match exactly.

DONCHIAN BREAKOUT (2026-11-20)
DonchianBreakout replaces the legacy Breakout section; supplying both is rejected. Legacy Breakout maps to entry enabled, exit disabled, one entry confirmation, Length_Entry=Length and BufferATR_Entry=BufferATR. Old fixture outputs match exactly.
Fields: EnableEntry (defaulttrue), EnableExit (defaultfalse), Length_Entry (40), Length_Exit (20), BufferATR_Entry (0), BufferATR_Exit (0), ConfirmationBars_Entry (1), ConfirmationBars_Exit (1).
Channels use prior completed bars, excluding the evaluated bar. LONG enters on close > prior highest high + entry buffer*ATR; SHORT mirrors below prior lowest low. LONG exits on close < prior lowest low - exit buffer*ATR; SHORT mirrors above prior highest high. Comparisons are strict; touching the boundary does not qualify. Buffers use current completed-bar ATR, not entry-frozen ATR. Consecutive confirmations require a fresh break of the rolling channel each qualifying bar; failures reset the counter. Exit counts accrue only while holding. Other entry filters still apply; ATR and slope exits remain available. No same-bar reentry.
Exit reason5 identifies Donchian; priority ADX, Donchian, ATR/slope for simultaneous conditions. Execution remains on host's next bar under existing model, not a guaranteed stop fill.
Outputs: MT2_DONCHIAN_UPPER, MT2_DONCHIAN_LOWER, MT2_DONCHIAN_EXIT_UPPER, MT2_DONCHIAN_EXIT_LOWER, null before channel warmup. Managed checkpoint schema mt2-v4; older checkpoints need fresh replay.
Tests passed: numerical boundaries, buffers, confirmation/reset, LONG/SHORT symmetry; all16 outputs native/managed parity on400 bars, real Donchian exit events; scale invariance, checkpoint restore and correction; old12 outputs identical for legacy configs.
Required new DLL: C:\Roots\Backtesting\MarketTrend2\donchian-build\FIG.StudyCollections.MarketTrend2.dll

TSI TREND (2026-11-20)
Optional TSITrend: EnableEntry=false, EnableExit=false, LongLength=25, ShortLength=13, EntryThreshold=0, ExitThreshold=0, ConfirmationBars_Entry=1, ConfirmationBars_Exit=1.
TSI = 100 * EMA_short(EMA_long(close change)) / EMA_short(EMA_long(abs(close change))). Each EMA seeds with its first period's arithmetic mean. First valid value after LongLength+ShortLength completed closes; zero denominator yields zero. Values clamp to [-100,100]. Periods and confirmations accept integers 1..10000; thresholds accept finite signed values [-100,100]. Unknown fields rejected.
LONG entry >= EntryThreshold; SHORT entry <= EntryThreshold. LONG exit <= ExitThreshold; SHORT exit >= ExitThreshold. Thresholds are not automatically mirrored. Entry is an additional AND filter; exits combine with existing exits using OR. Consecutive failures reset counts; exit counts only accrue while holding. No same-bar reentry. Exit reason6; simultaneous priority is ADX, Donchian, TSI, ATR/slope. This is a completed-bar signal, not a guaranteed intrabar fill.
Outputs: MT2_TSI (null during warmup), MT2_TSI_ENTRY_PASS, MT2_TSI_EXIT_PASS. Pass outputs expose confirmed qualifications independently of enable flags. Managed checkpoint schema mt2-v5 requires fresh replay of older checkpoints.
Native and managed tests cover reference numerical values, flat/mirrored series, warmup, confirmation resets, signed thresholds, checkpoint restoration and corrections. Native/managed LONG and SHORT parity and disabled-mode backward compatibility checked.
Built DLL: C:\Roots\Backtesting\MarketTrend2\tsi-build\FIG.StudyCollections.MarketTrend2.dll
Controlled comparison: C:\Roots\Backtesting\MarketTrend2\tsi-controlled-20261120\export
No production defaults replaced. Compare predefined 20/10, 25/13 and 30/16 lengths at zero thresholds, confirmation1, entry-only/exit-only/both; all existing settings fixed. Primary pair25/13; neighboring pairs are sensitivity checks, not an adaptive search.

EARLY BREAKOUT FAILURE EXIT (2026-11-20)
EarlyBreakoutFailureTrend defaults: EnableExit=false, MaxBarsAfterEntry=6, BreakoutBufferATR=0, MaxFavorableProgressATR=0.5, ConfirmationBars_Exit=1.
At the entry SIGNAL, freeze the preceding Donchian entry channel boundary, completed close and existing strategy ATR. Arm only if Donchian entry is enabled and ready. Subsequent completed bars1..MaxBarsAfterEntry qualify when close crosses back inside the frozen channel by at least BreakoutBufferATR*entryATR, and maximum favorable high/low progress since the signal stays STRICTLY below MaxFavorableProgressATR. LONG tests below upper boundary; SHORT above lower boundary. Threshold equality qualifies for reentry into channel; progress equality disables failure. Consecutive confirmations reset on a nonqualifying bar; expiry ends eligibility. Entry bar highs/lows excluded from progress. Current completed-bar high/low contributes before exit testing, avoiding assumptions about intrabar event order. This is signal-relative, not fill-relative; host execution remains next-bar timing, not a guaranteed stop price.
Exit reason7 takes diagnostic priority on simultaneous exits; other exits remain unchanged. No same-bar reentry. New state participates in native snapshots and managed checkpoint serialization; managed schema mt2-v6 requires replay of older checkpoints. Both flags of TSI remain disabled in experiment configs.
Tests: native LONG/SHORT boundary, progress threshold, reset, expiry, disabled behavior and invalid confirmation settings; native/managed400bar parity with enabled feature; scale, checkpoint, correction tests. New isolated build in C:\Roots\Backtesting\MarketTrend2\early-failure-build. No production DLL replacement.

CONDITIONAL PROFIT PROTECTION (2026-11-20)
Optional ProfitProtectionTrend: EnableExit=false, ActivationATR=3, GivebackFraction=0.5, ConfirmationBars_Exit=1. ActivationATR finite >0, GivebackFraction finite strictly between0and1, confirmations integer1..10000. Unknown fields rejected. Existing configs remain valid.
Freeze completed close and strategy ATR at entry SIGNAL. On subsequent completed bars track peak favorable CLOSE progress in entryATR units. After peak>=ActivationATR, close progress<=peak*(1-GivebackFraction) qualifies; consecutive confirmations required, failure resets count. Peak never decreases; price scaling and LONG/SHORT symmetry preserved. Comparisons use relative1e-12 tolerance in ATR units for floating equality stability. This is signal-relative progress, not broker fill or net-profit accounting; commissions/slippage may make realized profit smaller or negative. No intrabar guaranteed stop execution. Existing host next-bar execution unchanged.
Exit reason8 takes diagnostic priority; existing exits still available and no same-bar reentry. TSI and early failure are disabled in controlled experiment. State copies and serialized checkpoints include entry, peak and count. Managed checkpoint schema mt2-v7 requires fresh replay of older checkpoints.
Tests: LONG/SHORT activation and retracement equality, consecutive confirmation/reset, peak advancement, disabled/zeroATR and invalid config boundaries. Native/managed all19 outputs match400bars each direction with10LONG/9SHORT profit exits. Managed scale invariance, checkpoint restore, corrections and completed-bar timing pass. Legacy disabled outputs exactly unchanged. Full native comparison reconciles trades to equity and checks cap and binary/data hashes.
Isolated DLL: C:\Roots\Backtesting\MarketTrend2\profit-protection-build\FIG.StudyCollections.MarketTrend2.dll
Controlled comparison: C:\Roots\Backtesting\MarketTrend2\profit-protection-controlled-v2-20261120\export
Production DLLs/default params not replaced.
