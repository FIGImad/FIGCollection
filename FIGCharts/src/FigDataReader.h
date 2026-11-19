#pragma once
#include "CsvData.h"
#include "FigDataBlockCodec.h"
#include <algorithm>
#include <chartdir.h>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <fstream>
#include <limits>
#include <set>
#include <stdexcept>

namespace figcharts::binary {
// FIGSignalCpp figdata.hpp v1 wire layout. In particular, the writer does NOT
// pad column blocks to 8 bytes. Read bytes into aligned storage, never cast them.
#pragma pack(push, 1)
struct Header {
    char magic[8]; uint32_t version, headerBytes; uint64_t rows;
    uint32_t columns, descriptorBytes;
    uint64_t columnsOffset, stringsOffset, stringsBytes, fileBytes;
    int64_t firstTimestamp, lastTimestamp;
    uint32_t intervalSeconds, flags; uint8_t reserved[40];
};
struct Column {
    uint64_t nameOffset; uint32_t nameBytes, type;
    uint64_t titleOffset; uint32_t titleBytes, role;
    uint64_t dataOffset, dataBytes, validityOffset, validityBytes, dictionaryOffset, dictionaryBytes;
    uint32_t display, colorARGB, panelGroup, flags; uint8_t reserved[32];
};
#pragma pack(pop)
static_assert(sizeof(Header) == 128 && sizeof(Column) == 128);
static_assert(std::endian::native == std::endian::little);
static_assert(sizeof(double) == 8 && std::numeric_limits<double>::is_iec559);

inline CsvData load(const std::filesystem::path& path) {
    auto fail = [](const std::string& why) { throw std::runtime_error("Invalid FIGDATA: " + why); };
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) throw std::runtime_error("Cannot open FIGDATA file.");
    const auto size = static_cast<uint64_t>(in.tellg());
    auto range = [&](uint64_t offset, uint64_t bytes) {
        if (offset > size || bytes > size - offset) fail("block extends beyond the file (incomplete export?)");
    };
    auto read = [&](uint64_t offset, void* target, uint64_t bytes) {
        range(offset, bytes); in.seekg(static_cast<std::streamoff>(offset));
        in.read(static_cast<char*>(target), static_cast<std::streamsize>(bytes));
        if (!in) fail("could not read block");
    };
    Header h{}; read(0, &h, sizeof(h));
    const bool missingSignature = std::memcmp(h.magic, "FIGDATA\0", 8) != 0;
    if ((h.version != 1 && h.version != 2 && h.version != 3) || h.headerBytes != 128 || h.descriptorBytes != 128 || h.flags) fail("unsupported version/header");
    if (h.version == 3 && missingSignature) fail("v3 finalized signature missing");
    if (h.fileBytes != size) fail("file size does not match finalized header");
    if (!h.rows || h.rows > INT32_MAX || !h.columns) fail("invalid row/column count");
    range(h.columnsOffset, uint64_t(h.columns) * sizeof(Column)); range(h.stringsOffset, h.stringsBytes);
    std::vector<Column> columns(h.columns); read(h.columnsOffset, columns.data(), columns.size() * sizeof(Column));
    std::set<std::string> names;
    std::array<bool, 7> present{};
    CsvData result;
    if (missingSignature) result.loadWarning = "FIGDATA signature missing; export may not have finished. Loaded without the signature after validating the file structure and data.";
    for (const auto& c : columns) {
        auto stringAt = [&](uint64_t offset, uint32_t length) {
            if (offset > h.stringsBytes || length > h.stringsBytes - offset || length > 1024 * 1024) fail("invalid column name/title");
            std::string s(length, '\0'); if (length) read(h.stringsOffset + offset, s.data(), length); return s;
        };
        auto name = stringAt(c.nameOffset, c.nameBytes);
        if (name.empty() || !names.insert(name).second) fail("empty or duplicate column name");
        if (c.titleBytes) (void)stringAt(c.titleOffset, c.titleBytes);
        if (c.type < 1 || c.type > (h.version >= 2 ? 5u : 4u) || c.role < 1 || c.role > 10 || c.flags) fail("unsupported column descriptor: " + name);
        const uint64_t stride = c.type <= 2 ? 8 : 4;
        if (h.version < 3 && c.dataBytes != h.rows * stride) fail("wrong data length: " + name);
        range(c.dataOffset, c.dataBytes);
        if (c.validityOffset) {
            if (c.validityBytes != (h.rows + 7) / 8) fail("wrong validity length: " + name);
            range(c.validityOffset, c.validityBytes);
        } else if (c.validityBytes) fail("validity offset missing: " + name);
        std::vector<uint8_t> validity(static_cast<size_t>(c.validityBytes));
        if (!validity.empty()) read(c.validityOffset, validity.data(), validity.size());
        std::vector<Block> blocks;
        if (h.version == 3) {
            if (!c.dataBytes || c.dataBytes % sizeof(Block) || c.dataBytes / sizeof(Block) > h.rows) fail("invalid block index: " + name);
            blocks.resize(static_cast<size_t>(c.dataBytes / sizeof(Block)));
            read(c.dataOffset, blocks.data(), c.dataBytes);
            uint64_t next = 0;
            for (const auto& b : blocks) {
                if (b.first != next || !b.rows || b.rows > blockRows || b.rows > h.rows - next || b.reserved || b.encoding > 5) fail("invalid block coverage/encoding: " + name);
                if (b.bytes > b.rows * stride) fail("oversized block: " + name);
                if (b.encoding == 0 && b.bytes != b.rows * stride) fail("wrong raw block size: " + name);
                if (b.encoding == 1 && b.bytes != stride) fail("wrong constant block size: " + name);
                if (b.encoding == 5) {
                    if (b.bytes || b.offset || validity.empty()) fail("invalid null block: " + name);
                    for (uint64_t row = next; row < next + b.rows; ++row)
                        if (validity[row / 8] & (1u << (row % 8))) fail("null block contains valid rows: " + name);
                } else { if (!b.bytes || b.offset < sizeof(Header)) fail("empty block: " + name); range(b.offset, b.bytes); }
                next += b.rows;
            }
            if (next != h.rows) fail("incomplete block coverage: " + name);
        }
        size_t cachedBlock = SIZE_MAX;
        std::vector<uint8_t> encoded, decoded;
        auto readData = [&](uint64_t first, uint64_t count, void* destination) {
            if (first > h.rows || count > h.rows - first) fail("data request outside column");
            if (h.version < 3) { read(c.dataOffset + first * stride, destination, count * stride); return; }
            auto target = static_cast<uint8_t*>(destination);
            auto it = std::upper_bound(blocks.begin(), blocks.end(), first,
                [](uint64_t row, const Block& b) { return row < b.first; });
            if (it == blocks.begin()) fail("missing block");
            --it;
            while (count) {
                const size_t index = static_cast<size_t>(it - blocks.begin());
                const auto& b = *it;
                if (index != cachedBlock) {
                    encoded.resize(b.bytes); if (b.bytes) read(b.offset, encoded.data(), b.bytes);
                    decodeBlock(b.encoding, encoded, b.rows, c.type, decoded); cachedBlock = index;
                }
                auto skip = first - b.first;
                auto take = std::min<uint64_t>(count, b.rows - skip);
                std::memcpy(target, decoded.data() + skip * stride, static_cast<size_t>(take * stride));
                target += take * stride; first += take; count -= take; ++it;
            }
        };
        if (c.type >= 4) {
            if (c.dictionaryBytes < 4) fail("text dictionary missing: " + name);
            range(c.dictionaryOffset, c.dictionaryBytes);
        }
        const bool price = c.role <= 6;
        if (price && (present[c.role] || c.type >= 4)) fail("duplicate or nonnumeric price role: " + name);
        if (price) present[c.role] = true;
        if (c.type >= 4) {
            std::vector<char> dictionary(static_cast<size_t>(c.dictionaryBytes));
            read(c.dictionaryOffset,dictionary.data(),dictionary.size());size_t pos=0;
            auto word=[&](){if(dictionary.size()-pos<4)fail("truncated dictionary: "+name);uint32_t v;std::memcpy(&v,dictionary.data()+pos,4);pos+=4;return v;};
            auto structured=std::make_shared<StructuredStudy>();auto entries=word();
            if(entries>(dictionary.size()-4)/4)fail("invalid dictionary count: "+name);
            bool legacy=c.type==4 && c.role==7 && (name=="MT_TrendScore" || name=="MT_PositiveTrendScore" || name=="MT_NegativeTrendScore");
            bool legacyTriggers=c.type==4 && c.role==7 && name=="L2_TRIGGERCANDIDATES";
            for(uint32_t i=0;i<entries;++i){auto length=word();if(length>dictionary.size()-pos)fail("invalid dictionary length: "+name);
                std::string text(dictionary.data()+pos,length);pos+=length;validateUtf8(text);
                if(c.type==5)structured->dictionary.push_back(JsonParser(text).parse());
                else if(legacyTriggers){
                    try{auto value=JsonParser(text).parse();auto type=value.get("Type"),schema=value.get("SchemaVersion"),selected=value.get("Selected"),position=value.get("PositionSide"),evaluated=value.get("CandidatesEvaluated"),items=value.get("Candidates");
                        if(value.kind!='{' || !type || type->text!="TriggerCandidates" || !schema || schema->kind!='0' || schema->raw!="1" || !selected || (selected->kind!='{' && selected->kind!='n') || !position || position->kind!='0' || !evaluated || (evaluated->kind!='t' && evaluated->kind!='f') || !items || items->kind!='[')legacyTriggers=false;
                        else structured->dictionary.push_back(std::move(value));
                    }catch(const std::runtime_error&){legacyTriggers=false;}
                }
                else if(legacy){
                    try{auto value=JsonParser(text).parse();auto overall=value.get("Overall");auto tags=value.get("TagScores");
                        if(value.kind!='{' || !overall || overall->kind!='0' || !tags || tags->kind!='[')legacy=false;
                        else structured->dictionary.push_back(std::move(value));
                    }catch(const std::runtime_error&){legacy=false;}
                }
            }
            if(pos!=dictionary.size())fail("trailing dictionary bytes: "+name);
            structured->codes.resize(static_cast<size_t>(h.rows));readData(0,h.rows,structured->codes.data());
            structured->validity = validity;
            for(size_t row=0;row<h.rows;++row)if((structured->validity.empty()||(structured->validity[row/8]&(1u<<(row%8))))&&structured->codes[row]>=entries)fail("invalid dictionary code: "+name);
            structured->legacyTrendScore=legacy;
            if((c.type==5 || legacy || legacyTriggers)&&c.role==7)result.studies.push_back({name,std::vector<double>(static_cast<size_t>(h.rows),Chart::NoValue),structured});
            continue;
        }
        // Numeric study columns only. Text, colors and metadata are not plotted.
        if (!price && (c.role != 7 || c.type == 4)) continue;
        std::vector<double>* values = nullptr;
        switch (c.role) {
        case 1: values = &result.time; break; case 2: values = &result.open; break;
        case 3: values = &result.high; break; case 4: values = &result.low; break;
        case 5: values = &result.close; break; case 6: values = &result.volume; break;
        default: result.studies.push_back({name, {}}); values = &result.studies.back().values; break;
        }
        values->resize(static_cast<size_t>(h.rows));
        std::array<char, 65536> buffer;
        for (uint64_t first = 0; first < h.rows;) {
            auto count = std::min<uint64_t>(buffer.size() / stride, h.rows - first);
            readData(first, count, buffer.data());
            for (uint64_t j = 0; j < count; ++j) {
                auto row = static_cast<size_t>(first + j);
                bool valid = validity.empty() || (validity[row / 8] & (1u << (row % 8)));
                if (!valid) {
                    if (price) fail("missing price/volume/timestamp at row " + std::to_string(row + 1));
                    (*values)[row] = Chart::NoValue; continue;
                }
                double value;
                if (c.type == 2) std::memcpy(&value, buffer.data() + j * stride, 8);
                else if (c.type == 1) { int64_t v; std::memcpy(&v, buffer.data() + j * stride, 8); value = static_cast<double>(v); }
                else { uint32_t v; std::memcpy(&v, buffer.data() + j * stride, 4); value = v; }
                if (!std::isfinite(value)) fail("nonfinite numeric value: " + name);
                (*values)[row] = value;
            }
            first += count;
        }
    }
    for (int role = 1; role <= 5; ++role) if (!present[role]) fail("required OHLC/timestamp column missing");
    if (!present[6]) result.volume.resize(static_cast<size_t>(h.rows), 0);
    for (size_t i = 0; i < result.time.size(); ++i) {
        double t = result.time[i], o = result.open[i], hi = result.high[i], lo = result.low[i], cl = result.close[i];
        if (t < 0 || t > 32503680000.0 || std::floor(t) != t || (i && t <= result.time[i - 1])) fail("timestamps must be increasing Unix seconds");
        if (lo > hi || o < lo || o > hi || cl < lo || cl > hi || result.volume[i] < 0) fail("inconsistent OHLC/volume at row " + std::to_string(i + 1));
    }
    if (result.time.front() != static_cast<double>(h.firstTimestamp) || result.time.back() != static_cast<double>(h.lastTimestamp)) fail("timestamp bounds mismatch");
    return result;
}
}



