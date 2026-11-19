#pragma once
#include "profit_protection.hpp"
namespace mt {
struct EarlyFailure {
    ProtectionAtr atr;
    int side, maxBars, age{};
    D buffer, maxProgress;
    Opt entry, entryAtr, breakout, low, progress;
    explicit EarlyFailure(Obj o, int direction = -1) : side(direction), atr(positive(o,"ATRLength",14)), maxBars(positive(o,"MaxBarsAfterEntry",6)),
        buffer(dec(o,"BreakoutBufferATR",D::parse("0.2"))), maxProgress(dec(o,"MaxFavorableProgressATR",D::parse("0.5"))) {
        if (maxBars == INT_MAX || cmp(buffer,0)<0 || cmp(maxProgress,0)<=0) throw std::invalid_argument("Invalid early failure parameters");
    }
    bool evaluate(D favorable,D close,Opt bias,Opt previous,bool holding) {
        if (!holding) { age=0; entry.reset();entryAtr.reset();breakout.reset();low.reset();progress.reset();return false; }
        age=std::min(age+1,maxBars+1);
        if (low && side*cmp(favorable,*low)>0) low=favorable;
        if (entry && low) progress=D(side)*(*low-*entry);
        return age<=maxBars && entryAtr && cmp(*entryAtr,0)>0 && breakout &&
            side*cmp(close,*breakout-D(side)*buffer* *entryAtr)<0 && bias && previous && side*cmp(*bias,*previous)<0 &&
            progress && cmp(*progress,maxProgress* *entryAtr)<0;
    }
    void open(D close,Opt level) { age=0;entry=low=close;entryAtr=atr.value;breakout=level;progress=D{}; }
};
}
