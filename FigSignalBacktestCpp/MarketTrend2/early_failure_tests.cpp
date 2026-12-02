#include "markettrend2.hpp"
#include <cassert>
int main(){mt2::Config c("{}",300);c.earlyEnabled=true;c.earlyBars=3;c.earlyConfirm=2;c.earlyBuffer=.25;c.earlyProgress=.5;
for(int direction:{1,-1}){c.direction=direction;mt2::State s;s.entryAtr=2;s.failureArmed=true;s.failureEntry=100;s.failureBoundary=100;
auto check=[&](double x){return s.earlyFailure(100+direction*x,100+direction*x+.1,100+direction*x-.1,c);};
assert(!check(-1));assert(!check(0));assert(!check(-1));assert(!check(-1)); // reset then expired
s.failureAge=s.failureCount=0;assert(!check(-1));assert(check(-1));
s.failureAge=s.failureCount=0;s.failureProgress=.5;assert(!check(-1)); // progress boundary disarms
s.failureProgress=0;c.earlyEnabled=false;assert(!check(-1));c.earlyEnabled=true;
}
bool rejected=false;try{mt2::Config bad(R"({"EarlyBreakoutFailureTrend":{"MaxBarsAfterEntry":1,"ConfirmationBars_Exit":2}})",300);}catch(...){rejected=true;}assert(rejected);
}
