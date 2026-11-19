#pragma once
#include "fig/studies/study.hpp"
#include <filesystem>

#if !defined(_MSC_VER)
#error Collection plugins require MSVC.
#endif

namespace fig
{
// This is a versioned native C++ ABI, not a portable C ABI. Rebuild the host and
// plugins together when changing this interface, study.hpp, or database/models.hpp.
#ifdef _DLL
inline constexpr std::uint32_t collection_plugin_api_version = 1;
#else
// Prevent legacy /MD hosts from registering factories across private CRT heaps.
inline constexpr std::uint32_t collection_plugin_api_version = 2;
#endif
inline constexpr char collection_plugin_entry_point[] = "FIGGetCollectionPlugin";
struct CollectionPluginApi
{
    std::uint32_t api_version{collection_plugin_api_version};
    std::uint32_t structure_size{sizeof(CollectionPluginApi)};
    std::uint32_t compiler_version{_MSC_FULL_VER};
    std::uint32_t iterator_debug_level{_ITERATOR_DEBUG_LEVEL};
    const char* name{};
    void (*register_collections)(StudyRegistry&){};
    void (*self_test)(){}; // Optional. Must throw on failure.
};
using GetCollectionPlugin = const CollectionPluginApi*(__cdecl*)() noexcept;

// An empty path selects FIGStudyCollection.ADX.dll beside the executable.
// Explicit relative paths are relative to the current working directory.
class CollectionPlugin final
{
  public:
    explicit CollectionPlugin(const std::filesystem::path& path = {});
    [[nodiscard]] const std::filesystem::path& path() const noexcept;
    [[nodiscard]] std::string_view name() const noexcept;
    // Registration is atomic. Factories and instances retain the loaded module,
    // even after this object or the original registry has been destroyed.
    void register_collections(StudyRegistry& registry) const;
    void self_test() const;
    // Optional export for plugins publishing structured JSON study columns.
    bool is_json_column(const std::string& collection, const std::string& column) const noexcept;

  private:
    struct Module;
    std::shared_ptr<Module> module_;
};
void collection_plugin_self_test();
} // namespace fig
