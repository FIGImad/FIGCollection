#pragma once
#include "fig/database/models.hpp"
#include <functional>
#include <memory>
#include <span>
#include <string_view>
#include <unordered_map>

namespace fig
{
class StudyCollection
{
  public:
    virtual ~StudyCollection() = default;
    [[nodiscard]] virtual std::string_view type() const noexcept = 0;
    [[nodiscard]] virtual std::size_t maximum_lookback() const noexcept = 0;
    [[nodiscard]] virtual StudyBar process(const PriceBar& bar) = 0;
    std::vector<StudyBar> replay(std::span<const PriceBar> prices);
};
// Optional streaming interface. The row is owned by the collection and remains
// valid until the next process call. Existing plugin vtables are unchanged.
class StreamingStudyCollection
{
  public:
    virtual ~StreamingStudyCollection() = default;
    virtual const StudyBar& process_view(const PriceBar& bar) = 0;
};
class StudyRegistry final
{
  public:
    using Factory =
        std::function<std::unique_ptr<StudyCollection>(const StudyCollectionConfig&, const Ticker&, const Interval&)>;
    void add(std::string type, Factory factory);
    [[nodiscard]] std::unique_ptr<StudyCollection> create(const StudyCollectionConfig&,
                                                          const Ticker&,
                                                          const Interval&) const;
    [[nodiscard]] std::vector<std::string> types() const;

  private:
    friend class CollectionPlugin;
    std::unordered_map<std::string, Factory> factories_;
};
// Startup/backfill helpers. Live processing owns the stateful class from studies/*.hpp.
[[nodiscard]] std::vector<std::optional<Decimal>> simple_moving_average(std::span<const Decimal>, std::size_t);
[[nodiscard]] std::vector<std::optional<Decimal>> weighted_moving_average(std::span<const Decimal>, std::size_t);
[[nodiscard]] std::vector<std::optional<Decimal>> rate_of_change(std::span<const Decimal>, std::size_t);
} // namespace fig
