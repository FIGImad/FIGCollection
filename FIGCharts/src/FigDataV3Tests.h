#pragma once
#include "FigDataTests.h"
#include <chrono>

namespace figcharts {
inline void testFigDataV3() {
    using namespace binary;
    auto expect = [](bool ok) { if (!ok) throw std::runtime_error("FIGDATA v3 self-test failed"); };
    std::vector<uint8_t> decoded;
    auto decode = [&](uint32_t codec, std::vector<uint8_t> bytes, uint32_t count, uint32_t type = 2) {
        decodeBlock(codec, bytes, count, type, decoded);
    };
    auto value = [&](size_t i) { uint64_t bits; std::memcpy(&bits, decoded.data() + i * 8, 8); return bits; };
    std::vector<uint8_t> one(8); double d = -0.0; std::memcpy(one.data(), &d, 8);
    decode(1, one, 3); expect(value(0) == 0x8000000000000000ULL && value(2) == value(0));
    auto runs = one; runs.insert(runs.begin(), 3); decode(2, runs, 3); expect(value(2) == value(0));
    auto xorBytes = one; xorBytes.push_back(1); xorBytes.push_back(2); decode(3, xorBytes, 3);
    expect(value(1) == 0x8000000000000001ULL && value(2) == 0x8000000000000003ULL);
    decode(4, {1,0,2}, 3); expect(std::bit_cast<double>(value(0)) == -1 && std::bit_cast<double>(value(2)) == 1);
    decode(5, {}, 3); expect(value(0) == 0 && value(2) == 0);
    auto rejectCodec = [&](uint32_t codec, std::vector<uint8_t> bytes, uint32_t count, uint32_t type = 2) {
        bool rejected = false; try { decode(codec, bytes, count, type); } catch (const std::runtime_error&) { rejected = true; } expect(rejected);
    };
    rejectCodec(99, {}, 3); rejectCodec(0, {0}, 3); rejectCodec(1, {0}, 3);
    rejectCodec(2, {0}, 3); auto overrun = runs; overrun[0] = 4; rejectCodec(2, overrun, 3);
    rejectCodec(3, one, 3); rejectCodec(4, std::vector<uint8_t>(10, 255), 1);
    rejectCodec(4, {128,0}, 1); rejectCodec(5, {0}, 3); rejectCodec(5, {}, 4097);
    decode(0, one, 1); expect(value(0) == 0x8000000000000000ULL);
    rejectCodec(4, {128}, 1); // Truncated continuation.
    rejectCodec(4, {0,0}, 1); // Trailing value.
    rejectCodec(4, {1}, 1, 3); // Negative uint32.
    rejectCodec(4, {128,128,128,128,32}, 2, 4); // UINT32_MAX + 1.
    auto wideXor = std::vector<uint8_t>{0,0,0,0,128,128,128,128,16};
    rejectCodec(3, wideXor, 3, 5);
    auto overflow = std::vector<uint8_t>(9, 128); overflow.push_back(2);
    rejectCodec(4, overflow, 2, 1);
    overflow.back() = 0; rejectCodec(4, overflow, 2, 1);
    auto extremes = std::vector<uint8_t>(9, 255); extremes.push_back(1); extremes.push_back(0);
    decode(4, extremes, 2, 1); expect(value(0) == 0x8000000000000000ULL && value(1) == 0);
    rejectCodec(1, one, 0); rejectCodec(0, one, 1, 6);

    auto path = std::filesystem::temp_directory_path() / ("FIGCharts-v3-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".figdata");
    struct Cleanup { std::filesystem::path p; ~Cleanup() { std::error_code ec; std::filesystem::remove(p, ec); } } cleanup{path};
    Header h{}; std::memcpy(h.magic, "FIGDATA\0", 8); h.version = 3; h.headerBytes = h.descriptorBytes = 128;
    h.rows = 3; h.columns = 6; h.firstTimestamp = 100; h.lastTimestamp = 220;
    std::vector<uint8_t> bytes(128);
    auto append = [&](const void* data, size_t length) { auto p = static_cast<const uint8_t*>(data); bytes.insert(bytes.end(), p, p + length); };
    std::vector<Column> columns(6); std::vector<Block> blocks;
    int64_t times[]{100,160,220}; double price = 100;
    for (size_t i = 0; i < 6; ++i) {
        columns[i].type = i == 0 ? 1 : 2; columns[i].role = i < 5 ? uint32_t(i + 1) : 7;
        Block b{0,bytes.size(),3,i == 0 ? 24u : i == 5 ? 3u : 8u,i == 0 ? 0u : i == 5 ? 4u : 1u,0};
        if (i == 0) append(times, 24); else if (i == 5) { uint8_t v[]{1,0,2}; append(v,3); } else append(&price,8);
        blocks.push_back(b);
    }
    h.columnsOffset = bytes.size(); bytes.resize(bytes.size() + columns.size() * 128);
    for (size_t i = 0; i < columns.size(); ++i) { columns[i].dataOffset = bytes.size(); columns[i].dataBytes = 32; append(&blocks[i],32); }
    h.stringsOffset = bytes.size();
    const char* names[]{"RawTime","Open","High","Low","Close","Test"};
    for (size_t i = 0; i < columns.size(); ++i) { columns[i].nameOffset = bytes.size() - h.stringsOffset; columns[i].nameBytes = uint32_t(std::strlen(names[i])); append(names[i],columns[i].nameBytes); }
    h.stringsBytes = bytes.size() - h.stringsOffset; h.fileBytes = bytes.size();
    std::memcpy(bytes.data(), &h,128); std::memcpy(bytes.data()+h.columnsOffset,columns.data(),columns.size()*128);
    const auto original = bytes;
    auto write = [&] { std::ofstream out(path,std::ios::binary); out.write(reinterpret_cast<const char*>(bytes.data()),bytes.size()); };
    write(); auto result = CsvData::load(path); expect(result.time.size() == 3 && result.studies[0].values[0] == -1 && result.studies[0].values[2] == 1);
    auto reject = [&] { write(); bool rejected=false; try { (void)CsvData::load(path); } catch(const std::runtime_error&) { rejected=true; } expect(rejected); bytes=original; };
    auto patch32 = [&](size_t offset,uint32_t v) { std::memcpy(bytes.data()+offset,&v,4); };
    auto patch64 = [&](size_t offset,uint64_t v) { std::memcpy(bytes.data()+offset,&v,8); };
    patch32(8,4); reject(); bytes[0]=0; reject();
    patch32(size_t(columns[5].dataOffset)+24,99); reject();
    patch32(size_t(columns[5].dataOffset)+16,4097); reject();
    patch64(size_t(columns[5].dataOffset),1); reject();
    patch64(size_t(columns[5].dataOffset)+8,UINT64_MAX); reject();
    patch32(size_t(columns[5].dataOffset)+20,25); reject();
    patch32(size_t(columns[5].dataOffset)+28,1); reject();
    // Nonplotted columns still require a fully validated index.
    patch32(size_t(h.columnsOffset)+5*128+28,8);
    patch64(size_t(columns[5].dataOffset),1); reject();
    patch64(size_t(h.columnsOffset)+5*128+40,31); reject();
    patch32(size_t(columns[5].dataOffset)+16,2); reject();
    patch32(size_t(columns[5].dataOffset)+24,5); patch32(size_t(columns[5].dataOffset)+20,0); patch64(size_t(columns[5].dataOffset)+8,0); reject();
    bytes.pop_back(); reject();
}

// Headless cross-language validation: reports include load times, but comparison
// itself is outside the timings. This uses the real production chart reader.
inline void compareFigData(const std::filesystem::path& first, const std::filesystem::path& second, const std::filesystem::path& report) {
    std::ofstream log(report);
    if (!log) throw std::runtime_error("Cannot open FIGDATA comparison report");
    try {
        auto start = std::chrono::steady_clock::now(); auto a = CsvData::load(first);
        auto middle = std::chrono::steady_clock::now(); auto b = CsvData::load(second);
        auto end = std::chrono::steady_clock::now();
        auto same = [](const std::vector<double>& x,const std::vector<double>& y) {
            return x.size() == y.size() && (x.empty() || std::memcmp(x.data(),y.data(),x.size()*sizeof(double)) == 0);
        };
        if (!same(a.time,b.time)||!same(a.open,b.open)||!same(a.high,b.high)||!same(a.low,b.low)||!same(a.close,b.close)||!same(a.volume,b.volume)||a.studies.size()!=b.studies.size()) throw std::runtime_error("Price/schema mismatch");
        for (const auto& x:a.studies) {
            auto it=std::find_if(b.studies.begin(),b.studies.end(),[&](const auto& y){return x.name==y.name;});
            if (it==b.studies.end()||!same(x.values,it->values)||bool(x.structured)!=bool(it->structured)) throw std::runtime_error("Study mismatch: "+x.name);
            if (x.structured) {
                auto& p=*x.structured;auto& q=*it->structured;
                if(p.codes!=q.codes||p.validity!=q.validity||p.dictionary.size()!=q.dictionary.size())throw std::runtime_error("Dictionary mismatch: "+x.name);
                for(size_t i=0;i<p.dictionary.size();++i)if(p.dictionary[i].raw!=q.dictionary[i].raw)throw std::runtime_error("JSON mismatch: "+x.name);
            }
        }
        log<<"PASS: "<<a.time.size()<<" rows, "<<a.studies.size()<<" studies; prices/numeric bits and structured JSON match.\n"
           <<"First load ms: "<<std::chrono::duration<double,std::milli>(middle-start).count()<<"\nSecond load ms: "<<std::chrono::duration<double,std::milli>(end-middle).count()<<"\n";
        log.flush();
        if (!log) throw std::runtime_error("Cannot write FIGDATA comparison report");
    } catch(const std::exception& e) { log<<"FAIL: "<<e.what()<<"\n";throw; }
}
}
