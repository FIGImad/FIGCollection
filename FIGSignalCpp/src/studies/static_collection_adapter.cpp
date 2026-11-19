#include "fig/studies/static_collection_api.hpp"
#include <cstring>

extern "C" const fig::CollectionPluginApi* __cdecl FIGGetCollectionPlugin() noexcept;
namespace
{
using namespace fig;
struct Registration
{
    StudyRegistry registry;
    std::vector<std::string> names;
    Registration()
    {
        FIGGetCollectionPlugin()->register_collections(registry);
        names = registry.types();
    }
};
struct Instance
{
    std::unique_ptr<StudyCollection> collection;
    StreamingStudyCollection* stream;
    StudyBar row;
    explicit Instance(std::unique_ptr<StudyCollection> c)
        : collection(std::move(c)), stream(dynamic_cast<StreamingStudyCollection*>(collection.get()))
    {
        if (!collection)
            throw std::runtime_error("Plugin returned a null collection");
    }
};
template <class Action> auto guarded(PluginError* error, Action action) noexcept -> decltype(action())
{
    try
    {
        return action();
    }
    catch (const std::out_of_range& e)
    {
        error->kind = 1;
        strncpy_s(error->message, e.what(), _TRUNCATE);
    }
    catch (const std::invalid_argument& e)
    {
        error->kind = 2;
        strncpy_s(error->message, e.what(), _TRUNCATE);
    }
    catch (const std::exception& e)
    {
        error->kind = 3;
        strncpy_s(error->message, e.what(), _TRUNCATE);
    }
    catch (...)
    {
        error->kind = 3;
        strcpy_s(error->message, "Unknown collection DLL exception");
    }
    return {};
}
} // namespace
extern "C" __declspec(dllexport) const fig::StaticCollectionApi* __cdecl FIGGetStaticCollectionPlugin() noexcept
{
    using namespace fig;
    static const StaticCollectionApi api{
        2,
        sizeof(StaticCollectionApi),
        _MSC_FULL_VER,
        _ITERATOR_DEBUG_LEVEL,
        FIGGetCollectionPlugin()->name,
        [](PluginError* e) noexcept -> void* { return guarded(e, [] { return new Registration; }); },
        [](void* r) noexcept { delete static_cast<Registration*>(r); },
        [](void* r, size_t i) noexcept -> const char*
        {
            auto& names = static_cast<Registration*>(r)->names;
            return i < names.size() ? names[i].c_str() : nullptr;
        },
        [](void* r, const StudyCollectionConfig* cfg, const Ticker* t, const Interval* i, PluginError* e) noexcept
            -> void*
        {
            return guarded(e,
                           [&] { return new Instance(static_cast<Registration*>(r)->registry.create(*cfg, *t, *i)); });
        },
        [](void* h) noexcept { delete static_cast<Instance*>(h); },
        [](void* h) noexcept { return static_cast<Instance*>(h)->collection->type(); },
        [](void* h) noexcept { return static_cast<Instance*>(h)->collection->maximum_lookback(); },
        [](void* h, const PriceBar* b, PluginError* e) noexcept -> const StudyBar*
        {
            return guarded(e,
                           [&]() -> const StudyBar*
                           {
                               auto& s = *static_cast<Instance*>(h);
                               if (s.stream)
                                   return &s.stream->process_view(*b);
                               s.row = s.collection->process(*b);
                               return &s.row;
                           });
        },
        [](PluginError* e) noexcept
        {
            return guarded(e,
                           []
                           {
                               auto test = FIGGetCollectionPlugin()->self_test;
                               if (!test)
                                   throw std::runtime_error("Collection DLL does not provide self-tests");
                               test();
                               return true;
                           });
        }};
    return &api;
}
