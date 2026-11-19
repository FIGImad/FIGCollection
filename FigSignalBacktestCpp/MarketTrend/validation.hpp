#pragma once
#include "options.hpp"
#include <set>
namespace mt {
inline void require(bool ok, const std::string& why) { if (!ok) throw std::invalid_argument("MarketTrend: " + why); }
inline std::string lowercase(std::string s) { for (auto& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return s; }
inline Obj trendObject(Obj options) {
    auto nested = field(options, "Trend");
    if (!nested) return options;
    require(kind(nested) == JsonValueType::Object, "Expected exactly one Trend object");
    return nested.GetObject();
}
inline void validate(Obj options) {
    if (field(options, "Trend")) for (auto pair : options) {
        auto k = lowercase(winrt::to_string(pair.Key()));
        require(k == "trend" || k == "studydetailseverybar", "Unknown option " + k);
    }
    auto g = trendObject(options);
    const std::set<std::string> allowed{"tag", "direction", "interval", "useentryema", "entryemalength", "entryemaslopelookback", "studydetailseverybar", "bbtrend", "donchianbreakout", "pricetrend", "slopetrend", "adxtrend", "tsitrend", "rsitrend", "reflinetrend", "atrtrailingtrend", "spiketrend", "profitgivebacktrend", "earlybreakoutfailuretrend", "extensionreboundtrend", "bbtraversalexittrend", "pricelossbraketrend"};
    for (auto pair : g) require(allowed.contains(lowercase(winrt::to_string(pair.Key()))), "Unknown Trend option " + winrt::to_string(pair.Key()));
    require(std::regex_match(str(g, "Tag", ""), std::regex("[A-Za-z][A-Za-z0-9_]*")), "Invalid trend tag");
    auto dir = str(g, "Direction", "");
    require(dir == "LONG" || dir == "SHORT", "Invalid trend direction");
    positive(g, "EntryEMALength", 5);
    require(integer(g, "EntryEMASlopeLookback", 2) >= 0, "Invalid EMA slope lookback");
}
}
