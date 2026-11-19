#pragma once
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <cstdint>
namespace figcharts {
// Retain original tokens: numbers must not lose signs, exponent notation or precision.
struct JsonValue {
    char kind=0;
    std::string raw, text;
    std::vector<std::string> keys;
    std::vector<JsonValue> children;
    const JsonValue* get(const std::string& key) const {
        for(size_t i=0;i<keys.size();++i)if(keys[i]==key)return &children[i];return nullptr;
    }
};
inline void validateUtf8(const std::string& s) {
    for(size_t i=0;i<s.size();) {
        uint32_t c=static_cast<unsigned char>(s[i++]);if(c<128)continue;
        int n;uint32_t minimum;
        if(c>=0xc2&&c<=0xdf){n=1;c&=31;minimum=128;}
        else if(c>=0xe0&&c<=0xef){n=2;c&=15;minimum=2048;}
        else if(c>=0xf0&&c<=0xf4){n=3;c&=7;minimum=65536;}else throw std::runtime_error("Invalid UTF-8");
        while(n--){if(i==s.size())throw std::runtime_error("Truncated UTF-8");auto b=static_cast<unsigned char>(s[i++]);if((b&192)!=128)throw std::runtime_error("Invalid UTF-8 continuation");c=(c<<6)|(b&63);}
        if(c<minimum||c>0x10ffff||(c>=0xd800&&c<=0xdfff))throw std::runtime_error("Invalid UTF-8 scalar");
    }
}
class JsonParser {
    const std::string& s;size_t p=0;
    [[noreturn]] void bad(){throw std::runtime_error("Invalid JSON dictionary entry");}
    void ws(){while(p<s.size()&&(s[p]==' '||s[p]=='\r'||s[p]=='\n'||s[p]=='\t'))++p;}
    bool take(char c){if(p<s.size()&&s[p]==c){++p;return true;}return false;}
    uint32_t hex(){uint32_t v=0;for(int i=0;i<4;++i){if(p==s.size())bad();char c=s[p++];int d=c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:c>='A'&&c<='F'?c-'A'+10:-1;if(d<0)bad();v=v*16+d;}return v;}
    void utf(std::string& out,uint32_t c){if(c<128)out+=char(c);else if(c<2048){out+=char(192|(c>>6));out+=char(128|(c&63));}else if(c<65536){out+=char(224|(c>>12));out+=char(128|((c>>6)&63));out+=char(128|(c&63));}else{out+=char(240|(c>>18));out+=char(128|((c>>12)&63));out+=char(128|((c>>6)&63));out+=char(128|(c&63));}}
    std::string string(){if(!take('"'))bad();std::string out;while(p<s.size()){unsigned char c=s[p++];if(c=='"')return out;if(c<32)bad();if(c!='\\'){out+=char(c);continue;}if(p==s.size())bad();char e=s[p++];switch(e){case '"':case '\\':case '/':out+=e;break;case 'b':out+='\b';break;case 'f':out+='\f';break;case 'n':out+='\n';break;case 'r':out+='\r';break;case 't':out+='\t';break;case 'u':{auto v=hex();if(v>=0xd800&&v<=0xdbff){if(!take('\\')||!take('u'))bad();auto low=hex();if(low<0xdc00||low>0xdfff)bad();v=65536+((v-0xd800)<<10)+low-0xdc00;}else if(v>=0xdc00&&v<=0xdfff)bad();utf(out,v);break;}default:bad();}}bad();}
    JsonValue value(int depth){if(depth>128)bad();ws();size_t begin=p;if(p==s.size())bad();JsonValue v;v.kind=s[p];
        if(v.kind=='{'||v.kind=='['){++p;ws();char close=v.kind=='{'?'}':']';if(!take(close)){do{ws();if(v.kind=='{'){v.keys.push_back(string());ws();if(!take(':'))bad();}v.children.push_back(value(depth+1));ws();if(take(close)){v.raw=s.substr(begin,p-begin);return v;}}while(take(','));bad();}}
        else if(v.kind=='"')v.text=string();
        else if(v.kind=='t'||v.kind=='f'||v.kind=='n'){std::string literal=v.kind=='t'?"true":v.kind=='f'?"false":"null";if(s.compare(p,literal.size(),literal))bad();p+=literal.size();}
        else {v.kind='0';take('-');if(!take('0')){if(p==s.size()||s[p]<'1'||s[p]>'9')bad();while(p<s.size()&&s[p]>='0'&&s[p]<='9')++p;}auto digits=[&]{size_t start=p;while(p<s.size()&&s[p]>='0'&&s[p]<='9')++p;if(p==start)bad();};if(take('.'))digits();if(take('e')||take('E')){if(!take('+'))take('-');digits();}}
        v.raw=s.substr(begin,p-begin);return v;
    }
public:
    explicit JsonParser(const std::string& input):s(input){}
    JsonValue parse(){validateUtf8(s);auto v=value(0);ws();if(p!=s.size()||(v.kind!='{'&&v.kind!='['))bad();return v;}
};
// Direction comes from Side, never from a trigger identifier. Inspect the token
// without converting to floating point (including tiny exponents and signed zero).
inline std::string triggerDirection(const JsonValue* side){
    if(!side || side->kind!='0')return "Unknown";
    bool nonzero=false;for(char c:side->raw){if(c=='e'||c=='E')break;if(c>='1'&&c<='9')nonzero=true;}
    return !nonzero?"NEUTRAL":side->raw.front()=='-'?"SHORT":"LONG";
}
inline std::string jsonProperty(const JsonValue& object,const std::string& key){
    auto v=object.get(key);return v?(v->kind=='"'?v->text:v->raw):"--";
}
inline std::string triggerSummary(const JsonValue& value){
    auto selected=value.get("Selected");std::string result;
    if(!selected || selected->kind=='n')result="No selected trigger";
    else result="Selected Trigger: "+jsonProperty(*selected,"TriggerValue")+" | Side: "+jsonProperty(*selected,"Side")+" ("+triggerDirection(selected->get("Side"))+") | BasicTrigger: "+jsonProperty(*selected,"BasicTrigger");
    result+="\r\nPositionSide: "+jsonProperty(value,"PositionSide")+" ("+triggerDirection(value.get("PositionSide"))+")";
    auto evaluated=value.get("CandidatesEvaluated"),items=value.get("Candidates");
    if(evaluated && evaluated->kind=='f')result+=" | Candidates not evaluated for this bar";
    else if(evaluated && evaluated->kind=='t')result+=items && items->children.empty()?" | Evaluated: no nonzero-side candidates":" | Candidates evaluated";
    else result+=" | Candidate evaluation status unavailable";
    return result;
}
struct StructuredStudy {
    bool legacyTrendScore=false;
    std::vector<JsonValue> dictionary;
    std::vector<uint32_t> codes;
    std::vector<uint8_t> validity;
    const JsonValue* at(size_t row) const {if(row>=codes.size()||(!validity.empty()&&!(validity[row/8]&(1u<<(row%8)))))return nullptr;return &dictionary.at(codes[row]);}
};
}


