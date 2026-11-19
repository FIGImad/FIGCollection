#pragma once
#include "options.hpp"
#include <deque>
namespace mt {
struct PriceLossBrake {
    int side;D maxLoss;Opt entry,stop,lossPct;
    bool rapid;int lookback,rapidBars,rapidCount{};D movePct,rapidMaxLoss;Opt rapidStop,move;std::deque<D> closes;
    bool rapidReady() const{return rapid && rapidCount>=rapidBars;}
    PriceLossBrake(Obj o,int direction):side(direction),maxLoss(dec(o,"MaxLossPct",D::parse("0.5"))),rapid(flag(o,"UseRapidMoveBrake",false)),
        lookback(rapid?positive(o,"RapidMoveLookbackBars",3):3),rapidBars(rapid?positive(o,"RapidMoveConfirmationBars",1):1),
        movePct(rapid?dec(o,"RapidMovePct",D::parse("0.4")):D::parse("0.4")),rapidMaxLoss(rapid?dec(o,"RapidMoveMaxLossPct",D::parse("0.5")):D::parse("0.5")) {
        if(rapid && (cmp(movePct,0)<=0 || cmp(movePct,100)>=0 || cmp(rapidMaxLoss,0)<=0 || cmp(rapidMaxLoss,100)>=0))throw std::invalid_argument("Rapid move percentages must be greater than zero and less than 100");
        if(cmp(maxLoss,0)<=0 || cmp(maxLoss,100)>=0)throw std::invalid_argument("PriceLossBrakeTrend requires 0 < MaxLossPct < 100");
    }
    bool update(D close,bool holding) {
        move.reset();
        if(rapid){
            if(closes.size()==size_t(lookback)){
                if(cmp(closes.front(),0)>0){D m=D(side)*(closes.front()-close)/closes.front()*D(100);move=cmp(m,0)>0?m:D{};}
                closes.pop_front();
            }
            closes.push_back(close);
        }
        bool hit=holding && rapid && entry && cmp(*entry,0)>0 && rapidStop && side*cmp(close,*rapidStop)<=0 && move && cmp(*move,movePct)>=0;
        rapidCount=hit?std::min(rapidCount,rapidBars-1)+1:0;
        if(!holding){entry.reset();stop.reset();lossPct.reset();rapidStop.reset();return false;}
        if(!entry || cmp(*entry,0)<=0 || !stop)return false;
        D loss=D(side)*(*entry-close)/ *entry*D(100);lossPct=cmp(loss,0)>0?loss:D{};
        return side*cmp(close,*stop)<=0;
    }
    void open(D close){rapidCount=0;rapidStop=rapid && cmp(close,0)>0?Opt(close*(D(1)-D(side)*rapidMaxLoss/100)):Opt{};entry=close;stop=cmp(close,0)>0?Opt(close*(D(1)-D(side)*maxLoss/100)):Opt{};lossPct=stop?Opt(D{}):Opt{};}
};
}
