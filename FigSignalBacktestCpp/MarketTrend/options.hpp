#pragma once
#include "numeric.hpp"
#include <regex>
#include <winrt/Windows.Data.Json.h>
#include <winrt/Windows.Foundation.Collections.h>
namespace mt
{
using namespace winrt::Windows::Data::Json;
using Obj = JsonObject;
inline JsonValueType kind(IJsonValue v)
{
    return v ? v.ValueType() : JsonValueType::Null;
}
inline IJsonValue field(Obj o, const char* k)
{
    for (auto p : o)
        if (!_wcsicmp(p.Key().c_str(), winrt::to_hstring(k).c_str()))
            return p.Value();
    return nullptr;
}
inline std::string val(IJsonValue v)
{
    return winrt::to_string(v.GetString());
}
inline std::string str(Obj o, const char* k, std::string fallback)
{
    auto v = field(o, k);
    return kind(v) == JsonValueType::Null ? fallback : val(v);
}
inline D dec(Obj o, const char* k, D d)
{
    auto v = field(o, k);
    return kind(v) == JsonValueType::Null ? d : D::parse(val(v));
}
inline int integer(Obj o, const char* k, int d)
{
    auto v = field(o, k);
    if (!v)
        return d;
    auto s = val(v);
    int result;
    auto end = s.data() + s.size();
    auto parsed = std::from_chars(s.data(), end, result);
    if (parsed.ec != std::errc{} || parsed.ptr != end)
        throw std::invalid_argument(k);
    return result;
}
inline int positive(Obj o, const char* k, int d)
{
    int n = integer(o, k, d);
    if (n < 1)
        throw std::invalid_argument(k);
    return n;
}
inline bool flag(Obj o, const char* k, bool d)
{
    auto v = field(o, k);
    return v ? v.GetBoolean() : d;
}
inline std::vector<Obj> objects(IJsonValue v)
{
    std::vector<Obj> a;
    if (kind(v) == JsonValueType::Array)
        for (auto e : v.GetArray())
            a.push_back(e.GetObject());
    else if (kind(v) == JsonValueType::Object)
        a.push_back(v.GetObject());
    return a;
}
inline int entryConfirmation(Obj p, int fallback)
{
    return field(p, "ConfirmationBars_Entry") ? positive(p, "ConfirmationBars_Entry", fallback)
                                             : positive(p, "ConfirmationBars", fallback);
}
struct ComponentSwitch {
    bool entry{}, exit{};
    int exitBars{1}, exitCount{};
    bool confirmedExit(bool condition) {
        exitCount = condition ? std::min(exitCount, exitBars - 1) + 1 : 0;
        return exit && exitCount == exitBars;
    }
    bool enabled() const { return entry || exit; }
    bool applies(bool holding) const { return holding ? exit : entry; }
};
inline ComponentSwitch componentSwitch(Obj group, const char* name)
{
    auto component = field(group, name);
    if (!component) return {};
    auto p = component.GetObject();
    bool legacy = flag(p, "Enable", false);
    return {flag(p, "EnableEntry", legacy), flag(p, "EnableExit", legacy), positive(p, "ConfirmationBars_Exit", 1)};
}
inline bool groupEnabled(Obj group)
{
    if (field(group, "RefLineTrend")) return true;
    for (auto name : {"BBTrend", "DonchianBreakout", "PriceTrend", "ADXTrend", "RSITrend", "TSITrend", "SlopeTrend", "ATRTrailingTrend", "SpikeTrend", "ProfitGivebackTrend", "ExtensionReboundTrend", "BBTraversalExitTrend", "PriceLossBrakeTrend"})
        if (componentSwitch(group, name).enabled()) return true;
    return false;
}
inline Obj parse(std::string_view s)
{
    // Preserve decimal scale in JSON scores, including configured weights such as 1.0.
    std::string json;
    for (size_t i = 0; i < s.size();)
    {
        size_t start = i;
        char c = s[i++];
        if (c == '"')
        {
            while (i < s.size())
            {
                char t = s[i++];
                if (t == '\\' && i < s.size())
                    ++i;
                else if (t == '"')
                    break;
            }
        }
        else if (c == '/' && i < s.size() && s[i] == '/')
        {
            i = s.find('\n', i);
            if (i == s.npos)
                i = s.size();
            json += ' ';
            continue;
        }
        else if (c == '/' && i < s.size() && s[i] == '*')
        {
            auto end = s.find("*/", i + 1);
            if (end == s.npos)
                throw std::invalid_argument("Invalid JSON comment");
            i = end + 2;
            json += ' ';
            continue;
        }
        else if (c == '-' || (c >= '0' && c <= '9'))
        {
            while (i < s.size() && std::string_view("0123456789+-.eE").find(s[i]) != s.npos)
                ++i;
            json += '\"';
            json += s.substr(start, i - start);
            json += '\"';
            continue;
        }
        json += s.substr(start, i - start);
    }
    Obj o;
    if (!Obj::TryParse(winrt::to_hstring(json), o))
        throw std::invalid_argument("Invalid MarketTrend JSON");
    return o;
}
inline int interval(Obj o, const char* k, int fallback, int source)
{
    auto v = field(o, k);
    if (v && kind(v) == JsonValueType::Null)
        return 0;
    int seconds = fallback;
    if (v)
    {
        std::smatch m;
        auto s = val(v);
        static const std::regex rx(R"(^\s*(\d+)\s*(m|min|mins|minutes?|h|hours?|d|days?)\s*$)", std::regex::icase);
        if (!std::regex_match(s, m, rx))
            throw std::invalid_argument("Invalid trend interval: " + s);
        char unit = static_cast<char>(std::tolower(m[2].str()[0]));
        auto n = std::stoll(m[1]);
        auto mult = unit == 'd' ? 86400 : unit == 'h' ? 3600 : 60;
        if (n <= 0 || n > INT_MAX / mult)
            throw std::invalid_argument("Invalid trend interval");
        seconds = int(n) * mult;
    }
    if (seconds && (source <= 0 || seconds % source))
        throw std::invalid_argument("Trend interval must be a multiple of source interval");
    return seconds;
}
} // namespace mt
