#pragma once
#include "profit_protection.hpp"
#include <deque>
namespace mt {
struct ExtensionRebound {
    ProtectionAtr atr; int side,n,maxBars,age{},entryBars; D maxExtension,minExtension,rebound;
    std::deque<D> closes,atrs; Opt ratio,entryExtension,entryAtr,lowClose,reboundRatio;
    explicit ExtensionRebound(Obj o,int direction = -1):side(direction),atr(positive(o,"ATRLength",14)),n(positive(o,"LookbackBars",3)),maxBars(positive(o,"MaxBarsAfterEntry",6)),entryBars(entryConfirmation(o,1)),
        maxExtension(dec(o,"EntryMaxExtensionATR",D(4))),minExtension(dec(o,"ExitMinEntryExtensionATR",D(2))),rebound(dec(o,"ReboundATR",D(1))) {
        if(maxBars==INT_MAX || maxBars<positive(o,"ConfirmationBars_Exit",1) || cmp(maxExtension,0)<=0 || cmp(minExtension,0)<0 || cmp(rebound,0)<=0) throw std::invalid_argument("Invalid extension/rebound parameters");
    }
    bool update(D high,D low,D close,bool holding) {
        atr.update(high,low,close);ratio.reset();
        if(closes.size()==size_t(n)) {
            if(cmp(atrs.front(),0)>0) {D r=D(side)*(close-closes.front())/atrs.front();ratio=cmp(r,0)>0?r:D{};}
            closes.pop_front();atrs.pop_front();
        }
        closes.push_back(close);atrs.push_back(atr.value.value_or(D{}));
        if(!holding){age=0;entryExtension.reset();entryAtr.reset();lowClose.reset();reboundRatio.reset();return false;}
        age=std::min(age+1,maxBars+1);
        if(lowClose && side*cmp(close,*lowClose)>0)lowClose=close;
        reboundRatio=entryAtr && cmp(*entryAtr,0)>0 && lowClose ? Opt(D(side)*(*lowClose-close)/ *entryAtr):Opt{};
        return age<=maxBars && entryExtension && cmp(*entryExtension,minExtension)>=0 && reboundRatio && cmp(*reboundRatio,rebound)>=0;
    }
    bool entryPass() const{return ratio && cmp(*ratio,maxExtension)<=0;}
    void open(D close){age=0;entryExtension=ratio;entryAtr=atr.prior;lowClose=close;reboundRatio=D{};}
};
}
