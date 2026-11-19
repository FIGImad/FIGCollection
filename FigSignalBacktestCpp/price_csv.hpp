#pragma once
#include "fig/database/models.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <functional>
#include <stdexcept>
#include <unordered_map>

namespace fig {
inline size_t read_price_csv(const std::filesystem::path& path, const std::function<void(const PriceBar&)>& consume, int maximum)
{
    std::ifstream file(path, std::ios::binary);
    if (!file) throw std::runtime_error("Cannot open price CSV");
    std::array<char, 65536> input;
    size_t cursor = 0, end = 0;
    auto peek = [&]() -> int {
        if (cursor == end) {
            file.read(input.data(), input.size());
            if (file.bad()) throw std::runtime_error("Cannot read price CSV");
            end = static_cast<size_t>(file.gcount());
            cursor = 0;
            if (!end) return EOF;
        }
        return static_cast<unsigned char>(input[cursor]);
    };
    auto take = [&]() { int c = peek(); if (c != EOF) ++cursor; return c; };
    std::vector<std::string> fields;
    auto record = [&]() {
        fields.clear();
        std::string field;
        bool quoted = false, ended = false, any = false;
        for (;;) {
            auto ch = take();
            if (ch == EOF) {
                if (file.bad() || quoted) throw std::runtime_error("Incomplete CSV record");
                if (!any) return false;
                fields.push_back(std::move(field)); return true;
            }
            any = true;
            if (quoted) {
                if (ch == '"') {
                    if (peek() == '"') { take(); field += '"'; }
                    else { quoted = false; ended = true; }
                } else field += static_cast<char>(ch);
            } else if (ch == ',') {
                fields.push_back(std::move(field)); field.clear(); ended = false;
            } else if (ch == '\r' || ch == '\n') {
                if (ch == '\r' && peek() == '\n') take();
                if (fields.empty() && field.empty() && !ended) { any = false; continue; }
                fields.push_back(std::move(field)); return true;
            } else if (ch == '"' && !ended && field.empty()) quoted = true;
            else if (!ended) field += static_cast<char>(ch);
            else if (ch != ' ' && ch != '\t') throw std::runtime_error("Unexpected character after quoted CSV field");
        }
    };
    if (peek() == 0xef) {
        char bom[3]{};
        for (char& c : bom) c = static_cast<char>(take());
        if (std::string_view(bom,3) != "\xef\xbb\xbf") throw std::runtime_error("Invalid UTF-8 CSV BOM");
    }
    if (!record()) throw std::runtime_error("Missing CSV header");
    auto trim = [](std::string_view v) {
        auto first = v.find_first_not_of(" \t");
        return first == v.npos ? std::string_view{} : v.substr(first, v.find_last_not_of(" \t") - first + 1);
    };
    std::unordered_map<std::string,size_t> header;
    for (size_t i = 0; i < fields.size(); ++i) {
        std::string key(trim(fields[i]));
        std::ranges::transform(key,key.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});
        if (!header.emplace(key,i).second) throw std::runtime_error("Duplicate CSV column: " + key);
    }
    auto index = [&](const char* key, bool required = true) {
        auto it = header.find(key);
        if (it == header.end() && required) throw std::runtime_error(std::string("Missing CSV column: ") + key);
        return it == header.end() ? SIZE_MAX : it->second;
    };
    auto id=index("id",false), ds=index("datasetid",false), time=index("rawtime"), open=index("open"),
         high=index("high"), low=index("low"), close=index("close"), vol=index("volume");
    size_t count = 0;
    PriceBar previous{};
    while ((!maximum || count < static_cast<size_t>(maximum)) && record()) {
        if (fields.size() != header.size()) throw std::runtime_error("Wrong number of CSV fields");
        auto parse = [&](size_t i, auto fallback) {
            if (i == SIZE_MAX) return fallback;
            auto s = trim(fields[i]);
            if (s.starts_with('+')) s.remove_prefix(1);
            if (s.empty()) throw std::runtime_error("Missing CSV number");
            auto [ptr, ec] = std::from_chars(s.data(),s.data()+s.size(),fallback);
            if (ec != std::errc{} || ptr != s.data()+s.size()) throw std::runtime_error("Invalid CSV number");
            return fallback;
        };
        PriceBar p{parse(id,-1),parse(ds,0),parse(time,int64_t{}),parse(open,0.),parse(high,0.),parse(low,0.),parse(close,0.),parse(vol,int64_t{})};
        if (!std::isfinite(p.open) || !std::isfinite(p.high) || !std::isfinite(p.low) || !std::isfinite(p.close) || p.high < p.low ||
            (count && (p.raw_time <= previous.raw_time || p.data_set_id != previous.data_set_id)))
            throw std::runtime_error("Invalid OHLC, time order or dataset in CSV");
        consume(p); previous = p; ++count;
    }
    if (!count) throw std::runtime_error("Empty price CSV");
    return count;
}
}
