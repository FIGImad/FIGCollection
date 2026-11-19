#pragma once
#include "profit_protection.hpp"
namespace mt {
struct DynamicDonchian {
    ProtectionAtr fast,slow;int base,min,max,length;
    explicit DynamicDonchian(Obj o):fast(positive(o,"ExitATRLength",14)),slow(positive(o,"ExitATRReferenceLength",100)),
        base(positive(o,"Length_Exit",positive(o,"Length",20))),min(positive(o,"MinExitLength",5)),max(positive(o,"MaxExitLength",75)),length(base) {
        if(min>max)throw std::invalid_argument("MinExitLength must not exceed MaxExitLength");
    }
    void update(D high,D low,D close) {
        fast.update(high,low,close);slow.update(high,low,close);
        D raw(base);
        if(fast.prior && slow.prior && cmp(*fast.prior,0)>0 && cmp(*slow.prior,0)>0)raw=D(base)* *slow.prior/ *fast.prior;
        if(cmp(raw,min)<0)raw=D(min);if(cmp(raw,max)>0)raw=D(max);
        length=int(std::floor(raw.number()+0.5));
    }
};
}
