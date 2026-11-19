#include "fig/studies/collection_plugin.hpp"
#include "fig/studies/static_collection_api.hpp"
#include <Windows.h>
#include <cstring>
#include <stdexcept>

namespace fig
{
namespace
{
std::filesystem::path default_plugin_path()
{
    std::wstring buffer(32768, L'\0');
    const auto length = GetModuleFileNameW(nullptr, buffer.data(), static_cast<DWORD>(buffer.size()));
    if (!length || length >= buffer.size())
        throw std::runtime_error("Cannot locate the executable for the default collection DLL");
    buffer.resize(length);
    return std::filesystem::path(buffer).parent_path() / L"FIGStudyCollection.ADX.dll";
}

// Copy exceptions into host-owned objects while the DLL is still loaded. In
// particular, a failed registration must not retain a DLL-defined exception.
template <typename Action> decltype(auto) invoke_plugin(Action&& action)
{
    try
    {
        return action();
    }
    catch (const std::out_of_range& error)
    {
        throw std::out_of_range(error.what());
    }
    catch (const std::invalid_argument& error)
    {
        throw std::invalid_argument(error.what());
    }
    catch (const std::exception& error)
    {
        throw std::runtime_error(error.what());
    }
    catch (...)
    {
        throw std::runtime_error("Collection DLL threw an unknown exception");
    }
}

[[noreturn]] void throw_plugin_error(const PluginError& error)
{
    if (error.kind == 1) throw std::out_of_range(error.message);
    if (error.kind == 2) throw std::invalid_argument(error.message);
    throw std::runtime_error(error.message);
}

class StaticCollection final : public StudyCollection, public StreamingStudyCollection
{
    std::shared_ptr<void> module_;
    const StaticCollectionApi& api_;
    void* instance_;
  public:
    StaticCollection(std::shared_ptr<void> module, const StaticCollectionApi& api, void* registry,
                     const StudyCollectionConfig& cfg, const Ticker& ticker, const Interval& interval)
        : module_(std::move(module)), api_(api)
    {
        PluginError error;
        instance_ = api_.create(registry, &cfg, &ticker, &interval, &error);
        if (!instance_) throw_plugin_error(error);
    }
    ~StaticCollection() override { api_.destroy(instance_); }
    std::string_view type() const noexcept override { return api_.type(instance_); }
    size_t maximum_lookback() const noexcept override { return api_.lookback(instance_); }
    const StudyBar& process_view(const PriceBar& bar) override {
        PluginError error;
        const auto* row = api_.process(instance_, &bar, &error);
        if (!row) throw_plugin_error(error);
        return *row;
    }
    StudyBar process(const PriceBar& bar) override { return process_view(bar); }
};

class PinnedCollection final : public StudyCollection, public StreamingStudyCollection
{
  public:
    PinnedCollection(std::shared_ptr<void> module, std::unique_ptr<StudyCollection> instance)
        : module_(std::move(module)), instance_(std::move(instance)), stream_(dynamic_cast<StreamingStudyCollection*>(instance_.get()))
    {
        if (!instance_)
            throw std::runtime_error("Collection DLL returned a null study collection");
    }
    std::string_view type() const noexcept override
    {
        return instance_->type();
    }
    std::size_t maximum_lookback() const noexcept override
    {
        return instance_->maximum_lookback();
    }
    StudyBar process(const PriceBar& bar) override
    {
        return invoke_plugin([&] { return instance_->process(bar); });
    }

    const StudyBar& process_view(const PriceBar& bar) override
    {
        if (stream_)
            return invoke_plugin([&]() -> const StudyBar& { return stream_->process_view(bar); });
        scratch_ = process(bar);
        return scratch_;
    }

  private:
    // Reverse destruction order: destroy all DLL objects before releasing it.
    std::shared_ptr<void> module_;
    std::unique_ptr<StudyCollection> instance_;
    StreamingStudyCollection* stream_;
    StudyBar scratch_;
};
struct PinnedFactory
{
    std::shared_ptr<void> module;
    StudyRegistry::Factory factory;
    std::unique_ptr<StudyCollection> operator()(const StudyCollectionConfig& c,
                                                const Ticker& t,
                                                const Interval& i) const
    {
        auto instance = invoke_plugin([&] { return factory(c, t, i); });
        return std::make_unique<PinnedCollection>(module, std::move(instance));
    }
};
} // namespace

struct CollectionPlugin::Module
{
    std::filesystem::path path;
    HMODULE handle{};
    const CollectionPluginApi* api{};
    const StaticCollectionApi* owned{};
    bool (__cdecl* json_column)(const char*,const char*) noexcept {};
    ~Module()
    {
        if (handle)
            FreeLibrary(handle);
    }
};

CollectionPlugin::CollectionPlugin(const std::filesystem::path& path) : module_(std::make_shared<Module>())
{
    module_->path = std::filesystem::absolute(path.empty() ? default_plugin_path() : path).lexically_normal();
    // Use only the selected DLL's directory and system directories for dependencies.
    module_->handle =
        LoadLibraryExW(module_->path.c_str(), nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module_->handle)
        throw std::runtime_error("Cannot load collection DLL: " + module_->path.string() + " (Windows error " +
                                 std::to_string(GetLastError()) + ")");
    const auto json_symbol = GetProcAddress(module_->handle, "FIGIsJsonColumn");
    std::memcpy(&module_->json_column, &json_symbol, sizeof(json_symbol));
    if (auto address = GetProcAddress(module_->handle, "FIGGetStaticCollectionPlugin")) {
        GetStaticCollectionApi entry{};
        std::memcpy(&entry, &address, sizeof(entry));
        const auto* a = entry();
        if (!a || a->version != 2 || a->size != sizeof(StaticCollectionApi) ||
            a->compiler != _MSC_FULL_VER || a->iterator_debug != _ITERATOR_DEBUG_LEVEL ||
            !a->name || !*a->name || !a->open || !a->close || !a->type_at || !a->create ||
            !a->destroy || !a->type || !a->lookback || !a->process || !a->test)
            throw std::runtime_error("Incompatible static collection DLL: " + module_->path.string());
        module_->owned = a;
        return;
    }
#ifndef _DLL
    throw std::runtime_error("Rebuild this native collection with the static-runtime Release plugin adapter: " + module_->path.string());
#else
    const auto symbol = GetProcAddress(module_->handle, collection_plugin_entry_point);
    if (!symbol)
        throw std::runtime_error("Collection DLL does not export FIGGetCollectionPlugin: " + module_->path.string());
    GetCollectionPlugin entry{};
    static_assert(sizeof(entry) == sizeof(symbol));
    std::memcpy(&entry, &symbol, sizeof(entry));
    module_->api = entry();
    const auto* api = module_->api;
    if (!api || api->api_version != collection_plugin_api_version || api->structure_size != sizeof(CollectionPluginApi))
        throw std::runtime_error("Incompatible collection DLL API: " + module_->path.string());
    if (api->compiler_version != _MSC_FULL_VER || api->iterator_debug_level != _ITERATOR_DEBUG_LEVEL)
        throw std::runtime_error(
            "Collection DLL build does not match the host: " + module_->path.string() + "\nHost: _MSC_FULL_VER=" +
            std::to_string(_MSC_FULL_VER) + ", _ITERATOR_DEBUG_LEVEL=" + std::to_string(_ITERATOR_DEBUG_LEVEL) +
            "\nDLL:  _MSC_FULL_VER=" + std::to_string(api->compiler_version) +
            ", _ITERATOR_DEBUG_LEVEL=" + std::to_string(api->iterator_debug_level) +
            "\nBuild the executable and DLL with the same compiler and Debug/Release configuration."
            " For the default ADX collection, omit --collection-dll to load the DLL beside the executable.");
    if (!api->name || !*api->name || !api->register_collections)
        throw std::runtime_error("Invalid collection DLL descriptor: " + module_->path.string());
#endif
}

const std::filesystem::path& CollectionPlugin::path() const noexcept
{
    return module_->path;
}
std::string_view CollectionPlugin::name() const noexcept
{
    return module_->owned ? module_->owned->name : module_->api->name;
}
void CollectionPlugin::register_collections(StudyRegistry& registry) const
{
    if (auto* api = module_->owned) {
        PluginError error;
        void* handle = api->open(&error);
        if (!handle) throw_plugin_error(error);
        // Keep the module loaded through registry deletion, even if registration fails.
        std::shared_ptr<void> registration(handle, [module=module_, api](void* p) { api->close(p); });
        auto combined = registry;
        if (!api->type_at(handle, 0)) throw std::runtime_error("Collection DLL registered no collections");
        for (size_t i=0; const char* type=api->type_at(handle,i); ++i)
            combined.add(type, [module=module_, registration, api](const StudyCollectionConfig& cfg,
                         const Ticker& ticker, const Interval& interval) {
                return std::make_unique<StaticCollection>(module,*api,registration.get(),cfg,ticker,interval);
            });
        registry.factories_.swap(combined.factories_);
        return;
    }
    StudyRegistry provided;
    invoke_plugin([&] { module_->api->register_collections(provided); });
    if (provided.factories_.empty())
        throw std::runtime_error("Collection DLL registered no collections: " + module_->path.string());
    auto combined = registry;
    for (auto& [type, factory] : provided.factories_)
        combined.add(type, PinnedFactory{module_, std::move(factory)});
    registry.factories_.swap(combined.factories_);
}
bool CollectionPlugin::is_json_column(const std::string& collection,const std::string& column) const noexcept
{
    return module_->json_column && module_->json_column(collection.c_str(),column.c_str());
}
void CollectionPlugin::self_test() const
{
    if (module_->owned) {
        PluginError error;
        if (!module_->owned->test(&error)) throw_plugin_error(error);
        return;
    }
    if (!module_->api->self_test)
        throw std::runtime_error("Collection DLL does not provide self-tests: " + module_->path.string());
    invoke_plugin([&] { module_->api->self_test(); });
}
} // namespace fig
