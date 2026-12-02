#pragma once
#include "fig/studies/collection_plugin.hpp"
#include "wilder_adx.hpp"
#include "atr_trailing.hpp"
#include "profit_protection.hpp"
#include "bias_delta.hpp"
#include "early_failure.hpp"
#include "extension_rebound.hpp"
#include "bb_traversal.hpp"
#include "price_loss_brake.hpp"
#include "dynamic_donchian.hpp"
#include <deque>
#include <set>
namespace mt
{
using fig::PriceBar;
using fig::StudyBar;
inline void put(StudyBar& bar, const std::string& k, Opt value)
{
    if (value)
        bar.studies[k] = value->number();
    else
        bar.studies[k] = std::nullopt;
}
inline int filter(int v, const std::string& direction)
{
    return direction == "LONG" ? std::max(0, v) : direction == "SHORT" ? std::min(0, v) : v;
}
struct Confirmation
{
    int count{}, previous{};
    int update(int raw, int required)
    {
        count = raw == 0 ? 0 : raw == previous ? std::min(count, required - 1) + 1 : 1;
        previous = raw;
        return count >= required ? raw : 0;
    }
};
struct EmaPair
{
    int count{};
    D x, y;
    bool step(int length, D a, D b)
    {
        if (count < length)
        {
            x = x + a;
            y = y + b;
            if (++count < length)
                return false;
            x = x / length;
            y = y / length;
        }
        else
        {
            auto alpha = D(2) / (length + 1);
            x = x + alpha * (a - x);
            y = y + alpha * (b - y);
        }
        return true;
    }
};
struct WilderRsi
{
    D gain, loss;
    int changes{};
    Opt step(D d, int length)
    {
        D g = cmp(d, 0) > 0 ? d : D{}, l = cmp(d, 0) < 0 ? absd(d) : D{};
        if (changes < length)
        {
            gain = gain + g;
            loss = loss + l;
            if (++changes < length)
                return {};
            gain = gain / length;
            loss = loss / length;
        }
        else
        {
            gain = (gain * (length - 1) + g) / length;
            loss = (loss * (length - 1) + l) / length;
        }
        return cmp(loss, 0) == 0 ? D(cmp(gain, 0) == 0 ? 50 : 100) : D(100) - D(100) / (D(1) + gain / loss);
    }
};
struct Line
{
    int n;
    std::deque<double> values;
    double sum{}, xy{};
    Opt ma, sem;
    explicit Line(int length) : n(length)
    {
    }
    void update(double next, bool needSem = true)
    {
        if (values.size() == size_t(n))
        {
            auto old = values.front();
            values.pop_front();
            if (needSem) xy += sum + next - old * (n + 1.);
            sum += next - old;
            values.push_back(next);
        }
        else
        {
            values.push_back(next);
            if (values.size() == size_t(n))
                for (int i = 0; i < n; ++i)
                {
                    double y = values[n - 1 - i];
                    sum += y;
                    if (needSem) xy += (i + 1.) * y;
                }
        }
        ma = D::from(sum / n);
        if (!needSem) return;
        double x = n * (n + 1.) / 2, den = n * (n * (n + 1.) * (2. * n + 1) / 6) - x * x;
        if (den)
            sem = D::from((sum - ((n * xy - x * sum) / den) * x) / n);
    }
};
struct SlopeLine
{
    std::string label, maKey, slopeKey, trendKey;
    Line line;
    std::deque<D> past;
};
struct ScoreAverage
{
    int length;
    std::deque<int> history;
    D total;
    explicit ScoreAverage(int period) : length(period) {}
    Opt update(int votes, int voters)
    {
        if (history.size() == size_t(length))
        {
            total = total - D(history.front());
            history.pop_front();
        }
        history.push_back(votes);
        total = total + D(votes);
        if (history.size() < size_t(length)) return {};
        return total / (D(length) * D(voters));
    }
};
struct Slope
{
    std::string tag, dir;
    int back, confirm;
    D flat, threshold, align;
    bool normalizeAtr{};
    ProtectionAtr normalizationAtr;
    ScoreAverage slopeAverage, alignmentAverage;
    Confirmation c;
    std::vector<SlopeLine> lines;
    Slope(Obj o, bool scoped, bool grouped = false)
        : tag(str(o, "Tag", "SlopeTrend")), dir(str(o, "Direction", "")), back(positive(o, grouped ? "SlopeLookback" : "SlopeTrendLookback", 6)),
          confirm(entryConfirmation(o, 3)), flat(dec(o, grouped ? "FlatThreshold" : "SlopeTrendFlatThreshold", 0)),
          threshold(dec(o, grouped ? "ScoreThreshold" : "SlopeScoreThreshold", D::parse("0.6"))), align(dec(o, "AlignmentScoreThreshold", 0)),
          normalizationAtr(positive(o, "SlopeATRLength", 14)),
          slopeAverage(positive(o, "SlopeSmoothing", 14)), alignmentAverage(positive(o, "AlignementSmoothing", 14))
    {
        if (cmp(flat, 0) < 0 || cmp(threshold, 0) <= 0 || cmp(threshold, 1) > 0 || cmp(align, 0) < 0 || cmp(align, 1) >= 0)
            throw std::invalid_argument("Invalid slope thresholds");
        const auto normalization = str(o, "SlopeNormalization", "Raw");
        if (normalization != "Raw" && normalization != "ATR")
            throw std::invalid_argument("SlopeNormalization must be Raw or ATR");
        normalizeAtr = normalization == "ATR";
        auto add = [&](int n, std::string label)
        {
            auto scaled = std::round((D(n) * dec(o, grouped ? "MAMultiplier" : "TrendMAMultiplier", 1)).number());
            if (scaled < 1 || scaled > INT_MAX - 2000 || label.empty())
                throw std::invalid_argument("Invalid slope MA");
            auto period = static_cast<int>(scaled);
            if (period < 1)
                throw std::invalid_argument("Invalid scaled MA");
            if (scoped) label = tag + "_" + label;
            const auto slopeKey = label + "_Slope" + std::to_string(back);
            lines.push_back({label, "MA" + label, slopeKey, slopeKey + "_Trend", Line(period), {}});
        };
        if (auto a = field(o, "SlopeTrendMALabels"))
        {
            for (auto e : objects(a))
                add(positive(e, "N", 1), str(e, "Label", ""));
        }
        else
            for (auto [n, name] : std::vector<std::pair<int, std::string>>{{25, "L4"},
                                                                           {65, "L3"},
                                                                           {130, "L2"},
                                                                           {170, "L1"},
                                                                           {276, "C1"},
                                                                           {552, "C2"},
                                                                           {828, "C3"},
                                                                           {1380, "C5"},
                                                                           {2208, "C8"},
                                                                           {3588, "C13"}})
                add(n, name);
        std::sort(lines.begin(), lines.end(), [](auto& a, auto& b) { return a.line.n < b.line.n; });
        std::set<std::string> labels;
        std::set<int> periods;
        for (auto& l : lines)
            if (!labels.insert(l.label).second || !periods.insert(l.line.n).second)
                throw std::invalid_argument("Duplicate slope MA");
        if (lines.size() < 2)
            throw std::invalid_argument("Slope requires multiple MAs");
    }
    Opt score, alignmentScore, confirmedTrend, rawTrend;
    void update(double price, StudyBar* output)
    {
        const bool atrReady = !normalizeAtr || (normalizationAtr.value && cmp(*normalizationAtr.value, 0) > 0);
        bool ready = atrReady;
        if (!atrReady) {
            slopeAverage.history.clear(); slopeAverage.total = D{};
            alignmentAverage.history.clear(); alignmentAverage.total = D{};
        }
        int slopes = 0, alignment = 0;
        Opt previous;
        for (auto& l : lines)
        {
            l.line.update(price, false);
            D ma = *l.line.ma;
            if (output) put(*output, l.maKey, ma);
            Opt slope, sign;
            if (l.past.size() == size_t(back))
            {
                slope = ma - l.past.front();
                if (back != 1) slope = *slope / back;
                l.past.pop_front();
                if (normalizeAtr && atrReady) slope = *slope / *normalizationAtr.value;
                int d = !atrReady || cmp(absd(*slope), flat) <= 0 ? 0 : cmp(*slope, 0);
                sign = d;
                slopes += d;
            }
            else
                ready = false;
            l.past.push_back(ma);
            if (output) put(*output, l.slopeKey, slope);
            if (output) put(*output, l.trendKey, sign);
            if (previous)
                alignment += cmp(*previous, ma);
            previous = ma;
        }
        Opt s, a, r, t;
        int raw = 0;
        if (ready)
        {
            s = slopeAverage.update(slopes, int(lines.size()));
            a = alignmentAverage.update(alignment, int(lines.size() - 1));
        }
        if (s && a)
        {
            raw = filter(cmp(*s, threshold) >= 0 && cmp(*a, align) > 0                 ? 1
                         : cmp(*s, D(0) - threshold) <= 0 && cmp(*a, D(0) - align) < 0 ? -1
                                                                                       : 0,
                         dir);
            r = raw;
        }
        int result = c.update(raw, confirm);
        if (s && a)
            t = result;
        score = s;
        alignmentScore = a;
        confirmedTrend = t;
        rawTrend = r;
        if (output) put(*output, tag + "_SlopeScore", s);
        if (output) put(*output, tag + "_AlignmentScore", a);
        if (output) put(*output, tag + "_RawTrend", r);
        if (output) put(*output, tag + "_TREND", t);
        if (output) put(*output, tag + "_ConfirmationCount", D(c.count));
    }
    void process(StudyBar& bar, double price) { update(price, &bar); }
};
struct RefLineTrend
{
    Line price, reference;
    std::string source;
    bool priceMA, referenceMA;
    Opt priceValue, referenceValue;
    int side{};
    int entryBars, exitBars, entrySide{}, confirmedSide{};
    bool exitConfirmed{};
    Confirmation exitConfirmation;
    Confirmation confirmation;
    RefLineTrend(Obj o, int direction)
        : price(positive(o,"PricePeriod",4)), reference(positive(o,"ReferencePeriod",130)),
          source(str(o,"Source","ohlc4")), priceMA(str(o,"PriceLine","MA") == "MA"),
          referenceMA(str(o,"ReferenceLine","MA") == "MA"),
          entryBars(field(o, "ConfirmationBars_Entry") ? positive(o, "ConfirmationBars_Entry", 1) : positive(o, "ConfirmationBars", 1)),
          exitBars(positive(o, "ConfirmationBars_Exit", 1)), entrySide(direction)
    {
        if ((!priceMA && (str(o,"PriceLine","MA") != "SEM" || price.n < 2)) ||
            (!referenceMA && (str(o,"ReferenceLine","MA") != "SEM" || reference.n < 2)) ||
            !std::set<std::string>{"close","open","high","low","hl2","hlc3","ohlc4"}.contains(source))
            throw std::invalid_argument("Invalid RefLineTrend configuration");
    }
    void update(const PriceBar& bar)
    {
        D o=D::price(double(bar.open)), h=D::price(double(bar.high)), l=D::price(double(bar.low)), c=D::price(double(bar.close));
        D v = source=="close" ? c : source=="open" ? o : source=="high" ? h : source=="low" ? l :
              source=="hl2" ? (h+l)/2 : source=="hlc3" ? (h+l+c)/3 : (o+h+l+c)/4;
        price.update(v.number(), !priceMA);
        reference.update(v.number(), !referenceMA);
        if (price.values.size() == size_t(price.n)) priceValue = priceMA ? price.ma : price.sem;
        if (reference.values.size() == size_t(reference.n)) referenceValue = referenceMA ? reference.ma : reference.sem;
        side = priceValue && referenceValue ? cmp(*priceValue,*referenceValue) : 0;
        confirmedSide = confirmation.update(side == entrySide ? side : 0, entryBars);
        const bool exitCondition = priceValue && referenceValue && side != entrySide;
        exitConfirmed = exitConfirmation.update(exitCondition ? 1 : 0, exitBars) != 0;
    }
};
struct GroupTsi
{
    int longLength, shortLength, entryLookback, exitLookback, entryBars;
    bool requireSlope, exitOnReversal;
    D entryThreshold, exitThreshold;
    EmaPair slow, fast;
    Opt previousClose, value, entrySlope, exitSlope;
    std::deque<D> history;
    Confirmation entryCount;
    int entrySide{};
    bool exitCondition{};

    GroupTsi(Obj o, int side)
        : longLength(positive(o, "LongLength", 24)), shortLength(positive(o, "ShortLength", 5)),
          entryLookback(positive(o, "TSISlopeLookbackBars_Entry", 2)), exitLookback(positive(o, "TSISlopeLookbackBars_Exit", 10)),
          entryBars(entryConfirmation(o, 2)), requireSlope(flag(o, "TSIRequireEntrySlope", true)),
          exitOnReversal(flag(o, "TSIExitOnSlopeReversal", true)),
          entryThreshold(dec(o, "EntryThreshold", dec(o, "Threshold", D(side * 16)))),
          exitThreshold(dec(o, "ExitThreshold", entryThreshold))
    {
        if (cmp(absd(entryThreshold), 100) > 0 || cmp(absd(exitThreshold), 100) > 0)
            throw std::invalid_argument("TSI thresholds must be within [-100,100]");
    }
    void update(D close, int side)
    {
        auto prior = previousClose;
        previousClose = close;
        if (!prior) return;
        D delta = close - *prior;
        if (!slow.step(longLength, delta, absd(delta)) || !fast.step(shortLength, slow.x, slow.y)) return;
        value = cmp(fast.y, 0) == 0 ? D{} : D(100) * fast.x / fast.y;
        auto slope = [&](int bars) -> Opt {
            if (history.size() < size_t(bars)) return {};
            return (*value - history[history.size() - bars]) / bars;
        };
        entrySlope = slope(entryLookback);
        exitSlope = slope(exitLookback);
        if (history.size() == size_t(std::max(entryLookback, exitLookback))) history.pop_front();
        history.push_back(*value);
        bool passes = side * cmp(*value, entryThreshold) >= 0 &&
                      (!requireSlope || (entrySlope && side * cmp(*entrySlope, 0) > 0));
        entrySide = entryCount.update(passes ? side : 0, entryBars);
        exitCondition = side * cmp(*value, exitThreshold) < 0 ||
                        (exitOnReversal && exitSlope && side * cmp(*exitSlope, 0) < 0);
    }
};
struct PriceSlopeMA
{
    std::deque<D> closes, averages;
    D sum;
    Opt value, slope;
    std::optional<int> update(D close, int period, int lookback)
    {
        if (closes.size() == size_t(period))
        {
            sum = sum - closes.front();
            closes.pop_front();
        }
        closes.push_back(close);
        sum = sum + close;
        if (closes.size() < size_t(period)) return {};
        value = sum / period;
        std::optional<int> direction;
        if (averages.size() == size_t(lookback))
        {
            direction = cmp(*value, averages.front());
            slope = (*value - averages.front()) / lookback;
            averages.pop_front();
        }
        averages.push_back(*value);
        return direction;
    }
};
struct EntryEma
{
    int direction;
    int length{}, slopeBars{}, count{};
    D ema{};
    std::deque<D> history;
    bool passes{};
    void advance(D close)
    {
        if (count < length)
        {
            ema = ema + close;
            if (++count < length) return;
            ema = ema / length;
        }
        else
            ema = ema + (close - ema) * D(2) / (D(length) + D(1));
        passes = direction * cmp(close, ema) > 0;
        if (slopeBars)
        {
            passes = passes && history.size() == size_t(slopeBars) && direction * cmp(ema, history.front()) > 0;
            if (history.size() == size_t(slopeBars)) history.pop_front();
            history.push_back(ema);
        }
    }
};
struct Oscillator
{
    std::string type, tag, dir;
    int seconds, length, shortLen, confirm, slopeLookback, entryLookback, exitLookback;
    D high, low, mult;
    std::optional<int64_t> bucket;
    D active;
    Opt prev, value, middle, upper, lower, trend, raw, exitThreshold, oscillatorSlope, maSlope;
    bool exitArmed{}, exitOnSlopeReversal{}, requireEntrySlope{};
    WilderRsi rsi;
    int bbRsiLength{}, rsiConfirm{1}, rsiSide{};
    D rsiEntryThreshold, rsiExitThreshold;
    Opt previousRsiClose, bbRsi;
    Confirmation rsiCount;
    D origin, sum, offsets, squares;
    std::deque<D> window;
    int priceMA{}, maEntryBars{}, maExitBars{};
    bool maEntry{}, maExit{};
    int exitPeriod{};
    PriceSlopeMA entryMA, exitMA;
    
    bool nestedPrice{};
    int priceConfirm{1}, adxConfirm{1}, priceSide{}, adxSide{};
    Confirmation priceCount, adxCount;
    std::optional<WilderAdx> bbAdx;
    PriceBar ohlcBar{};
    int donchianEntryLength{}, donchianExitLength{};
    std::optional<DynamicDonchian> dynamicDonchian;
    Opt priceAverage, priorUpper, priorLower, exitSlope;
    std::optional<decltype(PriceBar::high)> channelUpper;
    std::optional<decltype(PriceBar::low)> channelLower;
    Confirmation channelCount, bandCount;
    int channelEntryBars{1}, bandEntryBars{1};
    bool donchianActive{}, freshEntryBreak{};
    std::deque<std::pair<decltype(PriceBar::high), decltype(PriceBar::low)>> donchianRange;
    D adxEntry{}, adxExit{};
    BiasDelta adxBiasDelta;
    bool dynamicAdxExit{};
    Opt adxStartBias, adxExtremeBias, effectiveAdxExit;
    bool requireEntryAdxBiasChange{};
    Opt adxBias, previousAdxBias;
    EmaPair slow, fast;
    Confirmation c;
    ComponentSwitch bandsGate, channelGate, priceGate, adxGate, rsiGate;
    ComponentSwitch slopeGate, refGate, tsiGate, atrGate, spikeGate, givebackGate;
    std::optional<ATRTrailingTrend> trailingAtr;
    std::optional<SpikeTrend> spike;
    std::optional<PriceLossBrake> lossBrake;
    ComponentSwitch lossBrakeGate;
    std::optional<BBTraversal> traversal;
    ComponentSwitch traversalGate;
    std::optional<ExtensionRebound> extension;
    ComponentSwitch extensionGate;
    int extensionCount{};
    ComponentSwitch earlyGate;
    std::optional<EarlyFailure> earlyFailure;
    std::optional<ProfitGivebackTrend> profitGiveback;
    std::optional<GroupTsi> groupTsi;
    std::optional<RefLineTrend> refLines;
    std::optional<Slope> groupSlope;
    EntryEma entryEma{1};
    bool groupMode{}, channelExitBreak{};
    bool needsFreshEntry() const { return donchianEntryLength && (!groupMode || channelGate.entry); }
    bool useBands{true};
    Oscillator(std::string t, Obj o, int source, bool grouped = false)
        : type(t), tag(str(o, "Tag", t == "BB" ? "HourlyBBLong" : "Hourly" + t)),
          dir(str(o, "Direction", t == "BB" ? "LONG" : "")), seconds(interval(o, "Interval", 3600, source)),
          length(positive(o,
                          t == "TSI" ? "LongLength" : "Length",
                          t == "TSI"  ? 25
                          : t == "BB" ? 20
                                      : 14)),
          shortLen(positive(o, "ShortLength", 13)), confirm(positive(o, "ConfirmationBars", 2)),
          slopeLookback(t != "BB" ? positive(o, "SlopeLookbackBars", 1) : 1),
          entryLookback(t == "TSI" ? positive(o, "TSISlopeLookbackBars_Entry", positive(o, "SlopeLookbackBars_Entry", slopeLookback)) : slopeLookback),
          exitLookback(t == "TSI" ? positive(o, "TSISlopeLookbackBars_Exit", positive(o, "SlopeLookbackBars_Exit", slopeLookback)) : slopeLookback),
          high(dec(o, "BullishThreshold", t == "TSI" ? 5 : 55)), low(dec(o, "BearishThreshold", t == "TSI" ? -5 : 45)),
          mult(dec(o, "StdDevMultiplier", 2))
    {
        groupMode = grouped;
        entryEma.direction = dir == "SHORT" ? -1 : 1;
        if (flag(o, "UseEntryEMA", false)) entryEma.length = positive(o, "EntryEMALength", 5);
        entryEma.slopeBars = integer(o, "EntryEMASlopeLookback", 2);
        if (entryEma.slopeBars < 0) throw std::invalid_argument("EntryEMASlopeLookback");
        if (grouped)
        {
            spikeGate = componentSwitch(o, "SpikeTrend");
            if (spikeGate.enabled()) spike.emplace(field(o, "SpikeTrend").GetObject());
            givebackGate = componentSwitch(o, "ProfitGivebackTrend");
            if (givebackGate.enabled()) profitGiveback.emplace(field(o, "ProfitGivebackTrend").GetObject());
            atrGate = componentSwitch(o, "ATRTrailingTrend");
            if (atrGate.enabled()) trailingAtr.emplace(field(o, "ATRTrailingTrend").GetObject());
            tsiGate = componentSwitch(o, "TSITrend");
            if (tsiGate.enabled()) groupTsi.emplace(field(o, "TSITrend").GetObject(), dir == "SHORT" ? -1 : 1);
            refGate = componentSwitch(o, "RefLineTrend");
            if (auto ref = field(o, "RefLineTrend")) refLines.emplace(ref.GetObject(), dir == "SHORT" ? -1 : 1);
            slopeGate = componentSwitch(o, "SlopeTrend");
            if (slopeGate.enabled())
            {
                groupSlope.emplace(field(o, "SlopeTrend").GetObject(), false, true);
                groupSlope->dir = dir;
            }
            bandsGate = componentSwitch(o, "BBTrend");
            channelGate = componentSwitch(o, "DonchianBreakout");
            priceGate = componentSwitch(o, "PriceTrend");
            adxGate = componentSwitch(o, "ADXTrend");
            rsiGate = componentSwitch(o, "RSITrend");
            lossBrakeGate=componentSwitch(o,"PriceLossBrakeTrend");
            if(lossBrakeGate.enabled()) {
                if(lossBrakeGate.entry)throw std::invalid_argument("PriceLossBrakeTrend is exit-only");
                lossBrake.emplace(field(o,"PriceLossBrakeTrend").GetObject(),dir=="LONG"?1:-1);
            }
            traversalGate=componentSwitch(o,"BBTraversalExitTrend");
            if(traversalGate.enabled()) {
                if(traversalGate.entry)throw std::invalid_argument("BBTraversalExitTrend is exit-only");
                traversal.emplace(field(o,"BBTraversalExitTrend").GetObject(),dir=="LONG"?1:-1);
            }
            extensionGate=componentSwitch(o,"ExtensionReboundTrend");
            if(extensionGate.enabled()) {
                extension.emplace(field(o,"ExtensionReboundTrend").GetObject(),dir=="LONG"?1:-1);
            }
            earlyGate = componentSwitch(o, "EarlyBreakoutFailureTrend");
            if (earlyGate.enabled()) {
                auto p = field(o, "EarlyBreakoutFailureTrend").GetObject();
                if (earlyGate.entry || !channelGate.entry || !adxGate.enabled())
                    throw std::invalid_argument("EarlyBreakoutFailureTrend requires Donchian entry and enabled ADXTrend; exit-only");
                earlyGate.exitBars = positive(p, "ConfirmationBars_Exit", 2);
                earlyFailure.emplace(p,dir=="LONG"?1:-1);
            }
        }
        requireEntrySlope = type != "BB" && flag(o, "RequireEntrySlope", false);
        exitOnSlopeReversal = type != "BB" && flag(o, "ExitOnSlopeReversal", false);
        if (type == "TSI")
        {
            requireEntrySlope = flag(o, "TSIRequireEntrySlope", requireEntrySlope);
            exitOnSlopeReversal = flag(o, "TSIExitOnSlopeReversal", exitOnSlopeReversal);
        }
        if (type == "TSI" || type == "BB")
        {
            exitPeriod = priceMA = positive(o, "PriceMA", 4);
            maEntry = flag(o, "MAEntrySlope", false);
            maExit = flag(o, "MAExitOnSlopeReversal", false);
            maEntryBars = positive(o, "MASlopeLookbackBars_Entry", 1);
            maExitBars = positive(o, "MASlopeLookbackBars_Exit", 1);
        }
        if (type == "BB")
        {
            const auto price = field(o, "PriceTrend"), adx = field(o, "ADXTrend");
            auto channel = field(o, "DonchianBreakout");
            if (channel && (grouped ? channelGate.enabled() : flag(channel.GetObject(), "Enable", false)))
            {
                auto params = channel.GetObject();
                const int legacyLength = positive(params, "Length", 20);
                donchianEntryLength = positive(params, "Length_Entry", legacyLength);
                donchianExitLength = positive(params, "Length_Exit", legacyLength);
                if(flag(params,"UseDynamicExitLength",false)) {
                    if(!channelGate.exit)throw std::invalid_argument("Dynamic Donchian exit length requires EnableExit");
                    dynamicDonchian.emplace(params);
                }
                channelEntryBars = entryConfirmation(channel.GetObject(), 1);
            }
            auto nestedRsi = field(o, "RSITrend");
            if (nestedRsi && (grouped ? rsiGate.enabled() : flag(nestedRsi.GetObject(), "Enable", true)))
            {
                auto p = nestedRsi.GetObject();
                bbRsiLength = positive(p, "Length", 38);
                rsiEntryThreshold = field(p, "EntryThreshold") ? dec(p, "EntryThreshold", {}) : dec(p, "Threshold", D::parse("43.5"));
                rsiExitThreshold = dec(p, "ExitThreshold", rsiEntryThreshold);
                if (cmp(rsiEntryThreshold, 0) < 0 || cmp(rsiEntryThreshold, 100) > 0 ||
                    cmp(rsiExitThreshold, 0) < 0 || cmp(rsiExitThreshold, 100) > 0)
                    throw std::invalid_argument("BB RSI threshold must be within [0,100]");
                rsiConfirm = entryConfirmation(p, 4);
            }
            if (price || adx || bbRsiLength) confirm = positive(o, "ConfirmationBars", 1);
            if (price)
            {
                auto p = price.GetObject();
                nestedPrice = grouped ? priceGate.enabled() : flag(p, "Enable", false);
                const int legacyPeriod = positive(p, "PriceMA", 4);
                priceMA = nestedPrice ? positive(p, "PriceMAEntry", legacyPeriod) : 0;
                exitPeriod = nestedPrice ? positive(p, "PriceMAExit", legacyPeriod) : 0;
                maEntry = nestedPrice;
                maExit = nestedPrice;
                maEntryBars = positive(p, "SlopeLookbackBars_Entry", 1);
                maExitBars = positive(p, "SlopeLookbackBars_Exit", 1);
                priceConfirm = entryConfirmation(p, 1);
            }
            if (adx && (grouped ? adxGate.enabled() : flag(adx.GetObject(), "Enable", false)))
            {
                auto p = adx.GetObject();
                bbAdx.emplace(positive(p, "Length", 14), integer(p, "Smoothing", 0));
                requireEntryAdxBiasChange = flag(p, "RequireEntryAdxBiasChange", false);
                if (field(p, "EntryThreshold") || field(p, "ExitThreshold")) throw std::invalid_argument("ADXTrend requires signed EntryBiasThreshold and ExitBiasThreshold");
                dynamicAdxExit = flag(p, "UseDynamicExitBiasThreshold", false);
                adxBiasDelta.configure(p);
                adxEntry = dec(p, "EntryBiasThreshold", 25);
                adxExit = dec(p, "ExitBiasThreshold", adxEntry);
                effectiveAdxExit = dynamicAdxExit ? Opt{} : Opt(adxExit);
                if (cmp(adxExit, -100) < 0 || cmp(adxExit, 100) > 0 || cmp(adxEntry, -100) < 0 || cmp(adxEntry, 100) > 0)
                    throw std::invalid_argument("ADX bias thresholds require -100..100");
                adxConfirm = entryConfirmation(p, 1);
            }
        }
        if (grouped)
        {
            useBands = bandsGate.enabled();
            if (!nestedPrice) priceMA = 0;
            confirm = 1;
            if (useBands)
            {
                auto bands = field(o, "BBTrend").GetObject();
                length = positive(bands, "Length", 20);
                mult = dec(bands, "StdDevMultiplier", 2);
                if (length < 2 || cmp(mult, 0) <= 0) throw std::invalid_argument("Invalid group BB settings");
                high = low = dec(bands, "Threshold", D::parse("0.8"));
                bandEntryBars = entryConfirmation(bands, 1);
            }
        }
        if (type == "TSI" && kind(field(o, "ExitThreshold")) != JsonValueType::Null)
            exitThreshold = dec(o, "ExitThreshold", 0);
        if (!grouped && !dir.empty())
            high = low = dec(o, "Threshold", t == "BB" ? D::parse("0.8") : D{});
    }
    bool detailsEveryBar{};
    std::string transitionDetails, latestDetails;
    void completeBar(D close)
    {
        const bool exiting = trend && cmp(*trend, 0) != 0;
        advance(close);
        if (detailsEveryBar)
            latestDetails = transitionDetails.empty() ? describeTransition(exiting) : transitionDetails;
    }
    void advance(D close)
    {
        if (entryEma.length) entryEma.advance(close);
        if (earlyFailure) earlyFailure->atr.update(D::price(double(ohlcBar.high)), D::price(double(ohlcBar.low)), close);
        const int priorTrend = trend ? cmp(*trend, 0) : 0;
        const bool lossBrakeCondition=lossBrake && lossBrake->update(close,priorTrend!=0);
        const bool traversalCondition=traversal && traversal->update(close,priorTrend!=0);
        if (spike) spike->update(D::price(double(ohlcBar.high)), D::price(double(ohlcBar.low)), close);
        if (profitGiveback) profitGiveback->update(D::price(double(ohlcBar.high)), D::price(double(ohlcBar.low)),
                                                 close, priorTrend != 0, dir == "SHORT" ? -1 : 1);
        if (trailingAtr) trailingAtr->update(D::price(double(ohlcBar.high)), D::price(double(ohlcBar.low)),
                                           close, priorTrend != 0, dir == "SHORT" ? -1 : 1);
        if (groupTsi) groupTsi->update(close, dir == "SHORT" ? -1 : 1);
        if (refLines) refLines->update(ohlcBar);
        if (groupSlope)
        {
            const auto central = (D::price(double(ohlcBar.open)) + D::price(double(ohlcBar.high)) +
                                  D::price(double(ohlcBar.low)) + close) / 4;
            if (groupSlope->normalizeAtr)
                groupSlope->normalizationAtr.update(D::price(double(ohlcBar.high)), D::price(double(ohlcBar.low)), close);
            groupSlope->update(central.number(), nullptr);
        }
        if (bbRsiLength)
        {
            if (previousRsiClose) bbRsi = rsi.step(close - *previousRsiClose, bbRsiLength);
            previousRsiClose = close;
            const int side = dir == "SHORT" ? -1 : 1;
            const bool passes = bbRsi && side * cmp(*bbRsi, !groupMode && rsiSide ? rsiExitThreshold : rsiEntryThreshold) >= 0;
            rsiSide = rsiCount.update(passes ? side : 0, rsiConfirm);
        }
        std::optional<int> maEntryDirection, maExitDirection;
        if (priceMA > 0)
        {
            maEntryDirection = entryMA.update(close, priceMA, maEntryBars);
            priceAverage = entryMA.value;
            maSlope = entryMA.slope;
            if (maExit)
            {
                maExitDirection = exitMA.update(close, exitPeriod, maExitBars);
                exitSlope = exitMA.slope;
            }
        }
        if (nestedPrice)
        {
            const int side = dir == "SHORT" ? -1 : 1;
            if (!groupMode && priceSide && maExit && maExitDirection && side * *maExitDirection < 0)
                priceSide = priceCount.update(0, priceConfirm);
            else if (groupMode || !priceSide)
                priceSide = priceCount.update(!maEntry || (maEntryDirection && side * *maEntryDirection > 0)
                                              ? side : 0, priceConfirm);
        }
        if (bbAdx)
        {
            bbAdx->commit(ohlcBar);
            const auto& state = bbAdx->completed;
            previousAdxBias = adxBias;
            adxBias = state.pdi && state.ndi ? Opt(*state.pdi - *state.ndi) : Opt{};
            if (!priorTrend) { adxStartBias.reset(); adxExtremeBias.reset(); }
            else if (adxBias && (!adxExtremeBias || (dir == "SHORT" ? -1 : 1) * cmp(*adxBias, *adxExtremeBias) > 0))
                adxExtremeBias = adxBias;
            effectiveAdxExit = dynamicAdxExit ? (adxExtremeBias ? Opt(*adxExtremeBias + adxBiasDelta.evaluate(*adxExtremeBias)) : Opt{}) : Opt(adxExit);
            int candidate = 0;
            if (state.pdi && state.ndi)
            {
                const int side = dir == "SHORT" ? -1 : 1;
                const bool biasPasses = !requireEntryAdxBiasChange ||
                    (previousAdxBias && side * cmp(*adxBias, *previousAdxBias) > 0);
                if (biasPasses && side * cmp(*adxBias, adxEntry) >= 0)
                    candidate = side;
            }
            adxSide = adxCount.update(candidate, adxConfirm);
        }
        if (donchianEntryLength)
        {
            const bool isLong = dir == "LONG";
            if(dynamicDonchian)dynamicDonchian->update(D::price(double(ohlcBar.high)),D::price(double(ohlcBar.low)),close);
            const int exitLength=dynamicDonchian?dynamicDonchian->length:donchianExitLength;
            const int upperLength = isLong ? donchianEntryLength : exitLength;
            const int lowerLength = isLong ? exitLength : donchianEntryLength;
            if(dynamicDonchian) {
                channelUpper.reset();channelLower.reset();
                if(donchianRange.size()>=size_t(upperLength))channelUpper=std::max_element(donchianRange.end()-upperLength,donchianRange.end(),[](const auto&a,const auto&b){return a.first<b.first;})->first;
                if(donchianRange.size()>=size_t(lowerLength))channelLower=std::min_element(donchianRange.end()-lowerLength,donchianRange.end(),[](const auto&a,const auto&b){return a.second<b.second;})->second;
                priorUpper.reset();priorLower.reset();
            }
            if (channelUpper) priorUpper = D::price(double(*channelUpper));
            if (channelLower) priorLower = D::price(double(*channelLower));
            const bool brokeHigh = channelUpper && ohlcBar.high > *channelUpper;
            const bool brokeLow = channelLower && ohlcBar.low < *channelLower;
            channelExitBreak = isLong ? brokeLow : brokeHigh;
            const bool entryBreak = isLong ? brokeHigh : brokeLow;
            freshEntryBreak = channelCount.update(entryBreak && (groupMode || !channelExitBreak) ? 1 : 0, channelEntryBars) != 0;
            if (channelExitBreak) donchianActive = false;
            else if (freshEntryBreak) donchianActive = true;

            if (donchianRange.size() == size_t(std::max(donchianEntryLength, dynamicDonchian?dynamicDonchian->max:donchianExitLength)))
                donchianRange.pop_front();
            donchianRange.emplace_back(ohlcBar.high, ohlcBar.low);
            const auto end = donchianRange.end();
            if (donchianRange.size() >= size_t(upperLength))
                channelUpper = std::max_element(end - upperLength, end,
                    [](const auto& a, const auto& b) { return a.first < b.first; })->first;
            if (donchianRange.size() >= size_t(lowerLength))
                channelLower = std::min_element(end - lowerLength, end,
                    [](const auto& a, const auto& b) { return a.second < b.second; })->second;
        }
        auto previousValue = value;
        bool flat = false;
        if (type == "BB" && useBands)
        {
            if (window.empty())
                origin = close;
            if (window.size() == size_t(length))
            {
                auto old = window.front();
                window.pop_front();
                auto d = old - origin;
                sum = sum - old;
                offsets = offsets - d;
                squares = squares - d * d;
            }
            window.push_back(close);
            auto d = close - origin;
            sum = sum + close;
            offsets = offsets + d;
            squares = squares + d * d;
            if (window.size() < size_t(length) && (!groupMode || bandsGate.entry))
                return;
            if (window.size() == size_t(length))
            {
                middle = sum / length;
                auto m = *middle - origin;
                auto variance = (squares - D(2) * m * offsets) / length + m * m;
                if (cmp(absd(m), 1) > 0 && cmp(variance, m * m / D::parse("1000000000000")) < 0)
                {
                    origin = close;
                    offsets = squares = 0;
                    for (auto v : window)
                    {
                        d = v - origin;
                        offsets = offsets + d;
                        squares = squares + d * d;
                    }
                    m = *middle - origin;
                    variance = (squares - D(2) * m * offsets) / length + m * m;
                }
                auto width = mult * D::from(std::sqrt(std::max(0., variance.number())));
                upper = *middle + width;
                lower = *middle - width;
                flat = cmp(width, 0) == 0;
                value = flat ? D::parse("0.5") : (close - *lower) / (D(2) * width);
            }
        }
        else if (type != "BB")
        {
            if (!prev)
            {
                prev = close;
                return;
            }
            D d = close - *prev;
            prev = close;
            if (type == "TSI")
            {
                if (!slow.step(length, d, absd(d)) || !fast.step(shortLen, slow.x, slow.y))
                    return;
                value = cmp(fast.y, 0) == 0 ? D{} : D(100) * fast.x / fast.y;
            }
            else
            {
                value = rsi.step(d, length);
                if (!value) return;
            }
        }
        Opt entryReference = previousValue, exitReference = previousValue;
        if (type != "BB")
        {
            const auto capacity = size_t(std::max(entryLookback, exitLookback));
            if (capacity > 1)
            {
                auto reference = [&](size_t bars) -> Opt {
                    if (window.size() < bars) return {};
                    return window[window.size() - bars];
                };
                entryReference = reference(entryLookback);
                exitReference = reference(exitLookback);
                if (window.size() == capacity) window.pop_front();
                window.push_back(*value);
            }
            if (entryReference)
                oscillatorSlope = (*value - *entryReference) / entryLookback;
        }
        int r = !useBands ? (dir == "SHORT" ? -1 : 1) : flat || !value ? 0
                : dir != "SHORT" && cmp(*value, high) >= 0 ? 1
                : dir != "LONG" && cmp(*value, low) <= 0   ? -1
                                                           : 0;
        raw = r;
        if (requireEntrySlope && r != 0 && (!trend || cmp(*trend, r) != 0) &&
            (!entryReference || (r < 0 ? cmp(*value, *entryReference) >= 0 : cmp(*value, *entryReference) <= 0)))
            r = 0;
        if (exitOnSlopeReversal && exitReference && trend) {
            const int slope = cmp(*value, *exitReference);
            if ((cmp(*trend, 0) < 0 && slope > 0) || (cmp(*trend, 0) > 0 && slope < 0))
                r = 0;
        }
        if (!nestedPrice && maEntry && r != 0 && (!trend || cmp(*trend, r) != 0) &&
            (!maEntryDirection || r * *maEntryDirection <= 0))
            r = 0;
        if (!nestedPrice && maExitDirection && trend && cmp(*trend, 0) * *maExitDirection < 0)
            r = 0;
        if (groupMode)
        {
            const bool holding = trend && cmp(*trend, 0) != 0;
            const bool lossBrakeExit=lossBrakeGate.confirmedExit(lossBrakeCondition);
            const bool traversalExit=traversalGate.confirmedExit(traversalCondition);
            const bool reboundExit=extensionGate.confirmedExit(extension && extension->update(D::price(double(ohlcBar.high)),D::price(double(ohlcBar.low)),close,holding));
            if(extension) extensionCount=extension->entryPass()?std::min(extensionCount,extension->entryBars-1)+1:0;
            const bool earlyExit = earlyGate.confirmedExit(earlyFailure && earlyFailure->evaluate(D::price(double(dir=="LONG"?ohlcBar.high:ohlcBar.low)),close,adxBias,previousAdxBias,holding));
            const int side = dir == "SHORT" ? -1 : 1;
            const int bandSide = bandCount.update(r, bandEntryBars);
            const bool givebackExit = givebackGate.confirmedExit(holding && profitGiveback && profitGiveback->hit);
            const bool atrExit = atrGate.confirmedExit(holding && trailingAtr && trailingAtr->hit);
            const bool bandExit = bandsGate.confirmedExit(value && r != side);
            r = side;
            if (holding && (lossBrakeExit || (lossBrakeGate.exit && lossBrake && lossBrake->rapidReady())))r=0;
            if (holding && traversalExit)r=0;
            if (holding && extensionGate.exit && reboundExit) r=0;
            if (!holding && extensionGate.entry && extensionCount<extension->entryBars) r=0;
            if (holding && givebackExit) r = 0;
            if (!holding && spikeGate.entry && spike->entryCount < spike->entryBars) r = 0;
            if (holding && atrExit) r = 0;
            if (holding ? bandExit : bandsGate.entry && bandSide != side) r = 0;
            if (!holding && !(bandsGate.entry || priceGate.entry || adxGate.entry || rsiGate.entry || channelGate.entry || slopeGate.entry || tsiGate.entry || refGate.entry || spikeGate.entry || extensionGate.entry)) r = 0;
            const bool tsiExit = tsiGate.confirmedExit(groupTsi && groupTsi->exitCondition);
            if (holding ? tsiExit : tsiGate.entry && groupTsi->entrySide != side) r = 0;
            if (refGate.applies(holding) && (holding ? refLines->exitConfirmed : refLines->confirmedSide != side)) r = 0;
            const bool slopeExit = slopeGate.confirmedExit(groupSlope && groupSlope->rawTrend && cmp(*groupSlope->rawTrend, side) != 0);
            if (holding ? slopeExit : slopeGate.entry && (!groupSlope->confirmedTrend || cmp(*groupSlope->confirmedTrend, side) != 0)) r = 0;
            const bool channelExit = channelGate.confirmedExit(channelExitBreak);
            if (holding ? channelExit : channelGate.entry && !freshEntryBreak) r = 0;
            const bool priceExit = priceGate.confirmedExit(maExit && maExitDirection && side * *maExitDirection < 0);
            if (holding ? priceExit : priceGate.entry && priceSide != side) r = 0;
            const bool rsiExit = rsiGate.confirmedExit(bbRsi && side * cmp(*bbRsi, rsiExitThreshold) < 0);
            if (holding ? rsiExit : rsiGate.entry && rsiSide != side) r = 0;
            const auto adxFailsExit = [&] {
                const auto& state = bbAdx->completed;
                return adxBias && (side * cmp(*adxBias, adxExit) <= 0 ||
                    (effectiveAdxExit && side * cmp(*adxBias, *effectiveAdxExit) <= 0));
            };
            const bool adxExitReady = adxGate.confirmedExit(holding && adxGate.exit && bbAdx && adxFailsExit());
            if (holding && earlyExit) r = 0;
            if (holding ? adxExitReady : adxGate.entry && adxSide != side) r = 0;
            if (!holding && entryEma.length && !entryEma.passes) r = 0;
        }
        else if ((donchianEntryLength && !donchianActive) || (nestedPrice && r != priceSide) || (bbAdx && r != adxSide) || (bbRsiLength && r != rsiSide)) r = 0;
        if (exitThreshold) {
            const bool atExitLevel = dir == "SHORT" ? cmp(*value, *exitThreshold) <= 0 : cmp(*value, *exitThreshold) >= 0;
            if (exitArmed && !atExitLevel) r = 0;
            const int confirmed = c.update(r, confirm);
            trend = confirmed;
            exitArmed = confirmed != 0 && atExitLevel;
        } else {
            const int confirmed = c.update(r, confirm);
            const bool opening = confirmed != 0 && (!trend || confirmed * cmp(*trend, 0) <= 0);
            trend = needsFreshEntry() && opening && !freshEntryBreak ? 0 : confirmed;
        }
        if (lossBrake && priorTrend==0 && trend && cmp(*trend,0)!=0)lossBrake->open(close);
        if (traversal && priorTrend==0 && trend && cmp(*trend,0)!=0)traversal->open(close);
        if (extension && priorTrend == 0 && trend && cmp(*trend,0)!=0) extension->open(close);
        if (earlyFailure && priorTrend == 0 && trend && cmp(*trend, 0) != 0) earlyFailure->open(close, dir=="LONG"?priorUpper:priorLower);
        if (bbAdx && priorTrend == 0 && trend && cmp(*trend, 0) != 0) {
            adxStartBias = adxExtremeBias = adxBias;
            if (dynamicAdxExit) effectiveAdxExit = adxExtremeBias ? Opt(*adxExtremeBias + adxBiasDelta.evaluate(*adxExtremeBias)) : Opt{};
        }
        if (profitGiveback && priorTrend == 0 && trend && cmp(*trend, 0) != 0)
            profitGiveback->open(close);
        if (trailingAtr && priorTrend == 0 && trend && cmp(*trend, 0) != 0)
            trailingAtr->open(close, dir == "SHORT" ? -1 : 1);
        if (groupMode && priorTrend != cmp(*trend, 0)) transitionDetails = describeTransition(priorTrend != 0);
    }
    std::string describeTransition(bool exiting, bool completed = true) const
    {
        std::string details = "{\"Action\":\"" + std::string(exiting ? "Exit" : "Entry") + "\",\"Filters\":{";
        bool first = true;
        auto number = [](Opt v) { return v ? v->str() : std::string("null"); };
        auto add = [&](const char* name, const ComponentSwitch& gate, int entryCount, int entryBars,
                       std::initializer_list<std::pair<const char*, Opt>> readings) {
            if (!gate.applies(exiting)) return;
            const int count = exiting ? gate.exitCount : entryCount;
            const int required = exiting ? gate.exitBars : entryBars;
            if (!first) details += ",";
            first = false;
            details += "\"" + std::string(name) + "\":{\"Result\":\"" +
                (exiting ? (count >= required ? "Triggered exit" : "Did not trigger exit") : (count >= required ? "Qualified for entry" : count > 0 ? "Awaiting confirmation" : "Entry condition not met")) +
                "\",\"ConfirmationCount\":" + std::to_string(count) + ",\"RequiredBars\":" + std::to_string(required);
            for (const auto& [key,v] : readings) details += ",\"" + std::string(key) + "\":" + number(v);
            details += "}";
        };
        if (earlyFailure) add("EarlyBreakoutFailureTrend", earlyGate, 0, 1,
            {{"EntryATR",earlyFailure->entryAtr},{"Breakout",earlyFailure->breakout},{"Progress",earlyFailure->progress},{"Age",D(earlyFailure->age)}});
        if (spike) add("SpikeTrend", spikeGate, spike->entryCount, spike->entryBars,
            {{"TrueRange",completed ? Opt(spike->atr.trueRange) : Opt{}},{"PreviousATR",spike->atr.prior},
             {"SpikeMultiplier",spike->multiplier},{"Threshold",spike->threshold},{"RangeATRRatio",spike->ratio}});
        if (profitGiveback) add("ProfitGivebackTrend", givebackGate, 0, 1,
            {{"ATR",profitGiveback->atr.value},{"EntryPrice",profitGiveback->entry},{"EntryATR",profitGiveback->entryAtr},
             {"FavorableExtreme",profitGiveback->extreme},{"MaxProfit",profitGiveback->maximumProfit},
             {"CurrentProfit",profitGiveback->currentProfit},{"GivebackFraction",profitGiveback->giveback},
             {"Threshold",profitGiveback->fraction},{"ProfitActivationThreshold",profitGiveback->activation},
             {"Activated",D(profitGiveback->armed)},{"Stop",profitGiveback->stop},{"CompletedClose",profitGiveback->completedClose}});
        if (trailingAtr) add("ATRTrailingTrend", atrGate, 0, 1,
            {{"ATR",trailingAtr->atr},{"EntryPrice",trailingAtr->entry},{"EntryATR",trailingAtr->entryAtr},
             {"FavorableExtreme",trailingAtr->extreme},{"ProfitActivationThreshold",trailingAtr->activation},
             {"TrailingMultiplier",trailingAtr->multiplier},{"Activated",D(trailingAtr->armed)},
             {"TestedStop",trailingAtr->testedStop},{"Stop",trailingAtr->stop},
             {"CompletedHigh",D::price(double(ohlcBar.high))},{"CompletedLow",D::price(double(ohlcBar.low))}});
        add("BBTrend", bandsGate, bandCount.count, bandEntryBars, {{"PercentB",value},{"Threshold",low}});
        add("DonchianBreakout", channelGate, channelCount.count, channelEntryBars,
            {{"CompletedHigh",completed ? Opt(D::price(double(ohlcBar.high))) : Opt{}},{"PriorUpper",priorUpper},
             {"CompletedLow",completed ? Opt(D::price(double(ohlcBar.low))) : Opt{}},{"PriorLower",priorLower}});
        add("PriceTrend", priceGate, priceCount.count, priceConfirm,
            {{"PriceMA",exiting ? exitMA.value : priceAverage},{"Period",D(exiting ? exitPeriod : priceMA)},{"Slope",exiting ? exitSlope : maSlope},{"SlopeThreshold",D(0)}});
        add("RSITrend", rsiGate, rsiCount.count, rsiConfirm, {{"RSI",bbRsi},{"Threshold",exiting ? rsiExitThreshold : rsiEntryThreshold}});
        if (bbAdx) add("ADXTrend", adxGate, adxCount.count, adxConfirm,
            {{"ADXBias",adxBias},{"Threshold",exiting ? effectiveAdxExit : Opt(adxEntry)},{"ADX",bbAdx->completed.adx},{"PlusDI",bbAdx->completed.pdi},{"MinusDI",bbAdx->completed.ndi},
             {"PrevADXBias",previousAdxBias},{"CurADXBias",adxBias},{"RequireEntryAdxBiasChange",D(requireEntryAdxBiasChange)}});
        if (groupTsi) add("TSITrend", tsiGate, groupTsi->entryCount.count, groupTsi->entryBars,
            {{"TSI",groupTsi->value},{"Threshold",exiting ? groupTsi->exitThreshold : groupTsi->entryThreshold},
             {"Slope",exiting ? groupTsi->exitSlope : groupTsi->entrySlope},
             {"SlopeCheckEnabled",D(exiting ? groupTsi->exitOnReversal : groupTsi->requireSlope)}});
        if (groupSlope) add("SlopeTrend", slopeGate, groupSlope->c.count, groupSlope->confirm,
            {{"SlopeScore",groupSlope->score},{"ScoreThreshold",D(dir=="SHORT"?-1:1)*groupSlope->threshold},
             {"AlignmentScore",groupSlope->alignmentScore},{"AlignmentThreshold",D(dir=="SHORT"?-1:1)*groupSlope->align}});
        if (refLines && refGate.applies(exiting)) {
            auto gate = refGate;
            gate.exitCount = refLines->exitConfirmation.count;
            gate.exitBars = refLines->exitBars;
            add("RefLineTrend",gate,refLines->confirmation.count,refLines->entryBars,
                {{"PriceLine",refLines->priceValue},{"ReferenceLine",refLines->referenceValue}});
        }
        return details + "}}";
    }
    void process(StudyBar& b, D close)
    {
        transitionDetails.clear();
        if (detailsEveryBar && latestDetails.empty())
            latestDetails = describeTransition(false, false);
        channelExitBreak = freshEntryBreak = false;
        if (seconds)
        {
            auto time = b.price.raw_time / seconds;
            if (bucket && *bucket != time)
                completeBar(active);
            if (bbAdx || donchianEntryLength || groupSlope || refLines || trailingAtr || spike || profitGiveback || extension)
            {
                if (!bucket || *bucket != time) ohlcBar = b.price;
                else
                {
                    ohlcBar.high = std::max(ohlcBar.high, b.price.high);
                    ohlcBar.low = std::min(ohlcBar.low, b.price.low);
                    ohlcBar.close = b.price.close;
                }
            }
            bucket = time;
            active = close;
        }
        else
        {
            if (bbAdx || donchianEntryLength || groupSlope || refLines || trailingAtr || spike || profitGiveback || extension) ohlcBar = b.price;
            completeBar(close);
        }
        if (spike) {
            put(b, tag + "_SPIKEATR", spike->atr.value);
            put(b, tag + "_SPIKEPREVATR", spike->atr.prior);
            put(b, tag + "_SPIKETRUERANGE", spike->atr.previousClose ? Opt(spike->atr.trueRange) : Opt{});
            put(b, tag + "_SPIKERATIO", spike->ratio);
            put(b, tag + "_SPIKETHRESHOLD", spike->threshold);
            put(b, tag + "_SPIKECONFIRMATIONCOUNT_ENTRY", D(spike->entryCount));
        }
        if (profitGiveback) {
            put(b, tag + "_GIVEBACKATR", profitGiveback->atr.value);
            put(b, tag + "_GIVEBACKSTOP", profitGiveback->stop);
            put(b, tag + "_GIVEBACKACTIVE", D(profitGiveback->armed));
            put(b, tag + "_GIVEBACKMAXPROFIT", profitGiveback->maximumProfit);
            put(b, tag + "_GIVEBACKCURRENTPROFIT", profitGiveback->currentProfit);
            put(b, tag + "_GIVEBACKFRACTION", profitGiveback->giveback);
            put(b, tag + "_GIVEBACKCONFIRMATIONCOUNT_EXIT", D(givebackGate.exitCount));
        }
        if (trailingAtr) {
            put(b, tag + "_ATR", trailingAtr->atr);
            put(b, tag + "_ATRTRAILINGSTOP", trailingAtr->stop);
            put(b, tag + "_ATRTRAILINGACTIVE", D(trailingAtr->armed));
        }
        put(b, tag + "_TREND", trend);
        put(b, tag + "_RAWTREND", raw);
        if (groupTsi)
        {
            put(b, tag + "_TSI", groupTsi->value);
            put(b, tag + "_TSI_SLOPE", groupTsi->entrySlope);
            put(b, tag + "_TSI_SLOPE_EXIT", groupTsi->exitSlope);
            put(b, tag + "_TSI_ENTRYTREND", D(groupTsi->entrySide));
            put(b, tag + "_TSICONFIRMATIONCOUNT_ENTRY", D(groupTsi->entryCount.count));
            put(b, tag + "_TSICONFIRMATIONCOUNT_EXIT", D(tsiGate.exitCount));
        }
        if (refLines)
        {
            put(b, tag + "_PriceLine", refLines->priceValue);
            put(b, tag + "_ReferenceLine", refLines->referenceValue);
            put(b, tag + "_REFLINECONFIRMATIONCOUNT_EXIT", D(refLines->exitConfirmation.count));
            put(b, tag + "_REFLINECONFIRMATIONCOUNT_ENTRY", D(refLines->confirmation.count));
            put(b, tag + "_REFLINECONFIRMATIONCOUNT", D(refLines->confirmation.count));
            put(b, tag + "_REFLINETREND", D(refLines->side));
        }
        if (groupSlope)
        {
            put(b, tag + "_SLOPETREND", groupSlope->confirmedTrend);
            put(b, tag + "_SlopeScore", groupSlope->score);
            put(b, tag + "_AlignmentScore", groupSlope->alignmentScore);
            put(b, tag + "_SLOPECONFIRMATIONCOUNT", D(groupSlope->c.count));
        }
        if(donchianEntryLength)put(b,tag+"_DONCHIANEXITLENGTH",D(dynamicDonchian?dynamicDonchian->length:donchianExitLength));
        if(lossBrake) {
            put(b,tag+"_RAPIDMOVEPCT",lossBrake->move);put(b,tag+"_RAPIDLOSSBRAKESTOP",lossBrake->rapidStop);put(b,tag+"_RAPIDLOSSBRAKECONFIRMATIONCOUNT",D(lossBrake->rapidCount));
            put(b,tag+"_PRICELOSSBRAKEENTRY",lossBrake->entry);put(b,tag+"_PRICELOSSBRAKESTOP",lossBrake->stop);
            put(b,tag+"_PRICELOSSBRAKEPCT",lossBrake->lossPct);put(b,tag+"_PRICELOSSBRAKECONFIRMATIONCOUNT",D(lossBrakeGate.exitCount));
        }
        if(traversal) {
            put(b,tag+"_BBTRAVERSALARMED",D(traversal->armed?1:0));put(b,tag+"_BBTRAVERSALAGE",D(traversal->age));
            put(b,tag+"_BBTRAVERSALPERCENTB",traversal->percentB);put(b,tag+"_BBTRAVERSALCONFIRMATIONCOUNT",D(traversalGate.exitCount));
        }
        if(extension) {
            put(b,tag+"_EXTENSIONATR",extension->ratio);put(b,tag+"_REBOUNDENTRYEXTENSION",extension->entryExtension);
            put(b,tag+"_REBOUNDENTRYATR",extension->entryAtr);put(b,tag+"_REBOUNDATR",extension->reboundRatio);
            put(b,tag+"_REBOUNDAGE",D(extension->age));put(b,tag+"_REBOUNDCONFIRMATIONCOUNT",D(extensionGate.exitCount));
        }
        if (earlyFailure) {
            put(b, tag + "_EARLYFAILUREAGE", D(earlyFailure->age));
            put(b, tag + "_EARLYFAILUREBREAKOUT", earlyFailure->breakout);
            put(b, tag + "_EARLYFAILUREENTRYATR", earlyFailure->entryAtr);
            put(b, tag + "_EARLYFAILUREPROGRESS", earlyFailure->progress);
            put(b, tag + "_EARLYFAILURECONFIRMATIONCOUNT", D(earlyGate.exitCount));
        }
        if (bbRsiLength)
        {
            put(b, tag + "_RSI", bbRsi);
            put(b, tag + "_RSIENTRYTHRESHOLD", rsiEntryThreshold);
            put(b, tag + "_RSIEXITTHRESHOLD", rsiExitThreshold);
            put(b, tag + "_RSITREND", D(rsiSide));
            put(b, tag + "_RSICONFIRMATIONCOUNT", D(rsiCount.count));
        }
        if (groupMode && useBands) put(b, tag + "_BBCONFIRMATIONCOUNT_ENTRY", D(bandCount.count));
        if (groupMode && nestedPrice) put(b, tag + "_PRICECONFIRMATIONCOUNT_ENTRY", D(priceCount.count));
        if (groupMode && donchianEntryLength) put(b, tag + "_DONCHIANCONFIRMATIONCOUNT_ENTRY", D(channelCount.count));
        if (donchianEntryLength) put(b, tag + "_DONCHIANTREND", D(donchianActive ? (dir == "LONG" ? 1 : -1) : 0));
        if (donchianEntryLength)
        {
            put(b, tag + "_DONCHIANCHANNEL_UPPER", channelUpper ? Opt(D::price(double(*channelUpper))) : Opt{});
            put(b, tag + "_DONCHIANCHANNEL_LOWER", channelLower ? Opt(D::price(double(*channelLower))) : Opt{});
        }
        if (nestedPrice)
        {
            put(b, tag + "_PRICEMA", priceAverage);
            put(b, tag + "_PRICEMAENTRY", entryMA.value);
            put(b, tag + "_PRICEMAEXIT", exitMA.value);
            if (maExit) put(b, tag + "_MASLOPE_EXIT", exitSlope);
        }
        if (nestedPrice) put(b, tag + "_PRICETREND", D(priceSide));
        if (bbAdx)
        {
            put(b, tag + "_ADX", bbAdx->completed.adx);
            put(b, tag + "_ADXBIAS", adxBias);
            put(b, tag + "_PDI", bbAdx->completed.pdi);
            put(b, tag + "_NDI", bbAdx->completed.ndi);
            put(b, tag + "_ADXENTRYBIASTHRESHOLD", adxEntry);
            put(b, tag + "_ADXEXITBIASTHRESHOLD", effectiveAdxExit);
            put(b, tag + "_ADXSTARTBIAS", adxStartBias);
            put(b, tag + "_ADXEXTREMEBIAS", adxExtremeBias);
            put(b, tag + "_ADXLENGTH", D(bbAdx->length));
            put(b, tag + "_ADXSMOOTHING", D(bbAdx->smooth));
            put(b, tag + "_ADXCONFIRMATIONBARS", D(adxConfirm));
            put(b, tag + "_ADXCONFIRMATIONCOUNT", D(adxCount.count));
            put(b, tag + "_ADXTREND", D(adxSide));
        }
        if (priceMA > 0)
            put(b, tag + "_MASLOPE", maSlope);
        if (type != "BB")
            put(b, tag + "_" + type + "_SLOPE", oscillatorSlope);
        put(b, tag + "_CONFIRMATIONCOUNT", D(c.count));
        if (useBands) put(b, tag + "_" + (type == "BB" ? "PERCENTB" : type), value);
        if (type == "BB" && useBands)
        {
            put(b, tag + "_BB_UPPER", upper);
            put(b, tag + "_BB_LOWER", lower);
            put(b, tag + "_MIDDLE", middle);
        }
    }
};
} // namespace mt
