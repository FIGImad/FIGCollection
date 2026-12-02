#include "markettrend2.hpp"
namespace mt2 {
void self_test(){
 {Config c(R"({"TSITrend":{"LongLength":2,"ShortLength":2,"ConfirmationBars_Entry":2,"ConfirmationBars_Exit":2}})",300);State s;
 double closes[]={100,102,101,104};for(int i=0;i<4;i++){s.updateTsi(closes[i],c);require(i>=3||!s.tsiReady,"TSI premature warmup");}
 require(s.tsiReady&&std::abs(s.tsi-200.0/3)<1e-10,"TSI SMA-seeded reference");s.updateTsi(102,c);require(std::abs(s.tsi-100.0/57)<1e-10,"TSI EMA reference");
 State mirror;for(double v:closes)mirror.updateTsi(200-v,c);require(std::abs(mirror.tsi+200.0/3)<1e-10,"TSI mirror");
 State flat;for(int i=0;i<12;i++)flat.updateTsi(100,c);require(flat.tsiReady&&flat.tsi==0,"TSI flat denominator");
 State gate;gate.tsiReady=true;gate.tsi=1;gate.updateTsiGate(c);require(gate.tsiEntryCount==1,"TSI confirmation start");gate.updateTsiGate(c);require(gate.tsiEntryCount==2,"TSI confirmation");gate.tsi=-1;gate.updateTsiGate(c);require(gate.tsiEntryCount==0,"TSI reset");
 gate.side=1;gate.tsi=0;gate.updateTsiGate(c);gate.updateTsiGate(c);require(gate.tsiExitCount==2,"TSI equality exit");gate.side=0;gate.updateTsiGate(c);require(gate.tsiExitCount==0,"TSI holding-only exit");
 c.direction=-1;gate.tsi=-1;gate.tsiEntryCount=0;gate.updateTsiGate(c);require(gate.tsiEntryCount==1,"TSI SHORT entry");gate.side=-1;gate.tsi=1;gate.updateTsiGate(c);require(gate.tsiExitCount==1,"TSI SHORT exit");
 for(auto bad:{R"({"TSITrend":{"LongLength":0}})",R"({"TSITrend":{"EntryThreshold":101}})",R"({"TSITrend":{"Unknown":true}})"}){bool failed=false;try{Config x(bad,300);}catch(...){failed=true;}require(failed,"TSI validation");}
 }

 {Config c(R"({"ATRLength":1,"DonchianBreakout":{"Length_Entry":2,"Length_Exit":2,"ConfirmationBars_Entry":2,"ConfirmationBars_Exit":2,"BufferATR_Entry":0.5}})",300);State s;s.atrCount=1;s.atr=2;s.highs={101,102};s.lows={99,98};s.exitHighs={101,102};s.exitLows={99,98};
 s.updateDonchian(103,c);require(s.donEntryCount==0,"Donchian strict buffer boundary");s.updateDonchian(104,c);require(s.donEntryCount==1&&s.donUpper==102,"Donchian prior channel");s.updateDonchian(104,c);require(s.donEntryCount==2,"Donchian entry confirmation");s.updateDonchian(100,c);require(s.donEntryCount==0,"Donchian reset");
 s.side=1;s.updateDonchian(98,c);require(s.donExitCount==0,"Donchian strict exit boundary");s.updateDonchian(97,c);s.updateDonchian(97,c);require(s.donExitCount==2,"Donchian exit confirmation");s.side=0;s.updateDonchian(97,c);require(s.donExitCount==0,"Donchian holding-only exit");
 c.direction=-1;s.updateDonchian(96,c);require(s.donEntryCount==1,"Donchian SHORT entry");s.side=-1;s.updateDonchian(103,c);require(s.donExitCount==1,"Donchian SHORT exit");
 bool rejected=false;try{Config bad(R"({"Breakout":{},"DonchianBreakout":{}})",300);}catch(...){rejected=true;}require(rejected,"Ambiguous breakout config");}

 {Config c(R"({"ADXTrend":{"Length":2,"Smoothing":2}})",300);State s;
 for(int i=0;i<4;i++){s.updateAdx(100.5+i,99.5+i,100+i,c);require(i>=3||!s.adxReady,"ADX premature warmup");}
 require(s.adxReady&&std::abs(s.adx-100)<1e-10&&std::abs(s.plusDI-200.0/3)<1e-10&&s.minusDI==0,"ADX reference vector");
 State flat;for(int i=0;i<10;i++)flat.updateAdx(100,100,100,c);require(flat.adxReady&&flat.adx==0&&flat.bias==0,"ADX flat vector");
 State mirror;for(int i=0;i<4;i++)mirror.updateAdx(100.5-i,99.5-i,100-i,c);require(std::abs(mirror.bias+s.bias)<1e-10&&mirror.adx==s.adx,"ADX mirror");}

 {Config c(R"({"ChopFilter":{"MinEfficiency":0.3,"Hysteresis":0.05}})",300);State s;s.effReady=true;
  double values[]={.31,.27,.24,.29,.30};bool expected[]={true,true,false,false,true};
  for(int i=0;i<5;i++){s.eff=values[i];s.updateEfficiencyGate(c);require(s.effPass==expected[i],"Efficiency hysteresis");}
  c.effSmoothing=3;s=State{};s.effReady=true;s.eff=.2;s.updateEfficiencyGate(c);s.eff=.4;s.updateEfficiencyGate(c);require(std::abs(s.smoothedEff-.3)<1e-12,"Efficiency EMA");
 }

 const std::string p=R"({"ATRLength":3,"Trend":{"MALength":4,"SlopeLookback":2,"MinSlopeATR":0.02},"Breakout":{"Length":4,"BufferATR":0.1},"ChopFilter":{"Enabled":true,"Length":4,"MinEfficiency":0.3},"Exit":{"TrailingATR":2,"FreezeATRAtEntry":true}})";
 for(int direction:{1,-1}){
  auto json=p;if(direction<0)json.insert(1,"\"Direction\":\"SHORT\",");Collection a(json,300),scaled(json,300),flat(json,300);int entries=0,exits=0,prev=0;double priorStop=0;
  for(int i=0;i<300;++i){double x=100+(i%40<20?i%20:40-i%40);if(direction<0)x=200-x;
   fig::PriceBar b{.raw_time=1800000000LL+i*300,.open=x,.high=x+.5,.low=x-.5,.close=x};
   auto row=a.process(b);auto z=b;z.open*=10;z.high*=10;z.low*=10;z.close*=10;auto other=scaled.process(z);
   require(row.studies.at("MT2_SIDE")==other.studies.at("MT2_SIDE"),"Scale invariance");
   int side=int(row.studies.at("MT2_SIDE").value_or(0));if(side&&!prev)++entries;if(!side&&prev)++exits;
   if(side&&prev)require(direction*(double(row.studies.at("MT2_STOP").value())-priorStop)>=-1e-9,"Stop widened");
   if(side)priorStop=double(row.studies.at("MT2_STOP").value());prev=side;
   auto revision=b;revision.high+=50;auto revised=a.process(revision);require(row.studies==revised.studies,"Current uncompleted bar changed decision");require(a.process(b).studies==row.studies,"Correction replay");
   b.open=b.high=b.low=b.close=100;require(flat.process(b).studies.at("MT2_SIDE").value_or(0)==0,"Flat-market entry");
  }
  require(entries>2&&exits>2,"Tests did not exercise entries/exits");
 }
 for(auto json:{R"({"ATRLength":0})",R"({"ChopFilter":{"MinEfficiency":2}})",R"({"Unknown":1})",R"({"Direction":"BAD"})"}){bool rejected=false;try{Config c(json,300);}catch(...){rejected=true;}require(rejected,"Invalid config accepted");}
 bool rejected=false;try{Config c("{}",60);}catch(...){rejected=true;}require(rejected,"Interval mismatch accepted");
}
}
extern "C" __declspec(dllexport) const fig::CollectionPluginApi* __cdecl FIGGetCollectionPlugin() noexcept{
 static const fig::CollectionPluginApi api{.name="MarketTrend2",.register_collections=[](fig::StudyRegistry& r){r.add("MT2",[](const auto& cfg,const auto&,const auto& interval){return std::make_unique<mt2::Collection>(cfg.parameters,interval.length_seconds);});},.self_test=[](){mt2::self_test();}};return &api;
}
