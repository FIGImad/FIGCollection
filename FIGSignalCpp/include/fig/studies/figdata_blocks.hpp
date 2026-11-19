#pragma once
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>

namespace fig::figdata {
struct Block { uint64_t first, offset; uint32_t rows, bytes, encoding, reserved; };
static_assert(sizeof(Block)==32);
inline std::pair<uint32_t,std::vector<char>> encode_block(const std::vector<char>& raw, unsigned stride, bool floating, bool valid) {
    if (!valid) return {5,{}};
    auto word = [&](size_t i) { uint64_t bits=0; std::memcpy(&bits,raw.data()+i*stride,stride); return bits; };
    auto varint = [](auto& target,uint64_t v) {
        while (v>=128) { target.push_back(static_cast<char>((v&127)|128)); v>>=7; }
        target.push_back(static_cast<char>(v));
    };
    const size_t count=raw.size()/stride;
    std::vector<char> runs, differences(raw.begin(),raw.begin()+stride), integers;
    bool integral=true;
    for(size_t i=0;i<count;) {
        const auto bits=word(i);
        size_t end=i+1;
        while(end<count && word(end)==bits) ++end;
        if(i==0 && end==count) return {1,std::move(differences)};
        varint(runs,end-i);
        runs.insert(runs.end(),raw.data()+i*stride,raw.data()+(i+1)*stride);
        i=end;
    }
    for(size_t i=0;i<count;++i) {
        const auto bits=word(i);
        if(i) varint(differences,bits^word(i-1));
        if(!integral) continue;
        auto value=std::bit_cast<int64_t>(bits);
        if(floating) {
            auto number=std::bit_cast<double>(bits);
            if(!std::isfinite(number) || number < -0x1p63 || number >= 0x1p63) { integral=false; continue; }
            value=static_cast<int64_t>(number);
            if(std::bit_cast<uint64_t>(static_cast<double>(value))!=bits) { integral=false; continue; }
        }
        varint(integers,(static_cast<uint64_t>(value)<<1)^static_cast<uint64_t>(value>>63));
    }
    size_t best=raw.size(); uint32_t encoding=0;
    if(runs.size()<best) { best=runs.size(); encoding=2; }
    if(differences.size()<best) { best=differences.size(); encoding=3; }
    if(integral && integers.size()<best) return {4,std::move(integers)};
    if(encoding==2) return {2,std::move(runs)};
    if(encoding==3) return {3,std::move(differences)};
    return {0,raw};
}
}
