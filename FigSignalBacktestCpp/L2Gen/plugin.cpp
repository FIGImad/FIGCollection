#include <windows.h>
#include <oleauto.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Data.Json.h>
#include "fig/studies/collection_plugin.hpp"
#include "position.hpp"
#include <cmath>
#include <deque>
#include <set>
#include <climits>

namespace fig::l2 {
using Strings = std::vector<std::string>;
struct Columns {
    std::map<std::string,size_t,std::less<>> ids;
    size_t bind(const std::string& name) {
        if(name.empty()) return SIZE_MAX;
        return ids.try_emplace(name,ids.size()).first->second;
    }
};
struct Bar {
    Columns* columns{};
    double open{},high{},low{},close{},central{},adx_bias{};
    std::vector<double> values;
    std::vector<unsigned char> present;
    std::map<std::string,std::string,std::less<>> texts;
    void reset(Columns& layout) {
        columns=&layout; values.resize(layout.ids.size(),NAN);
        present.assign(values.size(),0); texts.clear(); adx_bias=0;
    }
    double read(size_t slot,double fallback) const {
        return slot<values.size() && present[slot] && !std::isnan(values[slot]) ? values[slot] : fallback;
    }
    double get(std::string_view name) const {
        auto it=columns->ids.find(name);return it==columns->ids.end()?0:read(it->second,0);
    }
    void set(size_t slot,double value) {
        if(slot==SIZE_MAX) return;
        if(slot>=values.size()){values.resize(slot+1);present.resize(slot+1);}
        present[slot]=1;values[slot]=value;
    }
    void set(const std::string& name,double value) {set(columns->bind(name),value);}
    void json(const std::string& key,const std::string& value) {texts[key]=value;}
    StudyBar result(const PriceBar& price) {
        StudyBar row{price,{},std::move(texts)};
        for(auto& [name,i]:columns->ids) if(i<present.size() && present[i]) {
            std::optional<Decimal> value;
            if(!std::isnan(values[i])) value=values[i];
            row.studies.emplace_hint(row.studies.end(),name,value);
        }
        return row;
    }
};
struct Node {
    Strings inputNames,output;
    std::vector<size_t> input,outputSlots;
    void bind(Columns& columns) {
        for(auto& key:inputNames) input.push_back(columns.bind(key));
        for(auto& key:output) outputSlots.push_back(columns.bind(key));
    }
    Bar* current{};
    Node(Strings in,Strings out):inputNames(std::move(in)),output(std::move(out)){}
    virtual ~Node()=default;
    virtual void step(Bar&,const Bar&,const Bar&,size_t)=0;
    void out(size_t index,double value) {
        current->set(outputSlots[index],value);
    }
};
#include "indicators.inc"

double to_double(const DECIMAL& d) {
    static constexpr double powers[]{1,1e1,1e2,1e3,1e4,1e5,1e6,1e7,1e8,1e9,1e10,1e11,1e12,1e13,1e14,1e15,1e16,1e17,1e18,1e19,1e20,1e21,1e22,1e23,1e24,1e25,1e26,1e27,1e28};
    double result=(static_cast<double>(d.Lo64)+static_cast<double>(d.Hi32)*0x1p64)/powers[d.scale];
    return d.sign ? -result:result;
}

DECIMAL to_decimal(double value) {
    DECIMAL d{}; if(FAILED(VarDecFromR8(value,&d))) throw std::overflow_error("L2 decimal out of range"); return d;
}
double decimal_value(double value) { return to_double(to_decimal(value)); }

DECIMAL price_decimal(double value) {
    // Match Price.Managed: parse the shortest round-trip decimal spelling.
    char ascii[360];auto [end,error]=std::to_chars(ascii,ascii+sizeof(ascii),value,std::chars_format::general);
    if(error!=std::errc{}) throw std::invalid_argument("Cannot format price");
    wchar_t wide[360];std::copy(ascii,end,wide);wide[end-ascii]=0;
    DECIMAL d{};
    if(FAILED(VarDecFromStr(wide,LOCALE_INVARIANT,0,&d))) throw std::overflow_error("L2 price outside decimal range");
    return d;
}
void prepare_price(Bar& b,const PriceBar& p) {
    auto o=price_decimal(static_cast<double>(p.open)),h=price_decimal(static_cast<double>(p.high)),
         l=price_decimal(static_cast<double>(p.low)),c=price_decimal(static_cast<double>(p.close));
    DECIMAL sum{},next{},total{},four{},mean{};four.Lo32=4;
    if(FAILED(VarDecAdd(&o,&h,&sum)) || FAILED(VarDecAdd(&sum,&l,&next)) ||
       FAILED(VarDecAdd(&next,&c,&total)) || FAILED(VarDecDiv(&total,&four,&mean)))
        throw std::overflow_error("L2 OHLC4 outside decimal range");
    b.open=to_double(o);b.high=to_double(h);b.low=to_double(l);b.close=to_double(c);b.central=to_double(mean);
}

struct StudyExtended final : Node {
    size_t period;
    double d1,d2,xsum,den,sum{},xy{},squares{};
    std::deque<double> values;
    StudyExtended(Strings in,Strings out,size_t n,double a,double b)
        :Node(std::move(in),std::move(out)),period(n),d1(a),d2(b) {
        double len=static_cast<double>(n);
        xsum=len*(len+1)/2;
        den=len*(len*(len+1)*(2*len+1)/6)-xsum*xsum;
    }
    void step(Bar& c,const Bar&,const Bar&,size_t) override {
        double v=c.central;
        if(values.size()==period) {
            double old=values.front(); values.pop_front();
            xy+=sum+v-old*(period+1.); sum+=v-old; squares+=v*v-old*old; values.push_back(v);
        } else {
            values.push_back(v);
            if(values.size()==period) {
                for(size_t i=0;i<period;++i) {
                    double y=values[period-1-i]; sum+=y; xy+=(i+1.)*y; squares+=y*y;
                }
            }
        }
        double mean=sum/period, dev=std::sqrt(std::max(0.,squares/period-mean*mean));
        auto ma=decimal_value(mean);
        out(0,ma); out(1,den?decimal_value((sum-((period*xy-xsum*sum)/den)*xsum)/period):NAN);
        out(2,decimal_value(mean-d1*dev));out(3,decimal_value(mean+d1*dev));out(4,ma);out(5,ma);
        out(6,decimal_value(mean-d2*dev));out(7,decimal_value(mean+d2*dev));
    }
};
struct StudyLowerUpper final : Node {
    using Node::Node;
    void step(Bar& b,const Bar&,const Bar&,size_t) override {
        double lower=0x1p96,upper=-0x1p96;
        const std::string* cycle=nullptr;
        for(size_t i=0;i<input.size();++i) {
            const auto& name=inputNames[i];
            double x=b.read(input[i],NAN);
            if(x<lower){lower=x;cycle=&name;}
            if(x>upper){upper=x;cycle=&name;}
        }
        out(0,lower);out(1,upper);
        if(!output[2].empty()) {
            if(cycle) b.texts[output[2]]=cycle->substr(2);
            else out(2,NAN);
        }
    }
};
struct StudyL2ADX final : Node {
    using Node::Node;
    std::deque<std::array<double,3>> seed;
    double tr{},positive{},negative{};
    void step(Bar& b,const Bar& p,const Bar&,size_t bars) override {
        double plus=NAN,minus=NAN;
        if(bars>1) {
            double up=b.high-p.high,down=p.low-b.low;
            std::array<double,3> movement{std::max({b.high-b.low,std::abs(b.high-p.close),std::abs(b.low-p.close)}),
                up>down && up>0?up:0,down>up && down>0?down:0};
            if(bars<=51){
                seed.push_front(movement);
                if(bars==51) for(auto& v:seed){tr+=v[0];positive+=v[1];negative+=v[2];}
            } else {
                tr=tr-tr/50+movement[0];positive=positive-positive/50+movement[1];negative=negative-negative/50+movement[2];
            }
            if(tr>0){
                auto pd=to_decimal(100*(positive/tr)), nd=to_decimal(100*(negative/tr)); DECIMAL difference{};
                if(FAILED(VarDecSub(&pd,&nd,&difference))) throw std::overflow_error("L2 ADX bias");
                plus=to_double(pd);minus=to_double(nd);b.adx_bias=to_double(difference);
            }
        }
        out(1,plus);out(2,minus);
    }
};
struct StudyBaseSignal final : Node {
    using Node::Node;
    int side{};double high{},low{};
    void step(Bar& b,const Bar&,const Bar&,size_t) override {
        auto previousLow=low;
        if(!side){high=b.high;low=b.low;}
        else {auto previousHigh=high; high=std::max(high,b.high); low=high>previousHigh?b.low:std::min(low,b.low);}
        double ma=b.read(input[0],0);
        if(!side) side=b.low>ma;
        else if(b.high<ma && b.read(input[1],0)==-1 && b.low<previousLow) side=0;
        out(0,side);out(1,high);out(2,low);
    }
};
Strings cycle_range(int lower,int upper,int minPeriod,size_t lookback,int increment) {
    const auto first=static_cast<size_t>(minPeriod/increment);
    const auto last=static_cast<size_t>(minPeriod)<=lookback ? (minPeriod+(lookback-minPeriod)/increment*increment)/increment : 0;
    auto index=[&](int n){const auto i=static_cast<size_t>(n);return i>=first && i<=last ? n : 0;};
    Strings inputs;
    for(int i=index(lower);i<=index(upper);++i) inputs.push_back("MAC"+std::to_string(i));
    return inputs;
}

std::string strip_json_comments(std::string json) {
    bool quoted=false;
    for(size_t i=0;i<json.size();++i) {
        if(quoted && json[i]=='\\'){++i;continue;}
        if(json[i]=='"'){quoted=!quoted;continue;}
        if(quoted || json[i]!='/' || i+1>=json.size()) continue;
        size_t end=i;
        if(json[i+1]=='/') end=json.find_first_of("\r\n",i+2);
        else if(json[i+1]=='*'){
            end=json.find("*/",i+2);
            if(end==std::string::npos) throw std::invalid_argument("Unterminated JSON comment");
            end+=2;
        } else continue;
        if(end==std::string::npos) end=json.size();
        std::fill(json.begin()+i,json.begin()+end,' ');
        i=end-1;
    }
    return json;
}
class Collection final : public StudyCollection {
    std::set<std::string> required;
    std::vector<std::unique_ptr<Node>> nodes;
    Position position;
    size_t bars{},lookback{};
    Columns columns;
    Bar c,p,pp;
    void require(const Strings& names){required.insert(names.begin(),names.end());}
    template<class T,class... Args> void add(Strings in,Strings out,Strings reads,Args... args) {
        require(reads);
        nodes.push_back(std::make_unique<T>(std::move(in),std::move(out),args...));
    }
public:
    explicit Collection(const StudyCollectionConfig& config) {
        using winrt::Windows::Data::Json::JsonObject;
        JsonObject json;
        if(!JsonObject::TryParse(winrt::to_hstring(strip_json_comments(config.parameters)),json)) throw std::invalid_argument("Invalid L2 parameter JSON");
        auto number=[&](const wchar_t* key){for(auto pair:json) if(_wcsicmp(pair.Key().c_str(),key)==0 && pair.Value().ValueType()==winrt::Windows::Data::Json::JsonValueType::Number) return pair.Value().GetNumber(); throw std::invalid_argument("Missing or invalid L2 parameter: "+winrt::to_string(key));};
        auto integer=[&](const wchar_t* key){double v=number(key);if(v<1 || v>INT_MAX || std::trunc(v)!=v) throw std::invalid_argument("Invalid L2 period");return static_cast<int>(v);};
        int min_period=integer(L"MinPeriod"),max_period=integer(L"MaxPeriod"),inc=integer(L"PeriodInc");
        double d1=number(L"StdDev1"),d2=number(L"StdDev2");
        if(!(d1>0 && d2>0)) throw std::invalid_argument("Invalid L2 deviations");
        lookback=static_cast<size_t>(std::max(max_period,28564))+1000;
#include "layout.inc"
        for(auto& node:nodes) {
            for(auto& name:node->output) if(!required.contains(name)) name.clear();
            node->bind(columns);
        }
    }
    std::string_view type() const noexcept override {return "L2";}
    size_t maximum_lookback() const noexcept override {return lookback;}
    StudyBar process(const PriceBar& price) override {
        c.reset(columns);
        prepare_price(c,price);
        ++bars;
        for(auto& node:nodes){node->current=&c;node->step(c,bars>1?p:c,bars>2?pp:bars>1?p:c,bars);}
        position.process(c,bars>1?&p:nullptr);
        StudyBar result=c.result(price);
        std::swap(pp,p);std::swap(c,p);
        return result;
    }
};
}
extern "C" __declspec(dllexport) const fig::CollectionPluginApi* __cdecl FIGGetCollectionPlugin() noexcept {
    static const fig::CollectionPluginApi api{.name="L2Gen",.register_collections=[](fig::StudyRegistry& r){
        r.add("L2",[](const auto& c,const auto&,const auto&){return std::make_unique<fig::l2::Collection>(c);});
    },.self_test=[]{

        fig::l2::Context context{};
        if(fig::l2::basic_triggers(context,false).front()!=9.15) throw std::runtime_error("L2 default trigger");
    }};
    return &api;
}

extern "C" __declspec(dllexport) bool __cdecl FIGIsJsonColumn(const char*, const char* column) noexcept {
    return std::strcmp(column,"L2_TRIGGERCANDIDATES")==0;
}


