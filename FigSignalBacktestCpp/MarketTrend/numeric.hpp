#pragma once
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <windows.h>
#include <oleauto.h>
#include <optional>
#include <stdexcept>
#include <string>
#include <windows.h>
namespace mt
{
struct D
{
    DECIMAL v{};
    D(int n = 0)
    {
        v.Lo32 = static_cast<ULONG>(std::abs(n));
        v.sign = n < 0 ? DECIMAL_NEG : 0;
    }
    static D from(double x)
    {
        D r;
        check(VarDecFromR8(x, &r.v));
        return r;
    }
    static D parse(const std::string& s)
    {
        std::wstring w(s.begin(), s.end());
        D r;
        check(VarDecFromStr(w.data(), LOCALE_INVARIANT, 0, &r.v));
        auto dot = s.find('.'), end = s.find_first_of("eE");
        int decimals = dot == s.npos ? 0 : static_cast<int>((end == s.npos ? s.size() : end) - dot - 1);
        if (end != s.npos)
            decimals -= std::stoi(s.substr(end + 1));
        while (r.v.scale < std::min(decimals, 28))
        {
            unsigned long long carry = 0;
            auto digit = [&](ULONG word)
            {
                auto product = static_cast<unsigned long long>(word) * 10 + carry;
                carry = product >> 32;
                return static_cast<ULONG>(product);
            };
            auto lo = digit(r.v.Lo32), mid = digit(r.v.Mid32), hi = digit(r.v.Hi32);
            if (carry)
                break;
            r.v.Lo32 = lo;
            r.v.Mid32 = mid;
            r.v.Hi32 = hi;
            ++r.v.scale;
        }
        return r;
    }
    static D price(double x)
    {
        // Quarter-point quotes have an exact, short decimal representation.
        double quarters = std::abs(x) * 4;
        if (quarters <= 100000000 && quarters == std::floor(quarters))
        {
            auto q = static_cast<unsigned>(quarters);
            D r;
            r.v.sign = x < 0 ? DECIMAL_NEG : 0;
            if ((q & 3) == 0) r.v.Lo32 = q / 4;
            else if ((q & 1) == 0) { r.v.Lo32 = (q / 2) * 5; r.v.scale = 1; }
            else { r.v.Lo32 = q * 25; r.v.scale = 2; }
            return r;
        }
        char b[64];
        auto r = std::to_chars(b, b + 64, x, std::chars_format::general);
        return parse({b, r.ptr});
    }
    static void check(HRESULT h)
    {
        if (FAILED(h))
            throw std::domain_error("MarketTrend decimal overflow or invalid operand");
    }
    double number() const
    {
        static const auto powers = []
        {
            std::array<double, 29> a{};
            for (int i = 0; i <= 28; ++i)
                a[i] = std::stod("1e" + std::to_string(i));
            return a;
        }();
        double n = (static_cast<double>(v.Lo64) + static_cast<double>(v.Hi32) * 0x1p64) / powers[v.scale];
        return v.sign ? -n : n;
    }
    std::string str() const
    {
        ULONG a[] = {v.Lo32, v.Mid32, v.Hi32};
        std::string s;
        do
        {
            unsigned long long rem = 0;
            for (int i = 2; i >= 0; --i)
            {
                auto n = (rem << 32) | a[i];
                a[i] = static_cast<ULONG>(n / 10);
                rem = n % 10;
            }
            s.push_back(char('0' + rem));
        } while (a[0] || a[1] || a[2]);
        while (s.size() <= v.scale)
            s += '0';
        std::reverse(s.begin(), s.end());
        if (v.scale)
            s.insert(s.size() - v.scale, ".");
        if (v.sign && (v.Lo64 || v.Hi32))
            s.insert(0, "-");
        return s;
    }
};
#define MT_OP(op, fn)                                                                                                  \
    inline D operator op(D a, D b)                                                                                     \
    {                                                                                                                  \
        D r;                                                                                                           \
        D::check(fn(&a.v, &b.v, &r.v));                                                                                \
        return r;                                                                                                      \
    }
MT_OP(+, VarDecAdd)
MT_OP(-, VarDecSub)
MT_OP(*, VarDecMul) MT_OP(/, VarDecDiv)
#undef MT_OP
    inline int cmp(D a, D b)
{
    return VarDecCmp(&a.v, &b.v) - VARCMP_EQ;
}
inline D absd(D a)
{
    a.v.sign = 0;
    return a;
}
using Opt = std::optional<D>;
} // namespace mt

