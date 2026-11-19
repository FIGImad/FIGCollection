#pragma once
#include "fig/studies/collection_plugin.hpp"
#include "options.hpp"
#include <deque>
namespace mt
{
using fig::PriceBar;
struct AdxState
{
    double tr{}, p{}, n{}, dx{};
    int count{};
    Opt adx, pdi, ndi;
};
struct WilderAdx
{
    int length, smooth;
    std::deque<PriceBar> history;
    AdxState completed;
    WilderAdx(int period, int smoothing) : length(period), smooth(smoothing ? smoothing : period)
    {
        if (length < 1 || smooth < 1) throw std::invalid_argument("ADX length or smoothing");
    }
    static std::array<double, 3> movement(const PriceBar& b, const PriceBar& p)
    {
        double up = double(b.high - p.high), down = double(p.low - b.low);
        return {double(std::max({b.high - b.low, std::abs(b.high - p.close), std::abs(b.low - p.close)})),
                up > down && up > 0 ? up : 0,
                down > up && down > 0 ? down : 0};
    }
    AdxState evaluate(const PriceBar& b)
    {
        AdxState s = completed;
        if (history.size() < size_t(length))
            return s;
        if (history.size() == size_t(length))
        {
            auto cur = &b;
            for (auto it = history.rbegin(); it != history.rend(); ++it)
            {
                auto m = movement(*cur, *it);
                s.tr += m[0];
                s.p += m[1];
                s.n += m[2];
                cur = &*it;
            }
        }
        else
        {
            auto m = movement(b, history.back());
            s.tr = s.tr - s.tr / length + m[0];
            s.p = s.p - s.p / length + m[1];
            s.n = s.n - s.n / length + m[2];
        }
        if (s.tr <= 0)
        {
            s.adx = s.pdi = s.ndi = {};
            return s;
        }
        double p = 100 * (s.p / s.tr), n = 100 * (s.n / s.tr), dx = p + n > 0 ? 100 * std::abs(p - n) / (p + n) : 0;
        s.pdi = D::from(p);
        s.ndi = D::from(n);
        if (s.adx)
            s.adx = D::from((s.adx->number() * (smooth - 1) + dx) / smooth);
        else
        {
            s.dx += dx;
            if (++s.count >= smooth)
                s.adx = D::from(s.dx / smooth);
        }
        return s;
    }
    void commit(const PriceBar& bar)
    {
        completed = evaluate(bar);
        history.push_back(bar);
        if (history.size() > size_t(length) + 1) history.pop_front();
    }
};
}
