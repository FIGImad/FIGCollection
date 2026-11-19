#pragma once
#include "options.hpp"
#include <deque>
namespace mt {
struct BBTraversal {
    int side,n,maxBars,age{};bool freeze,armed{};D multiplier,armAt,exitAt;
    std::deque<D> closes;Opt lower,width,frozenLower,frozenWidth,percentB;
    BBTraversal(Obj o,int direction):side(direction),n(positive(o,"Length",20)),maxBars(positive(o,"MaxTraversalBars",4)),freeze(flag(o,"FreezeBandsOnArm",true)),multiplier(dec(o,"StdDevMultiplier",D(2))),armAt(dec(o,"ArmPercentB",D(1))),exitAt(dec(o,"ExitPercentB",D::parse("0.5"))) {
        if(n<2 || maxBars<positive(o,"ConfirmationBars_Exit",1) || cmp(multiplier,0)<=0 || cmp(armAt,exitAt)<=0)throw std::invalid_argument("Invalid BBTraversalExitTrend parameters");
    }
    void reset(){armed=false;age=0;frozenLower.reset();frozenWidth.reset();percentB.reset();}
    void open(D close){
        if(!width || cmp(*width,0)<=0)return;
        D raw=(close-*lower)/ *width;
        if(cmp(side>0?raw:D(1)-raw,armAt)<0)return;
        armed=true;age=0;frozenLower=lower;frozenWidth=width;percentB=raw;
    }
    bool update(D close,bool holding){
        if(closes.size()==size_t(n))closes.pop_front();closes.push_back(close);lower.reset();width.reset();
        if(closes.size()==size_t(n)) {
            D sum;for(auto x:closes)sum=sum+x;D mean=sum/n,variance;
            for(auto x:closes)variance=variance+(x-mean)*(x-mean);
            D half=multiplier*D::from(std::sqrt((variance/n).number()));lower=mean-half;width=D(2)*half;
        }
        if(!holding){reset();return false;}
        if(!armed){open(close);return false;}
        if(age>=maxBars){reset();return false;}++age;
        Opt l=freeze?frozenLower:lower,w=freeze?frozenWidth:width;
        percentB=w && cmp(*w,0)>0?Opt((close-*l)/ *w):Opt{};
        return percentB && cmp(side>0?*percentB:D(1)-*percentB,exitAt)<=0;
    }
};
}
