#pragma once
#include "fig/infrastructure/protected_data.hpp"
#include <algorithm>
#include <cctype>
#include <map>
#include <stdexcept>

namespace fig {
inline std::string odbc_from_sqlclient(const std::string& configured) {
    // Driver/DSN strings may be supplied directly by native callers.
    auto lower=[](std::string text) {
        std::transform(text.begin(),text.end(),text.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
        return text;
    };
    auto input=configured;
    if(input.find('=')==std::string::npos || (input.find(';')==std::string::npos && lower(input).find("data source=")==std::string::npos &&
       !lower(input).starts_with("dsn=") && !lower(input).starts_with("server="))) input=unprotect(configured);
    auto trim=[](std::string_view v) {
        auto n=v.find_first_not_of(" \t\r\n");
        return n==v.npos ? std::string{} : std::string(v.substr(n,v.find_last_not_of(" \t\r\n")-n+1));
    };
    if(lower(trim(input)).starts_with("dsn=") || lower(trim(input)).starts_with("driver=")) return input;
    static const std::map<std::string,std::string> aliases{
        {"data source","SERVER"},{"server","SERVER"},{"initial catalog","DATABASE"},{"database","DATABASE"},
        {"user id","UID"},{"uid","UID"},{"password","PWD"},{"pwd","PWD"},{"integrated security","Trusted_Connection"},
        {"trusted_connection","Trusted_Connection"},{"trustservercertificate","TrustServerCertificate"},
        {"trust server certificate","TrustServerCertificate"},{"encrypt","Encrypt"},{"application name","APP"},
        {"multipleactiveresultsets","MARS_Connection"},{"multiple active result sets","MARS_Connection"}};
    std::string result="DRIVER={ODBC Driver 18 for SQL Server};";
    for(size_t i=0;i<input.size();) {
        if(input[i]==';' || std::isspace(static_cast<unsigned char>(input[i]))) {++i;continue;}
        auto eq=input.find('=',i);
        if(eq==input.npos) throw std::invalid_argument("Invalid SQL connection setting");
        auto key=lower(trim(std::string_view(input).substr(i,eq-i)));
        i=eq+1; while(i<input.size() && std::isspace(static_cast<unsigned char>(input[i]))) ++i;
        std::string value;
        if(i<input.size() && (input[i]=='\'' || input[i]=='"')) {
            char quote=input[i++]; bool closed=false;
            while(i<input.size()) {
                char c=input[i++];
                if(c==quote) {
                    if(i==input.size() || input[i]!=quote) {closed=true;break;}
                    ++i;
                }
                value+=c;
            }
            while(i<input.size() && std::isspace(static_cast<unsigned char>(input[i]))) ++i;
            if(!closed || (i<input.size() && input[i]!=';')) throw std::invalid_argument("Invalid quoted SQL connection setting");
        } else {
            auto end=input.find(';',i);
            value=trim(std::string_view(input).substr(i,end-i));
            i=end==input.npos?input.size():end;
        }
        // SqlClient uses this flag when exposing ConnectionString after opening.
        // The native client never returns its connection string.
        if(key=="persist security info" || key=="persistsecurityinfo") continue;
        auto found=aliases.find(key);
        if(found==aliases.end()) throw std::invalid_argument("Unsupported SQL connection option: "+key);
        auto& name=found->second;
        if(name=="Trusted_Connection" || name=="Encrypt" || name=="TrustServerCertificate" || name=="MARS_Connection") {
            auto boolean=lower(value);
            if(boolean=="true" || boolean=="sspi") value="yes";
            if(boolean=="false") value="no";
        }
        result+=name+"={";
        for(char c:value) {result+=c;if(c=='}') result+=c;}
        result+="};";
    }
    return result;
}
}
