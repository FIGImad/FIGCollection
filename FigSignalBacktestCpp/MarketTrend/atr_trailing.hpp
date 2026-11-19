#pragma once
#include "options.hpp"

namespace mt
{
// The stop belongs to the Trend group and uses completed bars only.
struct ATRTrailingTrend
{
    int length, count{};
    D activation, multiplier, total;
    Opt previousClose, atr, entry, entryAtr, extreme, stop, testedStop;
    bool armed{}, hit{};

    explicit ATRTrailingTrend(Obj o)
        : length(positive(o, "Length", 14)),
          activation(dec(o, "ProfitActivationThreshold", D::parse("1.5"))),
          multiplier(dec(o, "TrailingMultiplier", 1))
    {
        if (flag(o, "EnableEntry", false))
            throw std::invalid_argument("ATRTrailingTrend supports EnableExit only");
        if (cmp(activation, 0) < 0 || cmp(multiplier, 0) <= 0)
            throw std::invalid_argument("ATRTrailingTrend requires nonnegative activation and positive multiplier");
    }

    void update(D high, D low, D close, bool holding, int side)
    {
        D range = high - low;
        if (previousClose) {
            if (cmp(absd(high - *previousClose), range) > 0) range = absd(high - *previousClose);
            if (cmp(absd(low - *previousClose), range) > 0) range = absd(low - *previousClose);
        }
        previousClose = close;
        if (count < length) {
            total = total + range;
            if (++count == length) atr = total / length;
        } else atr = (*atr * (length - 1) + range) / length;

        hit = false;
        testedStop = holding ? stop : Opt{};
        if (!holding) {
            entry = entryAtr = extreme = stop = {};
            armed = false;
            return;
        }
        if (!entryAtr && atr) entryAtr = atr;
        if (!entry || !entryAtr || !atr) return;
        // Test only a stop that existed before this completed bar.
        hit = testedStop && (side > 0 ? cmp(low, *testedStop) <= 0 : cmp(high, *testedStop) >= 0);
        D favorable = side > 0 ? high : low;
        if (cmp(D(side) * (favorable - *extreme), 0) > 0) extreme = favorable;
        if (cmp(D(side) * (*extreme - *entry), activation * *entryAtr) >= 0) armed = true;
        if (armed) {
            D candidate = *extreme - D(side) * multiplier * *atr;
            if (!stop || cmp(D(side) * (candidate - *stop), 0) > 0) stop = candidate;
        }
    }
    void open(D close, int side)
    {
        entry = extreme = close;
        entryAtr = atr;
        stop = testedStop = {};
        armed = hit = false;
        if (atr && cmp(activation, 0) == 0) {
            armed = true;
            stop = close - D(side) * multiplier * *atr;
        }
    }
};
}
