#include "adx.hpp"
#include "validation.hpp"
#include <array>
#include <set>
namespace mt
{
int read(const StudyBar& b, const std::string& tag)
{
    auto it = b.studies.find(tag + "_TREND");
    return it == b.studies.end() ? 0 : int(it->second.value_or(0));
}
class Engine
{
    std::vector<Oscillator> oscillators;
    int lookback = 1001, lastSide{}, signal{};
    std::string single;
    bool detailsEveryBar{};

  public:
    Engine(const std::string& parameters, int seconds)
    {
        auto o = parse(parameters);
        validate(o);
        detailsEveryBar = flag(o, "StudyDetailsEveryBar", false);
        auto group = trendObject(o);
        auto& study = oscillators.emplace_back("BB", group, seconds, true);
        study.detailsEveryBar = detailsEveryBar;
        single = study.tag;
    }

    size_t maximum_lookback() const noexcept
    {
        return lookback;
    }
    void process(const PriceBar& price, StudyBar& b)
    {
        b.price = price;
        D c = D::price(double(price.close));
        for (auto& t : oscillators)
            t.process(b, c);
        int side = read(b, single), trigger = side;
        if (signal)
        {
            if (side * signal <= 0 || std::abs(side) < std::abs(lastSide))
                signal = 0;
        }
        else if (side && (side * lastSide <= 0 || std::abs(side) > std::abs(lastSide)))
            signal = side;
        const int before = (lastSide > 0) - (lastSide < 0);
        const int after = (side > 0) - (side < 0);
        auto& details = b.text_studies["MT_StudyDetails"];
        if (before == after && !detailsEveryBar) {
            details = R"({"Type":"MarketTrendDecision","SchemaVersion":2,"Event":"No transition"})";
        } else {
            const char* event = before == after ? "No transition" : !before ? "Entry" : !after ? "Exit" : "Reversal";
            details = "{\"Type\":\"MarketTrendDecision\",\"SchemaVersion\":2,\"Event\":\"" + std::string(event) +
                "\",\"PreviousMT_SIDE\":" + std::to_string(lastSide) + ",\"MT_SIDE\":" + std::to_string(side);
            details += ",\"GroupTransitions\":{";
            bool first = true;
            for (const auto& study : oscillators) {
                const auto& snapshot = detailsEveryBar ? study.latestDetails : study.transitionDetails;
                if (snapshot.empty()) continue;
                if (!first) details += ",";
                first = false;
                details += "\"" + study.tag + "\":" + snapshot;
            }
            details += "}";
            if (oscillators.front().entryEma.length)
                details += std::string(",\"EntryEMAPassed\":") + (oscillators.front().entryEma.passes ? "true" : "false");
            details += "}";
        }
        lastSide = side;
        b.studies["MT_SIDE"] = side;
        b.studies["MT_Trigger"] = trigger;
        b.studies["MT_SIGNAL"] = signal;
    }
};
class Collection final : public fig::StudyCollection, public fig::StreamingStudyCollection
{
    // Periodic snapshots bound both rollback memory and the cost of correcting a recent bar.
    struct Block
    {
        Engine before;
        std::vector<PriceBar> prices;
    };
    Engine engine;
    StudyBar output;
    std::deque<Block> blocks;
    static constexpr size_t blockSize = 32;

  public:
    Collection(const std::string& parameters, int seconds) : engine(parameters, seconds)
    {
    }
    std::string_view type() const noexcept override
    {
        return "MT";
    }
    size_t maximum_lookback() const noexcept override
    {
        return engine.maximum_lookback();
    }
    StudyBar process(const PriceBar& price) override
    {
        return process_view(price);
    }
    const StudyBar& process_view(const PriceBar& price) override
    {
        if (!blocks.empty() && price.raw_time <= blocks.back().prices.back().raw_time)
        {
            if (price.raw_time < blocks.front().prices.front().raw_time)
                throw std::out_of_range("MarketTrend revision predates retained history");
            while (blocks.size() > 1 && price.raw_time < blocks.back().prices.front().raw_time)
                blocks.pop_back();
            auto& block = blocks.back();
            while (!block.prices.empty() && block.prices.back().raw_time >= price.raw_time)
                block.prices.pop_back();
            engine = block.before;
            for (auto& bar : block.prices)
                engine.process(bar, output);
        }
        if (blocks.empty() || blocks.back().prices.size() == blockSize)
        {
            blocks.push_back({engine, {}});
            if (blocks.size() > 2)
                blocks.pop_front();
        }
        engine.process(price, output);
        blocks.back().prices.push_back(price);
        return output;
    }
};
} // namespace mt
extern "C" __declspec(dllexport) const fig::CollectionPluginApi* __cdecl FIGGetCollectionPlugin() noexcept
{
    static const fig::CollectionPluginApi api{
        .name = "MarketTrend",
        .register_collections =
            [](fig::StudyRegistry& r)
        {
            r.add("MT",
                  [](const auto& cfg, const auto&, const auto& interval)
                  { return std::make_unique<mt::Collection>(cfg.parameters, interval.length_seconds); });
        },
        .self_test =
            []()
        {
            {
                const std::string json = R"({"Tag":"Norm","Direction":"LONG","Interval":null,"SlopeTrend":{"EnableEntry":true,"EnableExit":true,"SlopeNormalization":"ATR","SlopeATRLength":3,"SlopeTrendMALabels":[{"N":2,"Label":"A"},{"N":4,"Label":"B"}],"SlopeLookback":1,"FlatThreshold":0.1,"ScoreThreshold":0.1,"SlopeSmoothing":1,"AlignementSmoothing":1,"ConfirmationBars_Entry":1,"ConfirmationBars_Exit":1}})";
                mt::Collection original(json,300), scaled(json,300), flat(json,300);
                bool entered=false;
                for(int i=0;i<100;++i){
                    double c=100+(i%20<10?i%10:20-i%20);
                    fig::PriceBar b{.raw_time=1800000000LL+i*300,.open=c,.high=c+1,.low=c-1,.close=c};
                    auto expected=original.process(b);
                    auto scaledBar=b;scaledBar.open*=10;scaledBar.high*=10;scaledBar.low*=10;scaledBar.close*=10;
                    if(expected.studies.at("MT_SIDE")!=scaled.process(scaledBar).studies.at("MT_SIDE"))throw std::runtime_error("ATR scale invariance");
                    entered=entered || expected.studies.at("MT_SIDE").value_or(0)!=0;
                    b.high+=20;original.process(b);b.high-=20;
                    if(original.process(b).studies!=expected.studies)throw std::runtime_error("ATR correction");
                    b.open=b.high=b.low=b.close=100;
                    if(flat.process(b).studies.at("MT_SIDE").value_or(0)!=0)throw std::runtime_error("Zero ATR entry");
                }
                if(!entered)throw std::runtime_error("ATR test never entered");
            }
            for (int sign : {1, -1}) {
                std::string json = R"({"Tag":"Test","Direction":")" + std::string(sign > 0 ? "LONG" : "SHORT") +
                    R"(","Interval":null,"UseEntryEMA":true,"EntryEMALength":3,"EntryEMASlopeLookback":2,"PriceTrend":{"EnableEntry":true,"EnableExit":true,"PriceMAEntry":2,"PriceMAExit":2,"SlopeLookbackBars_Entry":1,"SlopeLookbackBars_Exit":1}})";
                mt::Collection single(json, 300);
                const double prices[] = {100,101,102,103,104,105,106,100,99,98,97,98,100,102,104};
                const int expected[] = {0,0,0,0,1,1,1,0,0,0,0,0,1,1,1};
                for (int i=0; i<15; ++i) {
                    double close = sign > 0 ? prices[i] : 200-prices[i];
                    fig::PriceBar bar{.raw_time=1800000000LL+i*300, .open=close, .high=close+1, .low=close-1, .close=close};
                    auto row = single.process(bar);
                    if (row.studies.at("MT_SIDE") != sign*expected[i] || row.studies.at("Test_TREND") != sign*expected[i])
                        throw std::runtime_error("Single Trend EMA timing at " + std::to_string(i));
                    bar.close = close+20; single.process(bar); bar.close = close;
                    if (single.process(bar).studies != row.studies) throw std::runtime_error("Single Trend EMA correction");
                }
            }
            for (int sign : {1, -1}) {
                std::string config = R"({"Tag":"Bias","Direction":")" + std::string(sign > 0 ? "LONG" : "SHORT") +
                    R"(","Interval":null,"ADXTrend":{"EnableEntry":true,"EnableExit":true,"Length":2,"Smoothing":1,"UseDynamicExitBiasThreshold":true,"EntryBiasThreshold":)" + std::to_string(sign*8) +
                    ",\"ExitBiasThreshold\":" + std::to_string(sign*10) + ",\"BiasDelta\":" + std::to_string(-sign*4) + "}}";
                mt::Collection bias(config, 300);
                int previous = 0, entries = 0, exits = 0;
                double start = 0, extreme = 0;
                for (int i=0; i<70; ++i) {
                    double close = 100 + sign * (i%16 < 8 ? i%16 : 16-i%16);
                    fig::PriceBar bar{.raw_time=1800000000LL+i*300,.open=close,.high=close+1,.low=close-1,.close=close};
                    auto row = bias.process(bar);
                    int side = int(row.studies.at("MT_SIDE").value());
                    if (!previous && side) { start = double(row.studies.at("Bias_ADXBIAS").value()); extreme = start; ++entries; }
                    if (previous) {
                        double current = double(row.studies.at("Bias_ADXBIAS").value());
                        if (sign * (current - extreme) > 0) extreme = current;
                    }
                    if (previous || side) {
                        if (std::abs(row.studies.at("Bias_ADXSTARTBIAS").value()-start)>1e-9 ||
                            std::abs(row.studies.at("Bias_ADXEXITBIASTHRESHOLD").value()-(extreme-sign*4))>1e-9)
                            throw std::runtime_error("Dynamic ADX target drift");
                    }
                    if (previous && !side) ++exits;
                    bar.high += 10; bias.process(bar); bar.high -= 10;
                    if (bias.process(bar).studies != row.studies) throw std::runtime_error("Dynamic ADX correction");
                    previous = side;
                }
                if (entries<2 || exits<2) throw std::runtime_error("Dynamic ADX re-entry coverage");
            }
            {
                mt::Collection er(R"({"Tag":"ER","Direction":"SHORT","Interval":null,"DonchianBreakout":{"EnableEntry":true,"EnableExit":false,"Length_Entry":2,"ConfirmationBars_Entry":2},"ExtensionReboundTrend":{"EnableEntry":true,"EnableExit":true,"ATRLength":1,"LookbackBars":3,"EntryMaxExtensionATR":4,"ExitMinEntryExtensionATR":2,"ReboundATR":1,"MaxBarsAfterEntry":2}})",300);
                std::array<int,6> closes{100,100,100,98,96,99};
                for(int i=0;i<6;++i){double c=closes[i];fig::PriceBar bar{.raw_time=1800000000LL+i*300,.open=c,.high=c+1,.low=c-1,.close=c};auto row=er.process(bar);
                    if(row.studies.at("MT_SIDE")!=(i==4?-1:0))throw std::runtime_error("Extension/rebound timing");
                    if(i==4 && row.studies.at("ER_REBOUNDENTRYEXTENSION")!=2)throw std::runtime_error("Extension capture");
                    bar.close=c+2;er.process(bar);bar.close=c;if(er.process(bar).studies!=row.studies)throw std::runtime_error("Rebound correction");
                }
                mt::DynamicDonchian dc(mt::parse(R"({"Length_Exit":6,"ExitATRLength":1,"ExitATRReferenceLength":2,"MinExitLength":2,"MaxExitLength":8})"));
                std::array<int,5> ranges{2,2,10,2,2},expected{6,6,6,4,8};
                for(int i=0;i<5;++i){dc.update(mt::D(100+ranges[i]/2),mt::D(100-ranges[i]/2),mt::D(100));if(dc.length!=expected[i])throw std::runtime_error("Dynamic Donchian prior ATR");}
            }
            {
                mt::Collection er(R"({"Tag":"Long","Direction":"LONG","Interval":null,"DonchianBreakout":{"EnableEntry":true,"EnableExit":false,"Length_Entry":2,"ConfirmationBars_Entry":2},"ExtensionReboundTrend":{"EnableEntry":true,"EnableExit":true,"ATRLength":1,"LookbackBars":3,"EntryMaxExtensionATR":4,"ExitMinEntryExtensionATR":2,"ReboundATR":1,"MaxBarsAfterEntry":2}})",300);
                std::array<int,6> closes{100,100,100,102,104,101};
                for(int i=0;i<6;++i){double c=closes[i];fig::PriceBar bar{.raw_time=1800000000LL+i*300,.open=c,.high=c+1,.low=c-1,.close=c};auto row=er.process(bar);
                    if(row.studies.at("MT_SIDE")!=(i==4?1:0))throw std::runtime_error("LONG rebound timing");
                    bar.close=c-2;er.process(bar);bar.close=c;if(er.process(bar).studies!=row.studies)throw std::runtime_error("LONG rebound correction");
                }
                mt::Collection early(R"({"Tag":"Long","Direction":"LONG","Interval":null,"DonchianBreakout":{"EnableEntry":true,"EnableExit":false,"Length_Entry":2},"ADXTrend":{"EnableEntry":true,"EnableExit":false,"Length":2,"Smoothing":1,"EntryBiasThreshold":-100},"EarlyBreakoutFailureTrend":{"EnableExit":true}})",300);
                for(int i=0;i<20;++i)early.process({.raw_time=1800000000LL+i*300,.open=100,.high=101,.low=99,.close=100});
                auto entry=early.process({.raw_time=1800006000,.open=100,.high=101.2,.low=100,.close=101.1});
                auto first=early.process({.raw_time=1800006300,.open=101.1,.high=101.1,.low=100,.close=100.4});
                fig::PriceBar last{.raw_time=1800006600,.open=100.4,.high=101,.low=100,.close=100.3};auto exit=early.process(last);
                if(entry.studies.at("MT_SIDE")!=1 || first.studies.at("MT_SIDE")!=1 || exit.studies.at("MT_SIDE")!=0 || entry.studies.at("Long_EARLYFAILUREBREAKOUT")!=101)throw std::runtime_error("LONG early failure timing/boundary");
                last.close=105;early.process(last);last.close=100.3;if(early.process(last).studies!=exit.studies)throw std::runtime_error("LONG early failure correction");
            }
            for(int side : {-1,1})for(bool freeze : {false,true}) {
                std::string json=std::string(R"({"Tag":"BT","Direction":")")+(side>0?"LONG":"SHORT")+R"(","Interval":null,"DonchianBreakout":{"EnableEntry":true,"EnableExit":false,"Length_Entry":2},"BBTraversalExitTrend":{"EnableExit":true,"Length":2,"StdDevMultiplier":1,"FreezeBandsOnArm":)"+(freeze?"true":"false")+"}}";
                mt::Collection bt(json,300);std::array<double,5> values{100,100,102,101.5,101};
                for(int i=0;i<5;++i){double c=side>0?values[i]:200-values[i];fig::PriceBar bar{.raw_time=1800000000LL+i*300,.open=c,.high=c+.25,.low=c-.25,.close=c};auto row=bt.process(bar);
                    if(row.studies.at("MT_SIDE")!=((i==2||(freeze&&i==3))?side:0))throw std::runtime_error("BB traversal direction/frozen timing");
                    bar.close=c+side*2;bt.process(bar);bar.close=c;if(bt.process(bar).studies!=row.studies)throw std::runtime_error("BB traversal correction");
                }
            }
            {
                mt::BBTraversal bt(mt::parse(R"({"Length":2,"StdDevMultiplier":1,"MaxTraversalBars":2})"),1);
                bt.update(mt::D(100),false);bt.update(mt::D(102),false);bt.open(mt::D(102));
                if(!bt.armed)throw std::runtime_error("Traversal arming");
                bt.update(mt::D(103),true);bt.update(mt::D(104),true);
                if(bt.update(mt::D(100),true)||bt.armed)throw std::runtime_error("Traversal expiry");
            }
            for(int side : {-1,1}) {
                std::string json=std::string(R"({"Tag":"Brake","Direction":")")+(side>0?"LONG":"SHORT")+R"(","Interval":null,"DonchianBreakout":{"EnableEntry":true,"EnableExit":false,"Length_Entry":2},"PriceLossBrakeTrend":{"EnableExit":true,"MaxLossPct":0.5,"ConfirmationBars_Exit":2}})";
                mt::Collection brake(json,300);std::array<double,7> values{98,99,100,99.5,99.75,99.5,99.4};
                for(int i=0;i<7;++i){double c=side>0?values[i]:200-values[i];fig::PriceBar bar{.raw_time=1800000000LL+i*300,.open=c,.high=c+.1,.low=c-.1,.close=c};auto row=brake.process(bar);
                    if(row.studies.at("MT_SIDE")!=((i>=2&&i<6)?side:0))throw std::runtime_error("Price brake confirmation timing");
                    if(i>=2 && row.studies.at("Brake_PRICELOSSBRAKESTOP")!=100-side*.5)throw std::runtime_error("Price brake stop drift");
                    bar.close=c+side;brake.process(bar);bar.close=c;if(brake.process(bar).studies!=row.studies)throw std::runtime_error("Price brake correction");
                }
                mt::PriceLossBrake f(mt::parse(R"({"MaxLossPct":0.5})"),side);f.open(mt::D(100));
                if(!f.update(mt::D(100-side*2),true))throw std::runtime_error("Price brake gap");
                f.update(mt::D(100),false);if(f.stop)throw std::runtime_error("Price brake reset");
                f.open(mt::D(200));if(cmp(*f.stop,200-side))throw std::runtime_error("Price brake reentry");
            }
            for(int side : {-1,1}) {
                std::string json=std::string(R"({"Tag":"Rapid","Direction":")")+(side>0?"LONG":"SHORT")+R"(","Interval":null,"DonchianBreakout":{"EnableEntry":true,"EnableExit":false,"Length_Entry":2},"PriceLossBrakeTrend":{"EnableExit":true,"MaxLossPct":2,"ConfirmationBars_Exit":3,"UseRapidMoveBrake":true,"RapidMoveLookbackBars":2,"RapidMovePct":0.4,"RapidMoveMaxLossPct":0.5,"RapidMoveConfirmationBars":2}})";
                mt::Collection brake(json,300);std::array<double,6> values{98,99,100,100,99.5,99.4};
                for(int i=0;i<6;++i){double c=side>0?values[i]:200-values[i];fig::PriceBar bar{.raw_time=1800000000LL+i*300,.open=c,.high=c+.1,.low=c-.1,.close=c};auto row=brake.process(bar);
                    if(row.studies.at("MT_SIDE")!=((i>=2&&i<5)?side:0) || row.studies.at("Rapid_PRICELOSSBRAKECONFIRMATIONCOUNT")!=0)throw std::runtime_error("Rapid independent confirmation");
                    bar.close=100;brake.process(bar);bar.close=c;if(brake.process(bar).studies!=row.studies)throw std::runtime_error("Rapid correction");
                }
                mt::PriceLossBrake f(mt::parse(R"({"MaxLossPct":0.5,"UseRapidMoveBrake":true,"RapidMovePct":10})"),side);f.open(mt::D(100));
                if(!f.update(mt::D(100-side),true) || f.rapidReady())throw std::runtime_error("Regular brake independence");
            }
            mt::BiasDelta linear;
            linear.configure(mt::parse(R"({"BiasDeltaMode":"Linear","BiasDeltaReference":"ExtremeBias","BiasDeltaPoints":[{"Bias":-30,"Delta":8},{"Bias":-14,"Delta":2}],"ClampBiasDelta":true})"));
            for (auto [bias, delta] : std::array<std::pair<int,int>,5>{{{-40,8},{-30,8},{-22,5},{-14,2},{-5,2}}})
                if (cmp(linear.evaluate(mt::D(bias)), mt::D(delta))) throw std::runtime_error("Linear bias delta mapping");
            {
                mt::Collection early(R"({"Tag":"Early","Direction":"SHORT","Interval":null,"DonchianBreakout":{"EnableEntry":true,"EnableExit":false,"Length_Entry":2},"ADXTrend":{"EnableEntry":true,"EnableExit":false,"Length":2,"Smoothing":1,"EntryBiasThreshold":100},"EarlyBreakoutFailureTrend":{"EnableExit":true}})",300);
                for(int i=0;i<20;++i) early.process({.raw_time=1800000000LL+i*300,.open=100,.high=101,.low=99,.close=100});
                auto entry=early.process({.raw_time=1800006000,.open=100,.high=100,.low=98.8,.close=98.9});
                auto first=early.process({.raw_time=1800006300,.open=98.9,.high=100,.low=98.9,.close=99.6});
                fig::PriceBar last{.raw_time=1800006600,.open=99.6,.high=100,.low=99,.close=99.7};
                auto exit=early.process(last);
                if(entry.studies.at("MT_SIDE")!=-1 || first.studies.at("MT_SIDE")!=-1 || exit.studies.at("MT_SIDE")!=0 || exit.studies.at("Early_EARLYFAILURECONFIRMATIONCOUNT")!=2)
                    throw std::runtime_error("Early failure two-close timing");
                last.close=99;early.process(last);last.close=99.7;
                if(early.process(last).studies!=exit.studies) throw std::runtime_error("Early failure correction");
            }
            mt::Collection c(R"({"Trend":{"Tag":"Test","Direction":"SHORT","BBTrend":{"EnableEntry":true,"EnableExit":true}}})", 300);
            if (c.process({.raw_time = 300, .close = 10}).studies.at("MT_SIDE") != 0)
                throw std::runtime_error("MarketTrend warmup");
            mt::Collection fresh(R"({"Trend":{"Tag":"Test","Direction":"SHORT","BBTrend":{"EnableEntry":true,"EnableExit":true}}})", 300);
            for (int i = 1; i <= 80; ++i)
            {
                fig::PriceBar bar{.raw_time = i * 300,
                                  .open = double(i),
                                  .high = double(i + 1),
                                  .low = double(i - 1),
                                  .close = double(i)};
                c.process(bar);
                if (i < 58)
                    fresh.process(bar);
            }
            for (int i = 58; i <= 80; ++i)
            {
                fig::PriceBar revised{.raw_time = i * 300,
                                      .open = double(i + 2),
                                      .high = double(i + 3),
                                      .low = double(i),
                                      .close = double(i + 1)};
                if (c.process(revised).studies != fresh.process(revised).studies)
                    throw std::runtime_error("MarketTrend rollback");
            }
        }};
    return &api;
}
extern "C" __declspec(dllexport) bool __cdecl FIGIsJsonColumn(const char*, const char* key) noexcept
{
    return !strcmp(key, "MT_StudyDetails");
}
