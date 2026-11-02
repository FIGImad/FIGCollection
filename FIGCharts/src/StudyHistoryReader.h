#pragma once
// SQL row contract for FIGMarketLive's consolidated StudyHistory storage.
// C++20 / Windows. Decode the complete raw varbinary(max) column; no override merge.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <type_traits>
#include "CsvData.h"
#include "StudyValueCodec.h"

namespace figcharts {
// In-memory representation only. Never reinterpret_cast SQL blobs to this struct.
struct StudyHistoryBar {
    std::int32_t studyColId{};
    std::int64_t rawTime{}; // UTC Unix seconds (not milliseconds or .NET ticks).
    double open{}, high{}, low{}, close{}; // SQL decimals converted for charting.
    std::int32_t volume{};
    StudyValues studies; // All values, including Study_L2 outputs.
};

inline StudyValues readStudyHistoryValues(const std::vector<unsigned char>& sqlStudies) {
    return decodeFIGS(sqlStudies);
}
} // namespace figcharts
