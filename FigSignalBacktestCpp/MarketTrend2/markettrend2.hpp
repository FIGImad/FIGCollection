#pragma once
#include "fig/studies/collection_plugin.hpp"
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <algorithm>
#include <cmath>
#include <deque>
#include <set>
#include <stdexcept>
namespace mt2 {
using namespace winrt::Windows::Data::Json;
inline void require(bool ok,const char* message){if(!ok)throw std::invalid_argument(message);}
inline void keys(JsonObject o,std::initializer_list<const char*> allowed){std::set<std::string> names;for(auto k:allowed)names.insert(k);for(auto p:o)require(names.contains(winrt::to_string(p.Key())),"Unknown MarketTrend2 parameter");}
inline JsonObject section(JsonObject o,const wchar_t* k){return o.HasKey(k)?o.GetNamedObject(k):JsonObject{};}
inline double number(JsonObject o,const wchar_t* k,double d){double v=o.GetNamedNumber(k,d);require(std::isfinite(v),"Nonfinite parameter");return v;}
inline int integer(JsonObject o,const wchar_t* k,int d){double v=number(o,k,d);require(v>=1 && v<=10000 && std::floor(v)==v,"Invalid period");return int(v);}
struct Config {
 int direction=1,seconds=300,atrLength=14,maLength=40,slopeLookback=6,breakLength=40,effLength=20,effSmoothing=1;
 double minSlope=.02,buffer=0,minEfficiency=.3,effHysteresis=0,trailing=3;
 int adxLength=14,adxSmoothing=14,adxEntryBars=1,adxExitBars=1;
 double adxEntry=0,adxExit=0,minAdx=0;
 bool adxEntryEnabled=false,adxExitEnabled=false,adxChanging=false;
 int donExitLength=20,donEntryBars=1,donExitBars=1;double donExitBuffer=0;bool donEntryEnabled=true,donExitEnabled=false;
 bool profitEnabled=false;double profitActivation=3,profitGiveback=.5;int profitConfirm=1;
 bool earlyEnabled=false;int earlyBars=6,earlyConfirm=1;double earlyBuffer=0,earlyProgress=.5;
 int tsiLong=25,tsiShort=13,tsiEntryBars=1,tsiExitBars=1;double tsiEntry=0,tsiExit=0;bool tsiEntryEnabled=false,tsiExitEnabled=false;
 bool efficiency=false,reversal=true,freeze=false;
 Config(const std::string& json,int hostSeconds){
  auto o=JsonObject::Parse(winrt::to_hstring(json));keys(o,{"Direction","IntervalSeconds","ATRLength","Trend","Breakout","ChopFilter","Exit","ADXTrend","DonchianBreakout","TSITrend","EarlyBreakoutFailureTrend","ProfitProtectionTrend"});
  auto dir=o.GetNamedString(L"Direction",L"LONG");require(dir==L"LONG"||dir==L"SHORT","Direction must be LONG or SHORT");direction=dir==L"LONG"?1:-1;
  seconds=integer(o,L"IntervalSeconds",300);require(seconds==hostSeconds,"MarketTrend2 requires host bars at IntervalSeconds; aggregate before calling");atrLength=integer(o,L"ATRLength",14);
  auto t=section(o,L"Trend");keys(t,{"MALength","SlopeLookback","MinSlopeATR"});maLength=integer(t,L"MALength",40);slopeLookback=integer(t,L"SlopeLookback",6);minSlope=number(t,L"MinSlopeATR",.02);
  auto b=section(o,L"Breakout");keys(b,{"Length","BufferATR"});breakLength=integer(b,L"Length",40);buffer=number(b,L"BufferATR",0);
  require(!(o.HasKey(L"Breakout")&&o.HasKey(L"DonchianBreakout")),"Use Breakout or DonchianBreakout, not both");
  if(o.HasKey(L"DonchianBreakout")){
   auto d=section(o,L"DonchianBreakout");keys(d,{"EnableEntry","EnableExit","Length_Entry","Length_Exit","BufferATR_Entry","BufferATR_Exit","ConfirmationBars_Entry","ConfirmationBars_Exit"});
   donEntryEnabled=d.GetNamedBoolean(L"EnableEntry",true);donExitEnabled=d.GetNamedBoolean(L"EnableExit",false);
   breakLength=integer(d,L"Length_Entry",40);donExitLength=integer(d,L"Length_Exit",20);donEntryBars=integer(d,L"ConfirmationBars_Entry",1);donExitBars=integer(d,L"ConfirmationBars_Exit",1);
   buffer=number(d,L"BufferATR_Entry",0);donExitBuffer=number(d,L"BufferATR_Exit",0);require(donExitBuffer>=0,"Negative Donchian buffer");
  }
  auto c=section(o,L"ChopFilter");keys(c,{"Enabled","Length","MinEfficiency","Smoothing","Hysteresis"});efficiency=c.GetNamedBoolean(L"Enabled",false);effLength=integer(c,L"Length",20);minEfficiency=number(c,L"MinEfficiency",.3);effSmoothing=integer(c,L"Smoothing",1);effHysteresis=number(c,L"Hysteresis",0);require(effHysteresis>=0 && effHysteresis<=minEfficiency,"Hysteresis must be between zero and MinEfficiency");
  auto a=section(o,L"ADXTrend");keys(a,{"EnableEntry","EnableExit","Length","Smoothing","EntryBiasThreshold","ExitBiasThreshold","MinADX","RequireEntryAdxBiasChange","ConfirmationBars_Entry","ConfirmationBars_Exit"});
  adxEntryEnabled=a.GetNamedBoolean(L"EnableEntry",false);adxExitEnabled=a.GetNamedBoolean(L"EnableExit",false);adxChanging=a.GetNamedBoolean(L"RequireEntryAdxBiasChange",false);
  adxLength=integer(a,L"Length",14);adxSmoothing=integer(a,L"Smoothing",14);adxEntryBars=integer(a,L"ConfirmationBars_Entry",1);adxExitBars=integer(a,L"ConfirmationBars_Exit",1);
  adxEntry=number(a,L"EntryBiasThreshold",0);adxExit=number(a,L"ExitBiasThreshold",0);minAdx=number(a,L"MinADX",0);require(std::abs(adxEntry)<=100&&std::abs(adxExit)<=100&&minAdx>=0&&minAdx<=100,"Invalid ADX threshold");
  auto pp=section(o,L"ProfitProtectionTrend");keys(pp,{"EnableExit","ActivationATR","GivebackFraction","ConfirmationBars_Exit"});profitEnabled=pp.GetNamedBoolean(L"EnableExit",false);profitActivation=number(pp,L"ActivationATR",3);profitGiveback=number(pp,L"GivebackFraction",.5);profitConfirm=integer(pp,L"ConfirmationBars_Exit",1);require(profitActivation>0&&profitGiveback>0&&profitGiveback<1,"Invalid profit protection settings");
  auto ef=section(o,L"EarlyBreakoutFailureTrend");keys(ef,{"EnableExit","MaxBarsAfterEntry","BreakoutBufferATR","MaxFavorableProgressATR","ConfirmationBars_Exit"});
  earlyEnabled=ef.GetNamedBoolean(L"EnableExit",false);earlyBars=integer(ef,L"MaxBarsAfterEntry",6);earlyConfirm=integer(ef,L"ConfirmationBars_Exit",1);earlyBuffer=number(ef,L"BreakoutBufferATR",0);earlyProgress=number(ef,L"MaxFavorableProgressATR",.5);require(earlyBuffer>=0&&earlyProgress>=0&&earlyConfirm<=earlyBars,"Invalid early failure settings");
  auto ts=section(o,L"TSITrend");keys(ts,{"EnableEntry","EnableExit","LongLength","ShortLength","EntryThreshold","ExitThreshold","ConfirmationBars_Entry","ConfirmationBars_Exit"});
  tsiEntryEnabled=ts.GetNamedBoolean(L"EnableEntry",false);tsiExitEnabled=ts.GetNamedBoolean(L"EnableExit",false);
  tsiLong=integer(ts,L"LongLength",25);tsiShort=integer(ts,L"ShortLength",13);tsiEntryBars=integer(ts,L"ConfirmationBars_Entry",1);tsiExitBars=integer(ts,L"ConfirmationBars_Exit",1);
  tsiEntry=number(ts,L"EntryThreshold",0);tsiExit=number(ts,L"ExitThreshold",0);require(std::abs(tsiEntry)<=100&&std::abs(tsiExit)<=100,"Invalid TSI threshold");
  auto x=section(o,L"Exit");keys(x,{"TrailingATR","ExitOnTrendReversal","FreezeATRAtEntry"});trailing=number(x,L"TrailingATR",3);reversal=x.GetNamedBoolean(L"ExitOnTrendReversal",true);freeze=x.GetNamedBoolean(L"FreezeATRAtEntry",false);
  require(minSlope>=0 && buffer>=0 && minEfficiency>=0 && minEfficiency<=1 && trailing>0,"Invalid normalized threshold");
 }
 int lookback()const{return std::max({atrLength,maLength+slopeLookback,breakLength,donExitLength,effLength+1,adxLength+adxSmoothing,tsiLong+tsiShort})+2;}
};
struct State {
 std::deque<double> inputs,mas,highs,lows,closes,exitHighs,exitLows;
 double maSum=0,atrSum=0,atr=0,previousClose=0,entryAtr=0,extreme=0,stop=0,slope=0,eff=0,smoothedEff=0;
 int atrCount=0,side=0,reason=0;
 bool hasPrevious=false,slopeReady=false,effReady=false,effInitialized=false,effPass=false;
 double adxHigh=0,adxLow=0,adxClose=0,adxTR=0,plusDM=0,minusDM=0,plusDI=0,minusDI=0,bias=0,adx=0,dxSum=0;
 int dmCount=0,dxCount=0,adxEntryCount=0,adxExitCount=0;
 bool adxPrevious=false,diReady=false,adxReady=false;
 int donEntryCount=0,donExitCount=0;double donUpper=0,donLower=0,donExitUpper=0,donExitLower=0;bool donReady=false,donExitReady=false;
 double profitEntry=0,profitPeak=0;int profitCount=0;
 bool protectProfit(double close,const Config& c){
  if(!c.profitEnabled||entryAtr<=0)return false;
  double progress=c.direction*(close-profitEntry)/entryAtr;profitPeak=std::max(profitPeak,progress);
  double tolerance=1e-12*std::max({1.0,std::abs(progress),profitPeak,c.profitActivation});
  bool retraced=profitPeak+tolerance>=c.profitActivation&&progress<=profitPeak*(1-c.profitGiveback)+tolerance;
  profitCount=retraced?std::min(profitCount+1,c.profitConfirm):0;return profitCount>=c.profitConfirm;
 }
 double failureEntry=0,failureBoundary=0,failureProgress=0;int failureAge=0,failureCount=0;bool failureArmed=false;
 bool earlyFailure(double close,double high,double low,const Config& c){
  if(!c.earlyEnabled||!failureArmed||entryAtr<=0)return false;
  ++failureAge;failureProgress=std::max(failureProgress,c.direction*((c.direction>0?high:low)-failureEntry)/entryAtr);
  bool failed=failureAge<=c.earlyBars&&failureProgress<c.earlyProgress&&c.direction*(close-failureBoundary)<=-c.earlyBuffer*entryAtr;
  failureCount=failed?std::min(failureCount+1,c.earlyConfirm):0;return failureCount>=c.earlyConfirm;
 }
 double tsiPreviousClose=0,tsiLongSum=0,tsiLongAbsSum=0,tsiLongMom=0,tsiLongAbs=0,tsiShortSum=0,tsiShortAbsSum=0,tsiShortMom=0,tsiShortAbs=0,tsi=0;
 int tsiLongCount=0,tsiShortCount=0,tsiEntryCount=0,tsiExitCount=0;bool tsiHasPrevious=false,tsiReady=false;
 void updateTsiGate(const Config& c){
  bool entry=tsiReady&&c.direction*(tsi-c.tsiEntry)>=0;
  tsiEntryCount=entry?std::min(tsiEntryCount+1,c.tsiEntryBars):0;
  bool exit=side!=0&&tsiReady&&c.direction*(tsi-c.tsiExit)<=0;
  tsiExitCount=exit?std::min(tsiExitCount+1,c.tsiExitBars):0;
 }
 void updateTsi(double close,const Config& c){
  if(tsiHasPrevious){
   const double change=close-tsiPreviousClose,absolute=std::abs(change);
   if(tsiLongCount<c.tsiLong){tsiLongSum+=change;tsiLongAbsSum+=absolute;if(++tsiLongCount==c.tsiLong){tsiLongMom=tsiLongSum/c.tsiLong;tsiLongAbs=tsiLongAbsSum/c.tsiLong;}}
   else{const double alpha=2.0/(c.tsiLong+1);tsiLongMom+=alpha*(change-tsiLongMom);tsiLongAbs+=alpha*(absolute-tsiLongAbs);}
   if(tsiLongCount>=c.tsiLong){
    if(tsiShortCount<c.tsiShort){tsiShortSum+=tsiLongMom;tsiShortAbsSum+=tsiLongAbs;if(++tsiShortCount==c.tsiShort){tsiShortMom=tsiShortSum/c.tsiShort;tsiShortAbs=tsiShortAbsSum/c.tsiShort;tsiReady=true;}}
    else{const double alpha=2.0/(c.tsiShort+1);tsiShortMom+=alpha*(tsiLongMom-tsiShortMom);tsiShortAbs+=alpha*(tsiLongAbs-tsiShortAbs);}
    if(tsiReady)tsi=tsiShortAbs>0?std::clamp(100*(tsiShortMom/tsiShortAbs),-100.0,100.0):0;
   }
  }
  tsiPreviousClose=close;tsiHasPrevious=true;updateTsiGate(c);
 }
 void updateDonchian(double close,const Config& c){
  donReady=highs.size()==size_t(c.breakLength);donExitReady=exitHighs.size()==size_t(c.donExitLength);
  if(donReady){donUpper=*std::max_element(highs.begin(),highs.end());donLower=*std::min_element(lows.begin(),lows.end());}
  if(donExitReady){donExitUpper=*std::max_element(exitHighs.begin(),exitHighs.end());donExitLower=*std::min_element(exitLows.begin(),exitLows.end());}
  bool entry=donReady&&atrCount>=c.atrLength&&c.direction*(close-(c.direction>0?donUpper:donLower))>c.buffer*atr;
  donEntryCount=entry?std::min(donEntryCount+1,c.donEntryBars):0;
  bool exit=side!=0&&donExitReady&&atrCount>=c.atrLength&&c.direction*(close-(c.direction>0?donExitLower:donExitUpper)) < -c.donExitBuffer*atr;
  donExitCount=exit?std::min(donExitCount+1,c.donExitBars):0;
 }
 void updateAdx(double high,double low,double close,const Config& c){
  bool hadDI=diReady;double oldBias=bias;
  if(adxPrevious){
   double up=high-adxHigh,down=adxLow-low;
   double tr=std::max({high-low,std::abs(high-adxClose),std::abs(low-adxClose)});
   double p=up>down&&up>0?up:0,m=down>up&&down>0?down:0;
   if(dmCount<c.adxLength){adxTR+=tr;plusDM+=p;minusDM+=m;++dmCount;}
   else{adxTR=adxTR-adxTR/c.adxLength+tr;plusDM=plusDM-plusDM/c.adxLength+p;minusDM=minusDM-minusDM/c.adxLength+m;}
   if(dmCount>=c.adxLength){
    diReady=true;plusDI=adxTR>0?100*(plusDM/adxTR):0;minusDI=adxTR>0?100*(minusDM/adxTR):0;bias=plusDI-minusDI;
    double dx=plusDI+minusDI>0?100*std::abs(bias)/(plusDI+minusDI):0;
    if(dxCount<c.adxSmoothing){dxSum+=dx;if(++dxCount==c.adxSmoothing){adx=dxSum/c.adxSmoothing;adxReady=true;}}
    else adx=(adx*(c.adxSmoothing-1)+dx)/c.adxSmoothing;
   }
  }
  adxHigh=high;adxLow=low;adxClose=close;adxPrevious=true;
  bool entry=adxReady&&c.direction*(bias-c.adxEntry)>=0&&adx>=c.minAdx&&(!c.adxChanging||(hadDI&&c.direction*(bias-oldBias)>0));
  adxEntryCount=entry?std::min(adxEntryCount+1,c.adxEntryBars):0;
  bool exit=side!=0&&diReady&&c.direction*(bias-c.adxExit)<=0;
  adxExitCount=exit?std::min(adxExitCount+1,c.adxExitBars):0;
 }
 void updateEfficiencyGate(const Config& c){
  if(!effReady){effPass=false;effInitialized=false;return;}
  if(!effInitialized || c.effSmoothing==1){smoothedEff=eff;effInitialized=true;}
  else smoothedEff+=2.0/(c.effSmoothing+1)*(eff-smoothedEff);
  // On threshold is MinEfficiency; off threshold is MinEfficiency-Hysteresis.
  effPass=smoothedEff>=(effPass?c.minEfficiency-c.effHysteresis:c.minEfficiency);
 }
 void advance(const fig::PriceBar& b,const Config& c){
  double close=double(b.close),high=double(b.high),low=double(b.low);
  updateAdx(high,low,close,c);
  updateTsi(close,c);
  double tr=high-low;if(hasPrevious)tr=std::max({tr,std::abs(high-previousClose),std::abs(low-previousClose)});
  previousClose=close;hasPrevious=true;
  if(atrCount<c.atrLength){atrSum+=tr;if(++atrCount==c.atrLength)atr=atrSum/c.atrLength;}else atr=(atr*(c.atrLength-1)+tr)/c.atrLength;
  inputs.push_back(close);maSum+=close;if(inputs.size()>size_t(c.maLength)){maSum-=inputs.front();inputs.pop_front();}
  slopeReady=false;
  if(inputs.size()==size_t(c.maLength)){
   double ma=maSum/c.maLength;
   if(mas.size()==size_t(c.slopeLookback) && atrCount>=c.atrLength && atr>0){slope=(ma-mas.front())/(c.slopeLookback*atr);slopeReady=true;}
   mas.push_back(ma);if(mas.size()>size_t(c.slopeLookback))mas.pop_front();
  }
  closes.push_back(close);if(closes.size()>size_t(c.effLength+1))closes.pop_front();effReady=closes.size()==size_t(c.effLength+1);eff=0;
  if(effReady){double path=0;for(size_t i=1;i<closes.size();++i)path+=std::abs(closes[i]-closes[i-1]);if(path>0)eff=std::abs(close-closes.front())/path;}
  updateEfficiencyGate(c);
  updateDonchian(close,c);
  reason=0;
  if(side){
   // Only test the stop established before this completed bar. Never widen it.
   bool hit=c.direction>0?low<=stop:high>=stop;
   bool profitExit=protectProfit(close,c);
   if(profitExit){side=0;reason=8;}
   else if(earlyFailure(close,high,low,c)){side=0;reason=7;}
   else if(c.adxExitEnabled && adxExitCount>=c.adxExitBars){side=0;reason=4;}
   else if(c.donExitEnabled&&donExitCount>=c.donExitBars){side=0;reason=5;}
   else if(c.tsiExitEnabled&&tsiExitCount>=c.tsiExitBars){side=0;reason=6;}
   else if(hit || (c.reversal && slopeReady && c.direction*slope<=0)){side=0;reason=hit?2:3;}
   else {
    extreme=c.direction>0?std::max(extreme,high):std::min(extreme,low);
    double distance=c.trailing*(c.freeze?entryAtr:atr);
    double next=extreme-c.direction*distance;stop=c.direction>0?std::max(stop,next):std::min(stop,next);
   }
  }else if((!c.tsiEntryEnabled || tsiEntryCount>=c.tsiEntryBars) && (!c.adxEntryEnabled || adxEntryCount>=c.adxEntryBars) && slopeReady && c.direction*slope>c.minSlope && (!c.donEntryEnabled || donEntryCount>=c.donEntryBars) && (!c.efficiency || (effReady && effPass))){
   profitEntry=close;profitPeak=0;profitCount=0;
   failureEntry=close;failureBoundary=c.direction>0?donUpper:donLower;failureProgress=0;failureAge=0;failureCount=0;failureArmed=donReady&&c.donEntryEnabled;
   side=c.direction;entryAtr=atr;extreme=close;stop=close-c.direction*c.trailing*entryAtr;reason=1;
  }
  exitHighs.push_back(high);exitLows.push_back(low);if(exitHighs.size()>size_t(c.donExitLength)){exitHighs.pop_front();exitLows.pop_front();}
  highs.push_back(high);lows.push_back(low);if(highs.size()>size_t(c.breakLength)){highs.pop_front();lows.pop_front();}
 }
};
struct Engine {
 Config cfg;State state;fig::PriceBar pending{};bool hasPending=false;
 Engine(const std::string& p,int seconds):cfg(p,seconds){}
 void process(const fig::PriceBar& bar,fig::StudyBar& out){
  require(std::isfinite(double(bar.close))&&std::isfinite(double(bar.high))&&std::isfinite(double(bar.low))&&std::isfinite(double(bar.open))&&bar.high>=bar.low&&bar.high>=bar.close&&bar.high>=bar.open&&bar.low<=bar.close&&bar.low<=bar.open,"Invalid OHLC");
  if(hasPending)state.advance(pending,cfg);pending=bar;hasPending=true;
  out.price=bar;out.studies.clear();out.text_studies.clear();
  out.studies["MT2_SIDE"]=state.side;out.studies["MT2_SIGNAL"]=state.side;out.studies["MT2_ATR"]=state.atrCount>=cfg.atrLength?std::optional<fig::Decimal>(state.atr):std::nullopt;
  out.studies["MT2_SLOPEATR"]=state.slopeReady?std::optional<fig::Decimal>(state.slope):std::nullopt;
  out.studies["MT2_EFFICIENCY"]=state.effReady?std::optional<fig::Decimal>(state.eff):std::nullopt;
  out.studies["MT2_EFFICIENCY_SMOOTHED"]=state.effReady?std::optional<fig::Decimal>(state.smoothedEff):std::nullopt;out.studies["MT2_EFFICIENCY_PASS"]=state.effPass?1:0;
  out.studies["MT2_ADX"]=state.adxReady?std::optional<fig::Decimal>(state.adx):std::nullopt;
  out.studies["MT2_ADXBIAS"]=state.diReady?std::optional<fig::Decimal>(state.bias):std::nullopt;
  out.studies["MT2_PLUSDI"]=state.diReady?std::optional<fig::Decimal>(state.plusDI):std::nullopt;
  out.studies["MT2_MINUSDI"]=state.diReady?std::optional<fig::Decimal>(state.minusDI):std::nullopt;
  out.studies["MT2_DONCHIAN_UPPER"]=state.donReady?std::optional<fig::Decimal>(state.donUpper):std::nullopt;
  out.studies["MT2_DONCHIAN_LOWER"]=state.donReady?std::optional<fig::Decimal>(state.donLower):std::nullopt;
  out.studies["MT2_DONCHIAN_EXIT_UPPER"]=state.donExitReady?std::optional<fig::Decimal>(state.donExitUpper):std::nullopt;
  out.studies["MT2_DONCHIAN_EXIT_LOWER"]=state.donExitReady?std::optional<fig::Decimal>(state.donExitLower):std::nullopt;
  out.studies["MT2_TSI"]=state.tsiReady?std::optional<fig::Decimal>(state.tsi):std::nullopt;
  out.studies["MT2_TSI_ENTRY_PASS"]=state.tsiEntryCount>=cfg.tsiEntryBars?1:0;
  out.studies["MT2_TSI_EXIT_PASS"]=state.tsiExitCount>=cfg.tsiExitBars?1:0;
  out.studies["MT2_STOP"]=state.side?std::optional<fig::Decimal>(state.stop):std::nullopt;out.studies["MT2_REASON"]=state.reason;
 }
};
class Collection final:public fig::StudyCollection,public fig::StreamingStudyCollection {
 struct Block{Engine before;std::vector<fig::PriceBar> prices;};Engine engine;fig::StudyBar output;std::deque<Block> blocks;
 public:Collection(const std::string& p,int sec):engine(p,sec){}
 std::string_view type()const noexcept override{return "MT2";}
 size_t maximum_lookback()const noexcept override{return engine.cfg.lookback();}
 fig::StudyBar process(const fig::PriceBar& b)override{return process_view(b);}
 const fig::StudyBar& process_view(const fig::PriceBar& b)override{
  if(!blocks.empty()&&b.raw_time<=blocks.back().prices.back().raw_time){
   if(b.raw_time<blocks.front().prices.front().raw_time)throw std::out_of_range("MT2 revision predates retained history");
   while(blocks.size()>1&&b.raw_time<blocks.back().prices.front().raw_time)blocks.pop_back();
   auto& block=blocks.back();while(!block.prices.empty()&&block.prices.back().raw_time>=b.raw_time)block.prices.pop_back();engine=block.before;for(auto& p:block.prices)engine.process(p,output);
  }
  if(blocks.empty()||blocks.back().prices.size()==32){blocks.push_back({engine,{}});if(blocks.size()>2)blocks.pop_front();}
  engine.process(b,output);blocks.back().prices.push_back(b);return output;
 }
};
}

