#pragma once
#include "options.hpp"
namespace mt {
struct BiasDelta {
    bool linear{}, clamp{true};
    D constant{4}, x1{}, x2{}, y1{}, y2{};
    void configure(Obj o) {
        auto mode = str(o,"BiasDeltaMode","Constant");
        if (mode != "Constant" && mode != "Linear") throw std::invalid_argument("BiasDeltaMode must be Constant or Linear");
        if (str(o,"BiasDeltaReference","ExtremeBias") != "ExtremeBias") throw std::invalid_argument("BiasDeltaReference must be ExtremeBias");
        linear = mode == "Linear"; constant = dec(o,"BiasDelta",4); clamp = flag(o,"ClampBiasDelta",true);
        if (!linear) return;
        auto points = objects(field(o,"BiasDeltaPoints"));
        if (points.size()!=2) throw std::invalid_argument("Linear BiasDelta requires exactly two BiasDeltaPoints");
        for (auto p : points) if (kind(field(p,"Bias"))==JsonValueType::Null || kind(field(p,"Delta"))==JsonValueType::Null)
            throw std::invalid_argument("BiasDeltaPoints require Bias and Delta");
        x1=dec(points[0],"Bias",0); y1=dec(points[0],"Delta",0); x2=dec(points[1],"Bias",0); y2=dec(points[1],"Delta",0);
        if (!cmp(x1,x2) || cmp(x1,-100)<0 || cmp(x1,100)>0 || cmp(x2,-100)<0 || cmp(x2,100)>0)
            throw std::invalid_argument("BiasDeltaPoints require distinct biases in -100..100");
    }
    D evaluate(D bias) const {
        if (!linear) return constant;
        if (clamp) {
            D lo=cmp(x1,x2)<0?x1:x2, hi=cmp(x1,x2)>0?x1:x2;
            if (cmp(bias,lo)<0) bias=lo;
            if (cmp(bias,hi)>0) bias=hi;
        }
        return y1+(bias-x1)*(y2-y1)/(x2-x1);
    }
};
}
