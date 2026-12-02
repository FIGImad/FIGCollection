using System.Text.Json;
using System.Text.Json.Serialization;
using FIGCommon.Models;
using FIGCommon.Utilities;
namespace FIG.Studies;
public sealed class MarketTrend2Factory:IStudyCollectionFactory {
 public string ColType=>"MT2"; public string Version=>"1.0.0"; public int ApiVersion=>StudyPluginApi.CurrentVersion;
 public StudyColBase Create(StudyCollectionContext context)=>new StudyColMarketTrend2(context);
}
public sealed class Trend2Options {public int MALength{get;set;}=40;public int SlopeLookback{get;set;}=6;public double MinSlopeATR{get;set;}=.02;}
public sealed class Breakout2Options {public int Length{get;set;}=40;public double BufferATR{get;set;}=0;}
public sealed class Donchian2Options {
 public bool EnableEntry{get;set;}=true;public bool EnableExit{get;set;}=false;
 public int Length_Entry{get;set;}=40;public int Length_Exit{get;set;}=20;public int ConfirmationBars_Entry{get;set;}=1;public int ConfirmationBars_Exit{get;set;}=1;
 public double BufferATR_Entry{get;set;}=0;public double BufferATR_Exit{get;set;}=0;
}
public sealed class Chop2Options {public bool Enabled{get;set;}=false;public int Length{get;set;}=20;public double MinEfficiency{get;set;}=.3;public int Smoothing{get;set;}=1;public double Hysteresis{get;set;}=0;}
public sealed class Adx2Options {
 public bool EnableEntry{get;set;}=false;public bool EnableExit{get;set;}=false;public bool RequireEntryAdxBiasChange{get;set;}=false;
 public int Length{get;set;}=14;public int Smoothing{get;set;}=14;public int ConfirmationBars_Entry{get;set;}=1;public int ConfirmationBars_Exit{get;set;}=1;
 public double EntryBiasThreshold{get;set;}=0;public double ExitBiasThreshold{get;set;}=0;public double MinADX{get;set;}=0;
}
public sealed class ProfitProtection2Options {
 public bool EnableExit{get;set;}=false;public double ActivationATR{get;set;}=3;public double GivebackFraction{get;set;}=.5;public int ConfirmationBars_Exit{get;set;}=1;
}
public sealed class EarlyFailure2Options {
 public bool EnableExit{get;set;}=false;public int MaxBarsAfterEntry{get;set;}=6;public double BreakoutBufferATR{get;set;}=0;public double MaxFavorableProgressATR{get;set;}=.5;public int ConfirmationBars_Exit{get;set;}=1;
}
public sealed class Tsi2Options {
 public bool EnableEntry{get;set;}=false;public bool EnableExit{get;set;}=false;
 public int LongLength{get;set;}=25;public int ShortLength{get;set;}=13;public int ConfirmationBars_Entry{get;set;}=1;public int ConfirmationBars_Exit{get;set;}=1;
 public double EntryThreshold{get;set;}=0;public double ExitThreshold{get;set;}=0;
}
public sealed class Exit2Options {public double TrailingATR{get;set;}=3;public bool ExitOnTrendReversal{get;set;}=true;public bool FreezeATRAtEntry{get;set;}=false;}
public sealed class MarketTrend2Options {
 public string Direction{get;set;}="LONG";public int IntervalSeconds{get;set;}=300;public int ATRLength{get;set;}=14;
 public Donchian2Options DonchianBreakout{get;set;}=new();
 public ProfitProtection2Options ProfitProtectionTrend{get;set;}=new();
 public EarlyFailure2Options EarlyBreakoutFailureTrend{get;set;}=new();
 public Tsi2Options TSITrend{get;set;}=new();
 public Adx2Options ADXTrend{get;set;}=new();
 public Trend2Options Trend{get;set;}=new();public Breakout2Options Breakout{get;set;}=new();public Chop2Options ChopFilter{get;set;}=new();public Exit2Options Exit{get;set;}=new();
 [JsonIgnore]public int Side=>Direction=="LONG"?1:-1;
 [JsonIgnore]public int Lookback=>new[]{ATRLength,Trend.MALength+Trend.SlopeLookback,Breakout.Length,DonchianBreakout.Length_Exit,ChopFilter.Length+1,ADXTrend.Length+ADXTrend.Smoothing,TSITrend.LongLength+TSITrend.ShortLength}.Max()+2;
 public static MarketTrend2Options Parse(JsonElement json,int seconds){
  var c=json.Deserialize<MarketTrend2Options>(new JsonSerializerOptions{UnmappedMemberHandling=JsonUnmappedMemberHandling.Disallow})??throw new InvalidDataException("Missing MT2 parameters");
  var pp=c.ProfitProtectionTrend;if(pp is null||!double.IsFinite(pp.ActivationATR)||pp.ActivationATR<=0||!double.IsFinite(pp.GivebackFraction)||pp.GivebackFraction<=0||pp.GivebackFraction>=1||pp.ConfirmationBars_Exit<1||pp.ConfirmationBars_Exit>10000)throw new InvalidDataException("Invalid profit protection settings");
  if(c.EarlyBreakoutFailureTrend is null)throw new InvalidDataException("Null early failure section");
  var ef=c.EarlyBreakoutFailureTrend;if(ef.MaxBarsAfterEntry<1||ef.MaxBarsAfterEntry>10000||ef.ConfirmationBars_Exit<1||ef.ConfirmationBars_Exit>ef.MaxBarsAfterEntry||!double.IsFinite(ef.BreakoutBufferATR)||ef.BreakoutBufferATR<0||!double.IsFinite(ef.MaxFavorableProgressATR)||ef.MaxFavorableProgressATR<0)throw new InvalidDataException("Invalid early failure settings");
  if(c.TSITrend is null||c.DonchianBreakout is null||c.ADXTrend is null||c.Trend is null||c.Breakout is null||c.ChopFilter is null||c.Exit is null)throw new InvalidDataException("Null MT2 section");
  if(json.TryGetProperty("DonchianBreakout",out _)){
   if(json.TryGetProperty("Breakout",out _))throw new InvalidDataException("Use Breakout or DonchianBreakout, not both");
   c.Breakout.Length=c.DonchianBreakout.Length_Entry;c.Breakout.BufferATR=c.DonchianBreakout.BufferATR_Entry;
  }else{c.DonchianBreakout.Length_Entry=c.Breakout.Length;c.DonchianBreakout.BufferATR_Entry=c.Breakout.BufferATR;}
  if(c.Direction is not ("LONG" or "SHORT")||c.IntervalSeconds!=seconds)throw new InvalidDataException("Invalid direction or host interval mismatch; aggregate bars before calling MT2");
  foreach(int n in new[]{c.IntervalSeconds,c.ATRLength,c.Trend.MALength,c.Trend.SlopeLookback,c.Breakout.Length,c.ChopFilter.Length,c.ChopFilter.Smoothing,c.DonchianBreakout.Length_Exit,c.DonchianBreakout.ConfirmationBars_Entry,c.DonchianBreakout.ConfirmationBars_Exit,c.ADXTrend.Length,c.ADXTrend.Smoothing,c.ADXTrend.ConfirmationBars_Entry,c.ADXTrend.ConfirmationBars_Exit,c.TSITrend.LongLength,c.TSITrend.ShortLength,c.TSITrend.ConfirmationBars_Entry,c.TSITrend.ConfirmationBars_Exit})if(n<1||n>10000)throw new InvalidDataException("Invalid period");
  foreach(double x in new[]{c.Trend.MinSlopeATR,c.Breakout.BufferATR,c.ChopFilter.MinEfficiency,c.ChopFilter.Hysteresis,c.DonchianBreakout.BufferATR_Exit,c.Exit.TrailingATR})if(!double.IsFinite(x)||x<0)throw new InvalidDataException("Invalid normalized threshold");
  foreach(double x in new[]{c.ADXTrend.EntryBiasThreshold,c.ADXTrend.ExitBiasThreshold,c.ADXTrend.MinADX})if(!double.IsFinite(x)||Math.Abs(x)>100)throw new InvalidDataException("Invalid ADX threshold");
  foreach(double x in new[]{c.TSITrend.EntryThreshold,c.TSITrend.ExitThreshold})if(!double.IsFinite(x)||Math.Abs(x)>100)throw new InvalidDataException("Invalid TSI threshold");
  if(c.ADXTrend.MinADX<0)throw new InvalidDataException("Invalid ADX strength");
  if(c.ChopFilter.Hysteresis>c.ChopFilter.MinEfficiency||c.ChopFilter.MinEfficiency>1||c.Exit.TrailingATR<=0)throw new InvalidDataException("Invalid normalized threshold");return c;
 }
}
public sealed class StudyColMarketTrend2:StudyColBase {
 readonly MarketTrend2Options options;
 protected override string? CheckpointSchema=>"mt2-v7";
 protected override int CheckpointPriceHistoryLimit=>options.Lookback+maxNumStudies;
 protected override bool CheckpointPricesFromHistory=>true;
 public StudyColMarketTrend2(StudyCollectionContext c):base(c){collectionTag="MT2";options=MarketTrend2Options.Parse(c.Parameters,c.Interval.IntervalLen);maxNumPrices=options.Lookback+100;priceList=new CPriceList(maxNumPrices);}
 protected override void InitializeStudies(){studyList=[new Trend2Study(options,Context.Parameters.GetRawText())];}
 public override int GetMaxLen()=>options.Lookback;
}
public readonly record struct Trend2Bar(double Open,double High,double Low,double Close);
public sealed class Trend2State:BaseParams {
 public List<double> Inputs=new(),Mas=new(),Highs=new(),Lows=new(),Closes=new(),ExitHighs=new(),ExitLows=new();
 public double MaSum,AtrSum,Atr,PreviousClose,EntryAtr,Extreme,Stop,Slope,Efficiency,SmoothedEfficiency;
 public int AtrCount,Side,Reason;public bool HasPrevious,SlopeReady,EfficiencyReady,EfficiencyInitialized,EfficiencyPass;public Trend2Bar? Pending;
 public override BaseParams Clone(){var s=(Trend2State)MemberwiseClone();s.Price=new(Price);s.Inputs=new(Inputs);s.Mas=new(Mas);s.Highs=new(Highs);s.Lows=new(Lows);s.Closes=new(Closes);s.ExitHighs=new(ExitHighs);s.ExitLows=new(ExitLows);s.Pending=Pending;return s;}
 public double AdxHigh,AdxLow,AdxClose,AdxTR,PlusDM,MinusDM,PlusDI,MinusDI,Bias,Adx,DxSum;
 public int DmCount,DxCount,AdxEntryCount,AdxExitCount;public bool AdxPrevious,DiReady,AdxReady;
 public int DonEntryCount,DonExitCount;public double DonUpper,DonLower,DonExitUpper,DonExitLower;public bool DonReady,DonExitReady;
 public double ProfitEntry,ProfitPeak;public int ProfitCount;
 public bool ProtectProfit(double close,MarketTrend2Options c){
  var pp=c.ProfitProtectionTrend;if(!pp.EnableExit||EntryAtr<=0)return false;
  double progress=c.Side*(close-ProfitEntry)/EntryAtr;ProfitPeak=Math.Max(ProfitPeak,progress);
  double tolerance=1e-12*Math.Max(1,Math.Max(Math.Abs(progress),Math.Max(ProfitPeak,pp.ActivationATR)));
  bool retraced=ProfitPeak+tolerance>=pp.ActivationATR&&progress<=ProfitPeak*(1-pp.GivebackFraction)+tolerance;
  ProfitCount=retraced?Math.Min(ProfitCount+1,pp.ConfirmationBars_Exit):0;return ProfitCount>=pp.ConfirmationBars_Exit;
 }
 public double FailureEntry,FailureBoundary,FailureProgress;public int FailureAge,FailureCount;public bool FailureArmed;
 public bool EarlyFailure(double close,double high,double low,MarketTrend2Options c){
  var ef=c.EarlyBreakoutFailureTrend;if(!ef.EnableExit||!FailureArmed||EntryAtr<=0)return false;
  ++FailureAge;FailureProgress=Math.Max(FailureProgress,c.Side*((c.Side>0?high:low)-FailureEntry)/EntryAtr);
  bool failed=FailureAge<=ef.MaxBarsAfterEntry&&FailureProgress<ef.MaxFavorableProgressATR&&c.Side*(close-FailureBoundary)<=-ef.BreakoutBufferATR*EntryAtr;
  FailureCount=failed?Math.Min(FailureCount+1,ef.ConfirmationBars_Exit):0;return FailureCount>=ef.ConfirmationBars_Exit;
 }
 public double TsiPreviousClose,TsiLongSum,TsiLongAbsSum,TsiLongMom,TsiLongAbs,TsiShortSum,TsiShortAbsSum,TsiShortMom,TsiShortAbs,Tsi;
 public int TsiLongCount,TsiShortCount,TsiEntryCount,TsiExitCount;public bool TsiHasPrevious,TsiReady;
 public void UpdateTsiGate(MarketTrend2Options c){
  var t=c.TSITrend;bool entry=TsiReady&&c.Side*(Tsi-t.EntryThreshold)>=0;
  TsiEntryCount=entry?Math.Min(TsiEntryCount+1,t.ConfirmationBars_Entry):0;
  bool exit=Side!=0&&TsiReady&&c.Side*(Tsi-t.ExitThreshold)<=0;
  TsiExitCount=exit?Math.Min(TsiExitCount+1,t.ConfirmationBars_Exit):0;
 }
 public void UpdateTsi(double close,MarketTrend2Options c){
  var t=c.TSITrend;
  if(TsiHasPrevious){
   double change=close-TsiPreviousClose,absolute=Math.Abs(change);
   if(TsiLongCount<t.LongLength){TsiLongSum+=change;TsiLongAbsSum+=absolute;if(++TsiLongCount==t.LongLength){TsiLongMom=TsiLongSum/t.LongLength;TsiLongAbs=TsiLongAbsSum/t.LongLength;}}
   else{double alpha=2.0/(t.LongLength+1);TsiLongMom+=alpha*(change-TsiLongMom);TsiLongAbs+=alpha*(absolute-TsiLongAbs);}
   if(TsiLongCount>=t.LongLength){
    if(TsiShortCount<t.ShortLength){TsiShortSum+=TsiLongMom;TsiShortAbsSum+=TsiLongAbs;if(++TsiShortCount==t.ShortLength){TsiShortMom=TsiShortSum/t.ShortLength;TsiShortAbs=TsiShortAbsSum/t.ShortLength;TsiReady=true;}}
    else{double alpha=2.0/(t.ShortLength+1);TsiShortMom+=alpha*(TsiLongMom-TsiShortMom);TsiShortAbs+=alpha*(TsiLongAbs-TsiShortAbs);}
    if(TsiReady)Tsi=TsiShortAbs>0?Math.Clamp(100*(TsiShortMom/TsiShortAbs),-100.0,100.0):0;
   }
  }
  TsiPreviousClose=close;TsiHasPrevious=true;UpdateTsiGate(c);
 }
 public void UpdateDonchian(double close,MarketTrend2Options c){
  var d=c.DonchianBreakout;DonReady=Highs.Count==c.Breakout.Length;DonExitReady=ExitHighs.Count==d.Length_Exit;
  if(DonReady){DonUpper=Highs.Max();DonLower=Lows.Min();}if(DonExitReady){DonExitUpper=ExitHighs.Max();DonExitLower=ExitLows.Min();}
  bool entry=DonReady&&AtrCount>=c.ATRLength&&c.Side*(close-(c.Side>0?DonUpper:DonLower))>c.Breakout.BufferATR*Atr;
  DonEntryCount=entry?Math.Min(DonEntryCount+1,d.ConfirmationBars_Entry):0;
  bool exit=Side!=0&&DonExitReady&&AtrCount>=c.ATRLength&&c.Side*(close-(c.Side>0?DonExitLower:DonExitUpper)) < -d.BufferATR_Exit*Atr;
  DonExitCount=exit?Math.Min(DonExitCount+1,d.ConfirmationBars_Exit):0;
 }
 public void UpdateAdx(double high,double low,double close,MarketTrend2Options c){
  var a=c.ADXTrend;bool hadDI=DiReady;double oldBias=Bias;
  if(AdxPrevious){
   double up=high-AdxHigh,down=AdxLow-low;
   double tr=Math.Max(high-low,Math.Max(Math.Abs(high-AdxClose),Math.Abs(low-AdxClose)));
   double p=up>down&&up>0?up:0,m=down>up&&down>0?down:0;
   if(DmCount<a.Length){AdxTR+=tr;PlusDM+=p;MinusDM+=m;++DmCount;}
   else{AdxTR=AdxTR-AdxTR/a.Length+tr;PlusDM=PlusDM-PlusDM/a.Length+p;MinusDM=MinusDM-MinusDM/a.Length+m;}
   if(DmCount>=a.Length){
    DiReady=true;PlusDI=AdxTR>0?100*(PlusDM/AdxTR):0;MinusDI=AdxTR>0?100*(MinusDM/AdxTR):0;Bias=PlusDI-MinusDI;
    double dx=PlusDI+MinusDI>0?100*Math.Abs(Bias)/(PlusDI+MinusDI):0;
    if(DxCount<a.Smoothing){DxSum+=dx;if(++DxCount==a.Smoothing){Adx=DxSum/a.Smoothing;AdxReady=true;}}
    else Adx=(Adx*(a.Smoothing-1)+dx)/a.Smoothing;
   }
  }
  AdxHigh=high;AdxLow=low;AdxClose=close;AdxPrevious=true;
  bool entry=AdxReady&&c.Side*(Bias-a.EntryBiasThreshold)>=0&&Adx>=a.MinADX&&(!a.RequireEntryAdxBiasChange||(hadDI&&c.Side*(Bias-oldBias)>0));
  AdxEntryCount=entry?Math.Min(AdxEntryCount+1,a.ConfirmationBars_Entry):0;
  bool exit=Side!=0&&DiReady&&c.Side*(Bias-a.ExitBiasThreshold)<=0;
  AdxExitCount=exit?Math.Min(AdxExitCount+1,a.ConfirmationBars_Exit):0;
 }
 public void UpdateEfficiencyGate(MarketTrend2Options c){
  if(!EfficiencyReady){EfficiencyPass=false;EfficiencyInitialized=false;return;}
  if(!EfficiencyInitialized || c.ChopFilter.Smoothing==1){SmoothedEfficiency=Efficiency;EfficiencyInitialized=true;}
  else SmoothedEfficiency+=2.0/(c.ChopFilter.Smoothing+1)*(Efficiency-SmoothedEfficiency);
  EfficiencyPass=SmoothedEfficiency>=(EfficiencyPass?c.ChopFilter.MinEfficiency-c.ChopFilter.Hysteresis:c.ChopFilter.MinEfficiency);
 }
 public void Advance(Trend2Bar b,MarketTrend2Options c){
  double close=(double)b.Close,high=(double)b.High,low=(double)b.Low;
  UpdateAdx(high,low,close,c);
  UpdateTsi(close,c);
  double tr=high-low;if(HasPrevious)tr=Math.Max(tr,Math.Max(Math.Abs(high-PreviousClose),Math.Abs(low-PreviousClose)));PreviousClose=close;HasPrevious=true;
  if(AtrCount<c.ATRLength){AtrSum+=tr;if(++AtrCount==c.ATRLength)Atr=AtrSum/c.ATRLength;}else Atr=(Atr*(c.ATRLength-1)+tr)/c.ATRLength;
  Inputs.Add(close);MaSum+=close;if(Inputs.Count>c.Trend.MALength){MaSum-=Inputs[0];Inputs.RemoveAt(0);}SlopeReady=false;
  if(Inputs.Count==c.Trend.MALength){double ma=MaSum/c.Trend.MALength;if(Mas.Count==c.Trend.SlopeLookback&&AtrCount>=c.ATRLength&&Atr>0){Slope=(ma-Mas[0])/(c.Trend.SlopeLookback*Atr);SlopeReady=true;}Mas.Add(ma);if(Mas.Count>c.Trend.SlopeLookback)Mas.RemoveAt(0);}
  Closes.Add(close);if(Closes.Count>c.ChopFilter.Length+1)Closes.RemoveAt(0);EfficiencyReady=Closes.Count==c.ChopFilter.Length+1;Efficiency=0;
  if(EfficiencyReady){double path=0;for(int i=1;i<Closes.Count;i++)path+=Math.Abs(Closes[i]-Closes[i-1]);if(path>0)Efficiency=Math.Abs(close-Closes[0])/path;}
  UpdateEfficiencyGate(c);
  UpdateDonchian(close,c);
  Reason=0;
  if(Side!=0){
   bool hit=c.Side>0?low<=Stop:high>=Stop;
   bool profitExit=ProtectProfit(close,c);
   if(profitExit){Side=0;Reason=8;}
   else if(EarlyFailure(close,high,low,c)){Side=0;Reason=7;}
   else if(c.ADXTrend.EnableExit&&AdxExitCount>=c.ADXTrend.ConfirmationBars_Exit){Side=0;Reason=4;}
   else if(c.DonchianBreakout.EnableExit&&DonExitCount>=c.DonchianBreakout.ConfirmationBars_Exit){Side=0;Reason=5;}
   else if(c.TSITrend.EnableExit&&TsiExitCount>=c.TSITrend.ConfirmationBars_Exit){Side=0;Reason=6;}
   else if(hit||(c.Exit.ExitOnTrendReversal&&SlopeReady&&c.Side*Slope<=0)){Side=0;Reason=hit?2:3;}
   else{Extreme=c.Side>0?Math.Max(Extreme,high):Math.Min(Extreme,low);double distance=c.Exit.TrailingATR*(c.Exit.FreezeATRAtEntry?EntryAtr:Atr);double next=Extreme-c.Side*distance;Stop=c.Side>0?Math.Max(Stop,next):Math.Min(Stop,next);}
  }else if((!c.TSITrend.EnableEntry||TsiEntryCount>=c.TSITrend.ConfirmationBars_Entry)&&(!c.ADXTrend.EnableEntry||AdxEntryCount>=c.ADXTrend.ConfirmationBars_Entry)&&SlopeReady&&c.Side*Slope>c.Trend.MinSlopeATR&&(!c.DonchianBreakout.EnableEntry||DonEntryCount>=c.DonchianBreakout.ConfirmationBars_Entry)&&(!c.ChopFilter.Enabled||(EfficiencyReady&&EfficiencyPass))){
   ProfitEntry=close;ProfitPeak=0;ProfitCount=0;
   FailureEntry=close;FailureBoundary=c.Side>0?DonUpper:DonLower;FailureProgress=0;FailureAge=0;FailureCount=0;FailureArmed=DonReady&&c.DonchianBreakout.EnableEntry;
   Side=c.Side;EntryAtr=Atr;Extreme=close;Stop=close-c.Side*c.Exit.TrailingATR*EntryAtr;Reason=1;
  }
  ExitHighs.Add(high);ExitLows.Add(low);if(ExitHighs.Count>c.DonchianBreakout.Length_Exit){ExitHighs.RemoveAt(0);ExitLows.RemoveAt(0);}
  Highs.Add(high);Lows.Add(low);if(Highs.Count>c.Breakout.Length){Highs.RemoveAt(0);Lows.RemoveAt(0);}
 }
}
internal sealed class Trend2Study(MarketTrend2Options options,string configuration):BaseStudy {
 protected override string CheckpointConfiguration=>configuration;
 public override BaseParams GetParams()=>new Trend2State();
 public override string Tag(string? name=null)=>"MT2_"+(name??"SIDE");
 public override void Calc(CircularBuffer<BarStudy> bars,CPriceList prices){
  var b=bars.Items[0]!;var s=(Trend2State)paramHist.Items[0]!;var p=b.Price;
  if(p.High<p.Low||p.High<p.Open||p.High<p.Close||p.Low>p.Open||p.Low>p.Close)throw new InvalidDataException("Invalid OHLC");
  if(s.Pending!=null)s.Advance(s.Pending.Value,options);s.Pending=new((double)p.Open,(double)p.High,(double)p.Low,(double)p.Close);
  b["MT2_ADX"]=s.AdxReady?s.Adx:null;b["MT2_ADXBIAS"]=s.DiReady?s.Bias:null;b["MT2_PLUSDI"]=s.DiReady?s.PlusDI:null;b["MT2_MINUSDI"]=s.DiReady?s.MinusDI:null;
  b["MT2_DONCHIAN_UPPER"]=s.DonReady?s.DonUpper:null;b["MT2_DONCHIAN_LOWER"]=s.DonReady?s.DonLower:null;b["MT2_DONCHIAN_EXIT_UPPER"]=s.DonExitReady?s.DonExitUpper:null;b["MT2_DONCHIAN_EXIT_LOWER"]=s.DonExitReady?s.DonExitLower:null;
  b["MT2_TSI"]=s.TsiReady?s.Tsi:null;b["MT2_TSI_ENTRY_PASS"]=s.TsiEntryCount>=options.TSITrend.ConfirmationBars_Entry?1:0;b["MT2_TSI_EXIT_PASS"]=s.TsiExitCount>=options.TSITrend.ConfirmationBars_Exit?1:0;
  b["MT2_SIDE"]=s.Side;b["MT2_SIGNAL"]=s.Side;b["MT2_ATR"]=s.AtrCount>=options.ATRLength?s.Atr:null;b["MT2_SLOPEATR"]=s.SlopeReady?s.Slope:null;b["MT2_EFFICIENCY"]=s.EfficiencyReady?s.Efficiency:null;b["MT2_EFFICIENCY_SMOOTHED"]=s.EfficiencyReady?s.SmoothedEfficiency:null;b["MT2_EFFICIENCY_PASS"]=s.EfficiencyPass?1:0;b["MT2_STOP"]=s.Side!=0?s.Stop:null;b["MT2_REASON"]=s.Reason;
 }
}
