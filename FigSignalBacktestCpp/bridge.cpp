#include "fig/studies/collection_plugin.hpp"
#include <climits>
#include <cmath>

#define API extern "C" __declspec(dllexport)
namespace {
struct Registry {
    fig::StudyRegistry entries;
    std::vector<std::string> names;
    explicit Registry(const wchar_t* path) {
        fig::CollectionPlugin(path).register_collections(entries);
        names = entries.types();
    }
};
struct Field { const char* key; const char* text; double number; int kind; int key_length; int text_length; };
struct Instance {
    std::unique_ptr<fig::StudyCollection> collection;
    fig::StudyBar row;
    std::vector<Field> fields;
};
// Each error is copied before the next interop call on this thread.
thread_local char error[2048];
template<class Action> int guard(Action action) noexcept {
    try { action(); return 0; }
    catch (const std::exception& ex) { strncpy_s(error, ex.what(), _TRUNCATE); }
    catch (...) { strcpy_s(error, "Unknown native plugin error"); }
    return -1;
}
}
API const char* fig_error() { return error; }
API int fig_open(const wchar_t* path, Registry** out, int* count) {
    return guard([&] {
        auto registry = std::make_unique<Registry>(path);
        *count = static_cast<int>(registry->names.size());
        *out = registry.release();
    });
}
API const char* fig_name(Registry* r, int i) { return r->names[i].c_str(); }
API void fig_close(Registry* r) { delete r; }
API int fig_create(Registry* r, const char* name, const char* json, int seconds, Instance** out, int* lookback) {
    return guard([&] {
        auto state = std::make_unique<Instance>();
        fig::Interval interval{.id = std::to_string(seconds / 60) + "M", .length_seconds = seconds};
        state->collection = r->entries.create({.interval_id = interval.id, .type = name, .parameters = json}, {}, interval);
        auto length = state->collection->maximum_lookback();
        if (length > INT_MAX) throw std::overflow_error("Collection lookback exceeds Int32");
        *lookback = static_cast<int>(length);
        *out = state.release();
    });
}
API void fig_destroy(Instance* s) { delete s; }
API int fig_process(Instance* s, const fig::PriceBar* bar, const Field** fields, int* count) {
    return guard([&] {
        s->row = s->collection->process(*bar);
        s->fields.clear();
        for (const auto& [key, value] : s->row.studies) {
            if (value && !std::isfinite(*value)) throw std::runtime_error("Nonfinite study value: " + key);
            s->fields.push_back({key.c_str(), nullptr, static_cast<double>(value.value_or(0)), value ? 1 : 0, static_cast<int>(key.size()), 0});
        }
        for (const auto& [key, text] : s->row.text_studies)
            s->fields.push_back({key.c_str(), text.c_str(), 0, 2, static_cast<int>(key.size()), static_cast<int>(text.size())});
        *fields = s->fields.data();
        *count = static_cast<int>(s->fields.size());
    });
}
static_assert(sizeof(fig::PriceBar) == 56 && sizeof(Field) == 40);
