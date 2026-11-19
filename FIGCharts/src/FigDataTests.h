#pragma once
#include "FigDataReader.h"
#include <chrono>

namespace figcharts {
inline std::vector<std::string> triggerTestPayloads(){return {
    R"({"Type":"TriggerCandidates","SchemaVersion":1,"Selected":null,"PositionSide":0,"CandidatesEvaluated":false,"Candidates":[]})",
    R"({"Type":"TriggerCandidates","SchemaVersion":1,"Selected":{"BasicTrigger":7.86,"TriggerValue":6.374900,"Side":-6.3749},"PositionSide":0,"CandidatesEvaluated":true,"Candidates":[{"Order":3,"BasicTrigger":6.37,"TriggerValue":6.374900,"Side":6.3749},{"Order":1,"BasicTrigger":7.86,"TriggerValue":6.374900,"Side":-6.3749},{"Order":3,"BasicTrigger":7.86,"TriggerValue":6.374900,"Side":-6.3749}]})",
    R"({"Type":"TriggerCandidates","SchemaVersion":1,"Selected":{"BasicTrigger":4.65,"TriggerValue":4.6545,"Side":0},"PositionSide":-7.8649,"CandidatesEvaluated":false,"Candidates":[]})",
    R"({"Type":"TriggerCandidates","SchemaVersion":1,"Selected":null,"PositionSide":0,"CandidatesEvaluated":true,"Candidates":[]})",
    R"({"Type":"TriggerCandidates","SchemaVersion":99,"Selected":null,"Candidates":[],"Unknown":true})"
};}
inline void testFigData() {
    using namespace binary;
    auto path = std::filesystem::temp_directory_path() / ("FIGCharts-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()) + ".figdata");
    struct Cleanup { std::filesystem::path path; ~Cleanup() { std::error_code ec; std::filesystem::remove(path, ec); } } cleanup{path};
    Header h{}; std::memcpy(h.magic, "FIGDATA\0", 8); h.version = 1; h.headerBytes = h.descriptorBytes = 128;
    h.rows = 3; h.columns = 8; h.columnsOffset = 128; h.firstTimestamp = 100; h.lastTimestamp = 220;
    std::vector<Column> columns(8);
    std::vector<char> bytes(128 + columns.size() * 128);
    auto append = [&](const void* source, size_t length) { auto p = static_cast<const char*>(source); bytes.insert(bytes.end(), p, p + length); };
    const char* names[] = {"Volume", "RawTime", "Open", "High", "Low", "Close", "VariableStudyName", "Reason"};
    const uint32_t roles[] = {6, 1, 2, 3, 4, 5, 7, 7};
    const double values[][3] = {{0,0,0}, {0,0,0}, {2,3,4}, {4,5,6}, {1,2,3}, {3,4,5}, {0,7.5,8.5}};
    const uint32_t volume[]{10,20,30}, codes[]{0,0,0}; const int64_t times[]{100,160,220};
    for (size_t i = 0; i < columns.size(); ++i) {
        auto& c = columns[i]; c.role = roles[i]; c.type = i == 0 ? 3 : i == 1 ? 1 : i == 7 ? 4 : 2;
        c.dataOffset = bytes.size(); c.dataBytes = c.type <= 2 ? 24 : 12;
        if (i == 0) append(volume, 12); else if (i == 1) append(times, 24);
        else if (i == 7) append(codes, 12); else append(values[i], 24);
    }
    columns[6].validityOffset = bytes.size(); columns[6].validityBytes = 1; bytes.push_back(6);
    columns[7].dictionaryOffset = bytes.size();
    uint32_t entries = 1, length = 4; append(&entries, 4); append(&length, 4); append("exit", 4);
    columns[7].dictionaryBytes = 12;
    h.stringsOffset = bytes.size();
    for (size_t i = 0; i < columns.size(); ++i) {
        columns[i].nameOffset = bytes.size() - h.stringsOffset; columns[i].nameBytes = static_cast<uint32_t>(std::strlen(names[i])); append(names[i], columns[i].nameBytes);
    }
    h.stringsBytes = bytes.size() - h.stringsOffset; h.fileBytes = bytes.size();
    std::memcpy(bytes.data(), &h, 128); std::memcpy(bytes.data() + 128, columns.data(), columns.size() * 128);
    auto write = [&] { std::ofstream out(path, std::ios::binary); out.write(bytes.data(), bytes.size()); };
    write(); auto d = CsvData::load(path);
    if (d.time.size() != 3 || d.volume[2] != 30 || d.close[1] != 4 || d.studies.size() != 1 ||
        d.studies[0].name != "VariableStudyName" || d.studies[0].values[0] != Chart::NoValue || d.studies[0].values[2] != 8.5)
        throw std::runtime_error("FIGDATA compatibility regression");
    auto good = bytes;
    std::fill_n(bytes.begin(), 8, '\0'); write();
    auto unsignedData = CsvData::load(path);
    if (unsignedData.loadWarning.empty() || unsignedData.time != d.time || unsignedData.close != d.close)
        throw std::runtime_error("FIGDATA missing-signature recovery regression");
    bytes = good;
    auto rejects = [&] {
        write(); bool rejected = false; try { (void)CsvData::load(path); } catch (const std::exception&) { rejected = true; }
        if (!rejected) throw std::runtime_error("Malformed FIGDATA accepted"); bytes = good;
    };
    bytes.resize(bytes.size() - 1); rejects();
    std::fill_n(bytes.begin(), 8, '\0'); bytes.resize(bytes.size() - 1); rejects();
    bytes[8] = 3; rejects(); // unsupported version
    uint64_t badOffset = UINT64_MAX; std::memcpy(bytes.data() + 128 + offsetof(Column, dataOffset), &badOffset, 8); rejects();
    bytes[static_cast<size_t>(columns[6].validityOffset)] = 0; write();
    if (CsvData::load(path).studies[0].values[2] != Chart::NoValue) throw std::runtime_error("FIGDATA validity regression");
    auto fixture=[&](std::string json,std::string textName=""){
        bytes=good;auto header=h;header.version=2;auto cols=columns;auto& c=cols[7];c.type=5;c.display=3;
        c.dictionaryOffset=bytes.size();uint32_t count=1,n=static_cast<uint32_t>(json.size());append(&count,4);append(&n,4);append(json.data(),json.size());c.dictionaryBytes=bytes.size()-c.dictionaryOffset;
        c.validityOffset=bytes.size();c.validityBytes=1;bytes.push_back(6);uint32_t missing=UINT32_MAX;std::memcpy(bytes.data()+c.dataOffset,&missing,4);
        if(!textName.empty()){header.version=1;c.type=4;c.nameOffset=bytes.size()-header.stringsOffset;c.nameBytes=static_cast<uint32_t>(textName.size());append(textName.data(),textName.size());header.stringsBytes=bytes.size()-header.stringsOffset;}
        header.columnsOffset=bytes.size();append(cols.data(),cols.size()*128);header.fileBytes=bytes.size();std::memcpy(bytes.data(),&header,128);write();
    };
    fixture(R"({"Type":"TrendScore","SchemaVersion":1,"Overall":0,"TagScores":[{"Tag":"a","Direction":"LONG","Score":10},{"Tag":"b","Direction":"SHORT","Score":-2.50}],"Unknown":true})");
    auto typed=CsvData::load(path);auto study=typed.studies.back().structured;
    if(!study||study->at(0)||study->at(1)->get("Overall")->raw!="0"||study->at(2)->get("TagScores")->children[1].get("Score")->raw!="-2.50"||study->dictionary.size()!=1)throw std::runtime_error("JSON dictionary regression");
    auto typedGood=bytes;auto rejectJson=[&]{write();bool rejected=false;try{CsvData::load(path);}catch(const std::exception&){rejected=true;}if(!rejected)throw std::runtime_error("Invalid JSON fixture accepted");};
    bytes[8]=1;rejectJson();bytes=typedGood;uint32_t invalid=200;std::memcpy(bytes.data()+columns[7].dataOffset+4,&invalid,4);rejectJson();
    fixture(R"({"Type":"Future","SchemaVersion":42,"other":[null,true,-0.000]})");if(!CsvData::load(path).studies.back().structured)throw std::runtime_error("Unknown schema omitted");
    fixture("[]");if(!CsvData::load(path).studies.back().structured)throw std::runtime_error("Array omitted");
    for(const std::string malformed:std::vector<std::string>{"{","null","{\"a\":01}","[1,]","{\"a\":\"\\uD800\"}",std::string("[\"")+char(-1)+"\"]"}){fixture(malformed);rejectJson();}
    for(auto name:{"MT_TrendScore","MT_PositiveTrendScore","MT_NegativeTrendScore"}){
        fixture(R"({"Overall":0,"TagScores":[]})",name);auto legacy=CsvData::load(path);
        if(legacy.studies.size()!=2 || !legacy.studies.back().structured || !legacy.studies.back().structured->legacyTrendScore || legacy.studies.back().name!=name)throw std::runtime_error("Legacy TrendScore omitted");
    }
    fixture(R"({"Overall":0,"TagScores":[]})","OtherStudy");if(CsvData::load(path).studies.size()!=1)throw std::runtime_error("Ordinary text inferred as JSON");
    for(auto payload:{"not json",R"({"Overall":"0","TagScores":[]})",R"({"Overall":0,"TagScores":{}})"}){
        fixture(payload,"MT_TrendScore");if(CsvData::load(path).studies.size()!=1)throw std::runtime_error("Invalid legacy payload inferred as JSON");
    }
    for(auto& payload:triggerTestPayloads()){
        fixture(payload);auto decoded=CsvData::load(path).studies.back().structured;
        if(!decoded || decoded->at(0) || decoded->at(1)->raw!=payload || decoded->dictionary.size()!=1)throw std::runtime_error("TriggerCandidates transport regression");
    }
    fixture(triggerTestPayloads()[1]);auto triggers=CsvData::load(path).studies.back().structured->at(1)->get("Candidates")->children;
    if(triggers.size()!=3 || triggers[0].get("Order")->raw!="3" || triggers[1].get("Order")->raw!="1" || triggers[1].get("TriggerValue")->raw!="6.374900" || triggers[1].get("Side")->raw!=triggers[2].get("Side")->raw)throw std::runtime_error("Candidate order, duplicates or precision lost");
    fixture(triggerTestPayloads()[1],"L2_TRIGGERCANDIDATES");if(CsvData::load(path).studies.size()!=2)throw std::runtime_error("Legacy typed L2 candidates omitted");
    fixture(triggerTestPayloads()[1],"OtherCandidates");if(CsvData::load(path).studies.size()!=1)throw std::runtime_error("Unrelated text inferred as candidates");
    fixture("not JSON","L2_TRIGGERCANDIDATES");if(CsvData::load(path).studies.size()!=1)throw std::runtime_error("Invalid candidate text inferred as JSON");
}
}







