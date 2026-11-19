#pragma once
#include "options.hpp"

namespace mt
{
struct ProtectionAtr
{
    int length, count{};
    D total, trueRange;
    Opt previousClose, value, prior;
    explicit ProtectionAtr(int period) : length(period) {}
    void update(D high, D low, D close)
    {
        prior = value;
        trueRange = high - low;
        if (previousClose) {
            const D highGap = absd(high - *previousClose), lowGap = absd(low - *previousClose);
            if (cmp(highGap, trueRange) > 0) trueRange = highGap;
            if (cmp(lowGap, trueRange) > 0) trueRange = lowGap;
        }
        previousClose = close;
        if (count < length) {
            total = total + trueRange;
            if (++count == length) value = total / length;
        } else value = (*value * (length - 1) + trueRange) / length;
    }
};

struct SpikeTrend
{
    ProtectionAtr atr;
    D multiplier;
    Opt threshold, ratio;
    int entryBars, entryCount{};
    explicit SpikeTrend(Obj o)
        : atr(positive(o, "Length", 14)), multiplier(dec(o, "SpikeMultiplier", D::parse("2.5"))),
          entryBars(entryConfirmation(o, 1))
    {
        if (flag(o, "EnableExit", flag(o, "Enable", false)))
            throw std::invalid_argument("SpikeTrend is an entry filter; use EnableEntry");
        if (cmp(multiplier, 0) <= 0) throw std::invalid_argument("SpikeMultiplier must be positive");
    }
    void update(D high, D low, D close)
    {
        atr.update(high, low, close);
        threshold = atr.prior ? Opt(*atr.prior * multiplier) : Opt{};
        ratio = atr.prior && cmp(*atr.prior, 0) > 0 ? Opt(atr.trueRange / *atr.prior) : Opt{};
        const bool passes = threshold && cmp(atr.trueRange, *threshold) <= 0;
        entryCount = passes ? std::min(entryCount, entryBars - 1) + 1 : 0;
    }
};

struct ProfitGivebackTrend
{
    ProtectionAtr atr;
    D activation, fraction;
    Opt entry, entryAtr, extreme, maximumProfit, currentProfit, giveback, stop, completedClose;
    bool armed{}, hit{};
    explicit ProfitGivebackTrend(Obj o)
        : atr(positive(o, "Length", 14)),
          activation(dec(o, "ProfitActivationThreshold", D::parse("1.5"))),
          fraction(dec(o, "GivebackFraction", D::parse("0.3")))
    {
        if (flag(o, "EnableEntry", flag(o, "Enable", false)))
            throw std::invalid_argument("ProfitGivebackTrend is an exit filter; use EnableExit");
        if (cmp(activation, 0) < 0 || cmp(fraction, 0) <= 0 || cmp(fraction, 1) > 0)
            throw std::invalid_argument("ProfitGivebackTrend requires activation >= 0 and 0 < GivebackFraction <= 1");
    }
    void update(D high, D low, D close, bool holding, int side)
    {
        atr.update(high, low, close);
        completedClose = close;
        hit = false;
        if (!holding) {
            entry = entryAtr = extreme = maximumProfit = currentProfit = giveback = stop = {};
            armed = false;
            return;
        }
        if (!entryAtr && atr.value) entryAtr = atr.value;
        if (!entry || !extreme) return;
        const D favorable = side > 0 ? high : low;
        if (cmp(D(side) * (favorable - *extreme), 0) > 0) extreme = favorable;
        maximumProfit = D(side) * (*extreme - *entry);
        currentProfit = D(side) * (close - *entry);
        giveback = cmp(*maximumProfit, 0) > 0 ? Opt((*maximumProfit - *currentProfit) / *maximumProfit) : Opt{};
        if (entryAtr && cmp(*maximumProfit, 0) > 0 && cmp(*maximumProfit, activation * *entryAtr) >= 0)
            armed = true;
        if (armed) {
            stop = *entry + D(side) * (D(1) - fraction) * *maximumProfit;
            // The close is after the bar's extreme, so same-bar giveback is observable.
            hit = cmp(D(side) * (close - *stop), 0) <= 0;
        }
    }
    void open(D close)
    {
        entry = extreme = completedClose = close;
        entryAtr = atr.value;
        maximumProfit = currentProfit = D{};
        giveback = stop = {};
        armed = hit = false;
    }
};
}
