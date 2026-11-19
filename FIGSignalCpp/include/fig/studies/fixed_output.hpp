#pragma once
#include <Windows.h>
#include <filesystem>
#include <stdexcept>
#include <vector>

namespace fig {
inline void clear_fixed_output(const std::filesystem::path& directory, std::vector<std::filesystem::path> inputs) {
    namespace fs = std::filesystem;
    auto full = [](const fs::path& p) {
        auto result = fs::absolute(p).lexically_normal();
        if (!result.has_filename() && result != result.root_path()) result = result.parent_path();
        return result;
    };
    if (directory.empty()) throw std::invalid_argument("Missing fixed output directory");
    auto root = full(directory);
    if (root == root.root_path()) throw std::invalid_argument("Cannot clear a filesystem root");
    wchar_t exe[32768];
    auto len = GetModuleFileNameW(nullptr,exe,ARRAYSIZE(exe));
    if (!len || len == ARRAYSIZE(exe)) throw std::runtime_error("Cannot locate executable");
    inputs.push_back(fs::path(exe).parent_path());
    inputs.push_back(fs::current_path());
    for (auto& input : inputs) {
        if (input.empty()) continue;
        auto p=full(input);
        for (;;) {
            if (CompareStringOrdinal(p.c_str(),-1,root.c_str(),-1,TRUE)==CSTR_EQUAL)
                throw std::invalid_argument("Fixed output directory contains an input or executable");
            if (p==p.root_path()) break;
            p=p.parent_path();
        }
    }
    auto inspect=[](const fs::path& path) {
        auto attrs=GetFileAttributesW(path.c_str());
        if (attrs==INVALID_FILE_ATTRIBUTES) {
            auto error=GetLastError();
            if (error==ERROR_FILE_NOT_FOUND || error==ERROR_PATH_NOT_FOUND) return;
            throw std::runtime_error("Cannot inspect fixed output path");
        }
        if (attrs&FILE_ATTRIBUTE_REPARSE_POINT) throw std::runtime_error("Fixed output contains a reparse point");
    };
    for (auto p=root;;p=p.parent_path()) { inspect(p); if(p==p.root_path()) break; }
    if (!fs::exists(root)) return;
    if (!fs::is_directory(root)) throw std::runtime_error("Fixed output must be a directory");
    for (auto& e:fs::recursive_directory_iterator(root)) inspect(e.path());
    auto lock=root/"execution.lock";
    if (fs::exists(lock)) {
        auto h=CreateFileW(lock.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
        if (h==INVALID_HANDLE_VALUE) throw std::runtime_error("Fixed output directory is locked");
        CloseHandle(h);
    }
    for (auto& e:fs::directory_iterator(root)) fs::remove_all(e.path());
}
}
