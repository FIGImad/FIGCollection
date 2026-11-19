#pragma once
#include "fig/studies/collection_plugin.hpp"

namespace fig
{
// Same-toolset Release ABI. Inputs and result rows are borrowed read-only.
// Handles, factories, result containers and exceptions stay in their creating DLL.
struct PluginError
{
    int kind;
    char message[2048];
};
struct StaticCollectionApi
{
    uint32_t version, size, compiler, iterator_debug;
    const char* name;
    void* (*open)(PluginError*) noexcept;
    void (*close)(void*) noexcept;
    const char* (*type_at)(void*, size_t) noexcept;
    void* (*create)(void*, const StudyCollectionConfig*, const Ticker*, const Interval*, PluginError*) noexcept;
    void (*destroy)(void*) noexcept;
    std::string_view (*type)(void*) noexcept;
    size_t (*lookback)(void*) noexcept;
    const StudyBar* (*process)(void*, const PriceBar*, PluginError*) noexcept;
    bool (*test)(PluginError*) noexcept;
};
using GetStaticCollectionApi = const StaticCollectionApi*(__cdecl*)() noexcept;
} // namespace fig
