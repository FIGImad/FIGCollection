#pragma once
#include <filesystem>
#include "StructuredStudy.h"
#include <string>
#include <vector>

namespace figcharts {
struct Series { std::string name; std::vector<double> values; std::shared_ptr<StructuredStudy> structured; std::vector<double> channelLower; };
struct CsvData {
    std::vector<double> time, open, high, low, close, volume;
    std::vector<Series> studies;
    std::string loadWarning;
    static CsvData load(const std::filesystem::path& path);
};
void updateChannels(CsvData& data, size_t first = 0);
void testCsv();
}

