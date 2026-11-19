#pragma once
#include <bit>
#include <cstdint>
#include <cstring>
#include <span>
#include <stdexcept>
#include <vector>

namespace figcharts::binary {
#pragma pack(push, 1)
struct Block {
    uint64_t first, offset;
    uint32_t rows, bytes, encoding, reserved;
};
#pragma pack(pop)
static_assert(sizeof(Block) == 32);
inline constexpr uint32_t blockRows = 4096;

inline void decodeBlock(uint32_t encoding, std::span<const uint8_t> input,
    uint32_t rows, uint32_t type, std::vector<uint8_t>& output) {
    auto fail = [] { throw std::runtime_error("Invalid FIGDATA: malformed v3 block"); };
    if (!rows || rows > blockRows || type < 1 || type > 5) fail();
    const size_t stride = type <= 2 ? 8 : 4;
    if (input.size() > rows * stride) fail();
    output.assign(rows * stride, 0);
    size_t pos = 0;
    auto word = [&]() {
        if (input.size() - pos < stride) fail();
        uint64_t value = 0; std::memcpy(&value, input.data() + pos, stride); pos += stride;
        return value;
    };
    auto varint = [&]() {
        uint64_t value = 0;
        for (unsigned shift = 0; shift <= 63; shift += 7) {
            if (pos == input.size()) fail();
            auto b = input[pos++];
            if (shift == 63 && b > 1) fail();
            value |= uint64_t(b & 127) << shift;
            if (!(b & 128)) { if (shift && b == 0) fail(); return value; }
        }
        fail(); return uint64_t{};
    };
    auto store = [&](size_t i, uint64_t value) {
        if (stride == 4 && value > UINT32_MAX) fail();
        std::memcpy(output.data() + i * stride, &value, stride);
    };
    switch (encoding) {
    case 0:
        if (input.size() != output.size()) fail();
        std::memcpy(output.data(), input.data(), output.size()); pos = input.size(); break;
    case 1: {
        auto value = word(); for (size_t i = 0; i < rows; ++i) store(i, value); break;
    }
    case 2:
        for (size_t i = 0; i < rows;) {
            auto count = varint();
            if (!count || count > rows - i) fail();
            auto value = word();
            for (uint64_t j = 0; j < count; ++j) store(i++, value);
        }
        break;
    case 3: {
        auto value = word(); store(0, value);
        for (size_t i = 1; i < rows; ++i) { value ^= varint(); store(i, value); }
        break;
    }
    case 4:
        for (size_t i = 0; i < rows; ++i) {
            auto encoded = varint();
            auto bits = (encoded >> 1) ^ (uint64_t(0) - (encoded & 1));
            if (type == 2) {
                double value = static_cast<double>(std::bit_cast<int64_t>(bits));
                bits = std::bit_cast<uint64_t>(value);
            }
            store(i, bits);
        }
        break;
    case 5: break; // Validity must mark the entire block missing (checked by reader).
    default: fail();
    }
    if (pos != input.size()) fail();
}
}
