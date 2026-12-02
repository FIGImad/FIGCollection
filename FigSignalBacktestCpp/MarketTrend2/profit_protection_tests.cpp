#include "markettrend2.hpp"
#include <cassert>
int main(){mt2::Config c("{}",300);c.profitEnabled=true;c.profitActivation=2;c.profitGiveback=.5;c.profitConfirm=2;
for(int direction:{1,-1}){c.direction=direction;mt2::State s;s.entryAtr=2;s.profitEntry=100;auto check=[&](double x){return s.protectProfit(100+direction*x*2,c);};
assert(!check(1));assert(!check(0));assert(!check(2));assert(!check(1));assert(!check(1.5));assert(!check(1));assert(check(1));
s.profitCount=0;assert(!check(4));assert(!check(2));assert(check(2));
c.profitEnabled=false;assert(!check(-10));c.profitEnabled=true;s.entryAtr=0;assert(!check(0));
}
for(auto j:{R"({"ProfitProtectionTrend":{"GivebackFraction":0}})",R"({"ProfitProtectionTrend":{"GivebackFraction":1}})",R"({"ProfitProtectionTrend":{"ActivationATR":0}})"}){bool rejected=false;try{mt2::Config bad(j,300);}catch(...){rejected=true;}assert(rejected);}
}
