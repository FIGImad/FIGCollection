#pragma once
#include "indicators.hpp"
namespace mt
{
struct Adx : WilderAdx
{
    std::string tag, dir;
    int seconds;
    D threshold;
    std::optional<PriceBar> active;
    Adx(Obj o, int src)
        : WilderAdx(positive(o, "ADXTrendLength", 50), integer(o, "ADXTrendSmoothing", 150)),
          tag(str(o, "Tag", "TADX")), dir(str(o, "Direction", "")), seconds(interval(o, "ADXTrendInterval", 0, src)),
          threshold(dec(o, "ADXTrendThreshold", 25))
    {
    }
    void process(StudyBar& b)
    {
        PriceBar a = b.price;
        if (seconds)
            a.raw_time = a.raw_time / seconds * seconds;
        if (active && active->raw_time != a.raw_time)
        {
            commit(*active);
            active.reset();
        }
        if (active)
        {
            active->high = std::max(active->high, a.high);
            active->low = std::min(active->low, a.low);
            active->close = a.close;
        }
        else
            active = a;
        auto s = evaluate(*active);
        Opt bias, t;
        if (s.pdi && s.ndi)
            bias = *s.pdi - *s.ndi;
        if (s.adx && bias)
            t = filter(cmp(*s.adx, threshold) >= 0 ? cmp(*bias, 0) : 0, dir);
        put(b, tag + "_ADX", s.adx);
        put(b, tag + "_PDI", s.pdi);
        put(b, tag + "_NDI", s.ndi);
        put(b, tag + "_BIAS", bias);
        put(b, tag + "_TREND", t);
    }
};
} // namespace mt
