#include <charconv>
#include "fig/studies/backtest.hpp"
#include "fig/studies/figdata.hpp"
#include "fig/studies/fixed_output.hpp"
#include "fig/prices/price_aggregator.hpp"
#include "fig/prices/price_cache.hpp"
#include "fig/studies/collection_plugin.hpp"
#include "fig/studies/study.hpp"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <mutex>
#include <sstream>
#include <thread>

namespace fig
{
namespace
{
using namespace std::chrono;
std::int64_t date_time(const std::string& text)
{
    if (text.size() != 10 || text[4] != '-' || text[7] != '-' ||
        text.find_first_not_of("0123456789-") != std::string::npos)
        throw std::invalid_argument("Expected a UTC date in YYYY-MM-DD format");
    for (std::size_t n = 0; n < text.size(); ++n)
        if (n != 4 && n != 7 && (text[n] < '0' || text[n] > '9'))
            throw std::invalid_argument("Expected a UTC date in YYYY-MM-DD format");
    const year_month_day day{year{std::stoi(text.substr(0, 4))},
                             month{static_cast<unsigned>(std::stoi(text.substr(5, 2)))},
                             std::chrono::day{static_cast<unsigned>(std::stoi(text.substr(8, 2)))}};
    if (!day.ok())
        throw std::invalid_argument("Invalid backtest date");
    return duration_cast<seconds>(sys_days{day}.time_since_epoch()).count();
}
int month_id(std::int64_t raw)
{
    const year_month_day d{floor<days>(sys_seconds{seconds{raw}})};
    return static_cast<int>(d.year()) * 12 + static_cast<int>(static_cast<unsigned>(d.month())) - 1;
}
std::string month_text(int id)
{
    std::ostringstream out;
    out << id / 12 << '-' << std::setw(2) << std::setfill('0') << id % 12 + 1;
    return out.str();
}
std::ofstream file(const std::filesystem::path& path)
{
    std::ofstream out(path, std::ios::binary);
    if (!out)
        throw std::runtime_error("Cannot create backtest output: " + path.string());
    out.exceptions(std::ios::failbit | std::ios::badbit);
    out.imbue(std::locale::classic());
    out << std::setprecision(std::numeric_limits<Decimal>::max_digits10);
    return out;
}
std::string read(const std::filesystem::path& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
        throw std::invalid_argument("Cannot read parameters: " + path.string());
    return std::string(std::istreambuf_iterator<char>(in), {});
}
std::string csv_quoted(const std::string& value)
{
    std::string out = "\"";
    for (char c : value)
    {
        if (c == '"')
            out += '"';
        out += c;
    }
    return out + '"';
}
int signal_position(std::optional<Decimal> value, const std::string& signal)
{
    if (!value || !std::isfinite(*value))
        throw std::runtime_error("Missing/invalid position signal: " + signal + " (expected a finite number)");
    return *value > 0 ? 1 : *value < 0 ? -1 : 0;
}
struct Trade
{
    std::int64_t entry_time{}, exit_time{};
    Decimal entry{}, exit{}, gross{}, fees{};
    std::string reason;
    int quantity{}, side{};
    Decimal entry_signal{};
};
struct Month
{
    int id{};
    std::int64_t last_time{};
    Decimal start{}, equity{}, realized{}, unrealized{}, fees{}, drawdown{}, drawdown_points{};
    std::size_t trades{}, bars{};
    int position{};
};
struct Segment
{
    Decimal start{}, end{}, peak{}, drawdown{};
    std::size_t bars{}, trades{};
    void update(Decimal before, Decimal equity, std::size_t closed)
    {
        if (!bars)
            start = peak = before;
        end = equity;
        peak = std::max(peak, equity);
        if (peak > 0)
            drawdown = std::min(drawdown, 100 * (equity / peak - 1));
        ++bars;
        trades += closed;
    }
};
class Ledger
{
  public:
    explicit Ledger(const BacktestOptions& options)
        : o(options), equity(options.capital), peak(options.capital), train_end(date_time(options.train_end)),
          validation_end(date_time(options.validation_end))
    {
    }
    void process(const PriceBar& bar, std::optional<Decimal> signal, bool final = false)
    {
        const int side = signal_position(signal, o.signal);
        if (last_time && bar.raw_time <= *last_time)
            throw std::runtime_error("Backtest prices must increase");
        const Decimal before = equity;
        const int month = month_id(bar.raw_time);
        if (months.empty() || month != months.back().id)
        {
            if (!months.empty())
                for (int id = months.back().id + 1; id < month; ++id)
                    months.push_back(Month{.id = id,
                                           .last_time = *last_time,
                                           .start = equity,
                                           .equity = equity,
                                           .unrealized = unrealized,
                                           .drawdown = 100 * (equity / peak - 1),
                                           .drawdown_points = 100 * (equity - peak) / o.capital,
                                           .position = open ? position_side * position_quantity : 0});
            months.push_back(Month{.id = month, .start = equity});
        }
        auto& m = months.back();
        const auto previous_realized = realized, previous_fees = fees;
        std::size_t closed = 0;
        const auto close_position = [&](const char* reason)
        {
            const auto exit = bar.close - position_side * o.slippage_points;
            const auto gross = (exit - entry) * position_side * position_quantity * o.multiplier;
            const auto trade_fees = 2 * static_cast<Decimal>(position_quantity) * o.commission;
            realized += gross;
            fees += position_quantity * o.commission;
            trades.push_back({entry_time, bar.raw_time, entry, exit, gross, trade_fees,
                              reason, position_quantity, position_side, entry_signal});
            open = false;
            ++closed;
        };
        if (open && side != position_side)
            close_position(side == 0 ? "SIGNAL" : "REVERSAL");
        if (side != blocked_side) blocked_side = 0;
        if (!open && side != 0 && side != blocked_side)
        {
            position_quantity = o.quantity;
            if (o.quantity == 0 && o.sizing_mode == "capped-entry-notional")
            {
                const auto fill = bar.close + side * o.slippage_points;
                const auto unit_notional = std::max(bar.close, fill) * o.multiplier;
                if (!std::isfinite(bar.close) || bar.close <= 0 || !std::isfinite(fill) || fill <= 0 ||
                    !std::isfinite(unit_notional) || unit_notional <= 0)
                    throw std::runtime_error("Capped sizing requires positive finite close and fill notional");
                const auto budget = o.capital * o.quantity_pct;
                const auto sized = std::floor(budget / unit_notional);
                if (!std::isfinite(sized) || sized < 0 || sized > std::numeric_limits<int>::max())
                    throw std::runtime_error("Capped quantity is outside the supported contract range");
                position_quantity = static_cast<int>(sized);
                // Guard the cap against floating-point division rounding up at a boundary.
                while (position_quantity > 0 && position_quantity * unit_notional > budget) --position_quantity;
                if (position_quantity == 0) blocked_side = side; // Skip this signal until it changes.
            }
            else if (o.quantity == 0)
            {
                const auto hlc = (bar.high + bar.low + bar.close) / 3;
                if (!std::isfinite(hlc) || hlc <= 0)
                    throw std::runtime_error("EFS quantity sizing requires positive finite entry HLC3");
                // Same operation order and ceiling as EFS. Initial AUM stays fixed (no reinvestment).
                const auto sized = std::ceil(o.capital * o.quantity_pct / o.multiplier / hlc);
                if (!std::isfinite(sized) || sized < 1 || sized > std::numeric_limits<int>::max())
                    throw std::runtime_error("EFS calculated quantity is outside the supported contract range");
                position_quantity = static_cast<int>(sized);
            }
            if (position_quantity > 0)
            {
            position_side = side;
            entry_signal = *signal;
            entry = bar.close + position_side * o.slippage_points;
            entry_time = bar.raw_time;
            fees += position_quantity * o.commission;
            open = true;
            }
        }
        if (open && final && o.force_close)
            close_position("END_OF_DATA");
        unrealized = open ? (bar.close - entry) * position_side * position_quantity * o.multiplier : 0;
        equity = o.capital + realized + unrealized - fees;
        peak = std::max(peak, equity);
        const auto dd = 100 * (equity / peak - 1);
        const auto dd_points = 100 * (equity - peak) / o.capital;
        max_drawdown = std::min(max_drawdown, dd);
        max_drawdown_points = std::min(max_drawdown_points, dd_points);
        m.drawdown = std::min(m.drawdown, dd);
        m.drawdown_points = std::min(m.drawdown_points, dd_points);
        m.realized += realized - previous_realized;
        m.fees += fees - previous_fees;
        m.equity = equity;
        m.unrealized = unrealized;
        m.position = open ? position_side * position_quantity : 0;
        m.last_time = bar.raw_time;
        ++m.bars;
        m.trades += closed;
        segments[bar.raw_time < train_end ? 0 : bar.raw_time < validation_end ? 1 : 2].update(before, equity, closed);
        last_time = bar.raw_time;
    }
    BacktestOptions o;
    Decimal equity{}, peak{}, realized{}, unrealized{}, fees{}, max_drawdown{}, max_drawdown_points{};
    bool open{};
    Decimal entry{};
    Decimal entry_signal{};
    std::int64_t entry_time{};
    int position_side{}, blocked_side{};
    int position_quantity{};
    std::optional<std::int64_t> last_time;
    std::int64_t train_end{}, validation_end{};
    std::vector<Month> months;
    std::vector<Trade> trades;
    Segment segments[3];
};
struct Candidate
{
    std::string id, json;
};
struct Result
{
    std::string id;
    Decimal profit{}, nav{}, realized{}, unrealized{}, fees{}, dd{}, dd_points{}, win_rate{};
    std::size_t trades{};
    int position{};
    std::optional<Decimal> profit_factor;
    Segment segments[3];
};
Result save(const Candidate& candidate, const Ledger& ledger, const std::filesystem::path& dir)
{
    auto monthly = file(dir / (candidate.id + "-monthly.csv"));
    monthly << "MonthUTC,LastPriceRawTime,Bars,StartEquity,EndEquity,StartNAV,EndNAV,MonthlyNetProfit,MonthlyReturnPct,"
               "RealizedGrossProfit,UnrealizedProfit,Commissions,ClosedTrades,OpenContracts,DrawdownPctFromRunPeak,"
               "DrawdownNAVPoints\n";
    for (const auto& m : ledger.months)
    {
        monthly << month_text(m.id) << ',' << m.last_time << ',' << m.bars << ',' << m.start << ',' << m.equity << ','
                << 100 * m.start / ledger.o.capital << ',' << 100 * m.equity / ledger.o.capital << ','
                << m.equity - m.start << ',';
        if (m.start > 0)
            monthly << 100 * (m.equity / m.start - 1);
        monthly << ',' << m.realized << ',' << m.unrealized << ',' << m.fees << ',' << m.trades << ',' << m.position
                << ',' << m.drawdown << ',' << m.drawdown_points << '\n';
    }
    auto trades = file(dir / (candidate.id + "-trades.csv"));
    trades << "EntryRawTime,ExitRawTime,EntryPrice,ExitPrice,Contracts,Multiplier,GrossProfit,Commissions,NetProfit,"
              "ExitReason,Side\n";
    Decimal wins{}, losses{};
    std::size_t winning{};
    for (const auto& t : ledger.trades)
    {
        const auto net = t.gross - t.fees;
        if (net > 0)
        {
            wins += net;
            ++winning;
        }
        else
            losses -= net;
        std::ostringstream side_text;
        side_text.imbue(std::locale::classic());
        side_text << std::fixed << std::setprecision(4) << t.entry_signal;
        trades << t.entry_time << ',' << t.exit_time << ',' << t.entry << ',' << t.exit << ',' << t.quantity << ','
               << ledger.o.multiplier << ',' << t.gross << ',' << t.fees << ',' << net << ',' << t.reason << ',' << side_text.str() << '\n';
    }
    auto params = file(dir / (candidate.id + "-parameters.json"));
    params << candidate.json << '\n';
    Result r;
    r.id = candidate.id;
    r.profit = ledger.equity - ledger.o.capital;
    r.nav = 100 * ledger.equity / ledger.o.capital;
    r.realized = ledger.realized;
    r.unrealized = ledger.unrealized;
    r.fees = ledger.fees;
    r.dd = ledger.max_drawdown;
    r.dd_points = ledger.max_drawdown_points;
    r.trades = ledger.trades.size();
    r.position = ledger.open ? ledger.position_side * ledger.position_quantity : 0;
    r.win_rate = r.trades ? 100 * static_cast<Decimal>(winning) / static_cast<Decimal>(r.trades) : 0;
    if (losses > 0)
        r.profit_factor = wins / losses;
    std::copy(std::begin(ledger.segments), std::end(ledger.segments), std::begin(r.segments));
    return r;
}
void validate(const BacktestOptions& o)
{
    if (o.price_cache_mode != "off" && o.price_cache_mode != "use" && o.price_cache_mode != "refresh")
        throw std::invalid_argument("Price cache mode must be off, use, or refresh");
    if (o.price_cache_mode != "off" && (o.price_cache_directory.empty() || o.price_cache_source.empty()))
        throw std::invalid_argument("Caching requires a cache directory and source identity");
    if ((o.prices_csv.empty() && o.dataset <= 0) || o.interval_minutes < 1 || o.interval_minutes > std::numeric_limits<int>::max() / 60 ||
        o.maximum_source_rows < 0 || o.quantity < 0 || o.jobs < 1 || o.jobs > 64)
        throw std::invalid_argument("Invalid dataset/interval/maximum/quantity/jobs for backtest");
    if (!std::isfinite(o.capital) || o.capital <= 0 || !std::isfinite(o.multiplier) || o.multiplier <= 0 ||
        !std::isfinite(o.commission) || o.commission < 0 || !std::isfinite(o.slippage_points) || o.slippage_points < 0)
        throw std::invalid_argument("Invalid backtest financial settings");
    if (!std::isfinite(o.quantity_pct) || o.quantity_pct <= 0 || o.quantity_pct > 1)
        throw std::invalid_argument("Quantity percentage must be greater than 0 and at most 1");
    if (o.sizing_mode != "efs-aum-hlc3" && o.sizing_mode != "capped-entry-notional")
        throw std::invalid_argument("Sizing mode must be efs-aum-hlc3 or capped-entry-notional");
    if (o.sizing_mode == "capped-entry-notional" && o.quantity != 0)
        throw std::invalid_argument("Capped entry sizing requires quantity=0");
    const auto start = date_time(o.start_date), train = date_time(o.train_end),
               validation = date_time(o.validation_end);
    if (start >= train || train >= validation || (!o.end_date.empty() && date_time(o.end_date) <= start))
        throw std::invalid_argument("Dates must satisfy start < train-end < validation-end and end > start");
}
} // namespace

void run_backtest_batch(const MainRepository& repository, const BacktestOptions& o)
{
    validate(o);
    std::vector<std::filesystem::path> paths;
    for (const auto& entry : std::filesystem::directory_iterator(o.parameters_directory))
        if (entry.is_regular_file() && entry.path().extension() == ".json")
            paths.push_back(entry.path());
    std::sort(paths.begin(), paths.end());
    if (paths.empty())
        throw std::invalid_argument("No JSON parameter files in parameters directory");
    StudyRegistry registry;
    const CollectionPlugin plugin(o.collection_dll);
    plugin.register_collections(registry);
    if (o.collection.empty() || o.signal.empty())
        throw std::invalid_argument("Collection type and backtest signal must be nonempty");
    std::vector<Candidate> candidates;
    for (std::size_t n = 0; n < paths.size(); ++n)
    {
        std::ostringstream id;
        id << "run-" << std::setw(4) << std::setfill('0') << n + 1;
        auto json = read(paths[n]);
        (void)registry.create(StudyCollectionConfig{.type = o.collection, .parameters = json}, Ticker{}, Interval{.length_seconds = o.interval_minutes * 60});
        candidates.push_back({id.str(), std::move(json)});
    }
    // Never mix reports from different batches or overwrite an earlier optimization.
    if (o.output_directory.empty() ||
        (!o.fixed_output && std::filesystem::exists(o.output_directory) && !std::filesystem::is_empty(o.output_directory)))
        throw std::invalid_argument("Choose a new or empty backtest output directory");
    std::vector<PriceBar> bars;
    const auto end = o.end_date.empty() ? std::numeric_limits<std::int64_t>::max() : date_time(o.end_date);
    PriceAggregator aggregator(o.interval_minutes * 60);
    const auto aggregate = [&](const PriceBar& p)
    {
        if (p.raw_time >= end)
            return;
        if (o.interval_minutes == 1)
            bars.push_back(p);
        else if (const auto completed = aggregator.process(p))
            bars.push_back(*completed);
    };
    std::size_t source_count{};
    std::string cache_status = o.prices_csv.empty() ? "off" : "csv";
    std::filesystem::path used_cache;
    const auto finish_aggregation = [&]()
    {
        if (const auto tail = aggregator.finish())
            bars.push_back(*tail);
    };
    if (o.price_cache_mode == "off")
    {
        std::cout << "Reading and aggregating dataset " << o.dataset << " once..." << std::endl;
        source_count = repository.for_each_price(o.dataset, aggregate, o.maximum_source_rows);
        finish_aggregation();
    }
    else
    {
        std::filesystem::create_directories(o.price_cache_directory);
        const auto identity = std::to_string(price_cache_hash(o.price_cache_source)) + "-d" +
                              std::to_string(o.dataset) + "-n" + std::to_string(o.maximum_source_rows);
        PriceCacheLock lock(o.price_cache_directory / (identity + ".lock"));
        const auto raw_path = o.price_cache_directory / (identity + "-raw-v1.bin");
        PriceCacheHeader raw;
        bool newly_loaded = o.price_cache_mode == "refresh" || !std::filesystem::exists(raw_path);
        if (newly_loaded)
        {
            std::cout << "Loading database prices and saving raw snapshot..." << std::endl;
            PriceCacheWriter writer(raw_path);
            source_count = repository.for_each_price(
                o.dataset,
                [&](const PriceBar& p)
                {
                    writer.add(p);
                    aggregate(p);
                },
                o.maximum_source_rows);
            raw = writer.finish(source_count);
            finish_aggregation();
        }
        else
            raw = price_cache_header(raw_path);
        source_count = static_cast<std::size_t>(raw.source_count);
        // Raw content fingerprint invalidates every interval/end-date derivative after a refresh.
        used_cache = o.price_cache_directory /
                     (identity + "-" + std::to_string(raw.checksum) + "-" + std::to_string(raw.count) + "-i" +
                      std::to_string(o.interval_minutes) + "-e" + std::to_string(end) + "-aggregate-v1.bin");
        if (!newly_loaded && std::filesystem::exists(used_cache))
        {
            std::cout << "Reusing aggregated price snapshot: " << used_cache.string() << std::endl;
            const auto saved = read_price_cache(used_cache, [&](const PriceBar& p) { bars.push_back(p); });
            if (saved.source_count != raw.source_count)
                throw std::runtime_error("Cache source count mismatch; refresh required.");
            cache_status = "aggregate-hit";
        }
        else
        {
            if (!newly_loaded)
            {
                std::cout << "Reusing raw price snapshot; aggregating requested interval..." << std::endl;
                read_price_cache(raw_path, aggregate);
                finish_aggregation();
            }
            PriceCacheWriter writer(used_cache);
            for (const auto& p : bars)
                writer.add(p);
            writer.finish(source_count);
            cache_status = newly_loaded ? "database-snapshot" : "raw-hit";
        }
    }
    if (source_count == 0)
        throw std::runtime_error("No PriceData rows for dataset " + std::to_string(o.dataset) +
                                 " in the configured database");
    if (o.sizing_mode != "efs-aum-hlc3" && o.sizing_mode != "capped-entry-notional")
        throw std::invalid_argument("Sizing mode must be efs-aum-hlc3 or capped-entry-notional");
    if (o.sizing_mode == "capped-entry-notional" && o.quantity != 0)
        throw std::invalid_argument("Capped entry sizing requires quantity=0");
    const auto start = date_time(o.start_date);
    auto first = std::lower_bound(
        bars.begin(), bars.end(), start, [](const PriceBar& b, std::int64_t t) { return b.raw_time < t; });
    if (first == bars.end())
        throw std::runtime_error("No prices in selected backtest dates");
    for (const auto& p : bars)
        if (!std::isfinite(p.close) || !std::isfinite(p.open) || !std::isfinite(p.high) || !std::isfinite(p.low) ||
            p.high < p.low)
            throw std::runtime_error("Invalid OHLC data in backtest");
    const auto first_index = static_cast<std::size_t>(first - bars.begin());
    if (first->raw_time >= date_time(o.train_end))
        std::cout << "Warning: no training-period bars; training ranks will be tied. Adjust dates before selecting "
                     "parameters."
                  << std::endl;
    if (o.fixed_output) clear_fixed_output(o.output_directory, {o.parameters_directory,plugin.path(),o.price_cache_directory,o.prices_csv});
    std::filesystem::create_directories(o.output_directory);
    {
        auto manifest = file(o.output_directory / "batch-settings.txt");
        manifest << "PriceSource=" << (o.prices_csv.empty() ? "database" : "csv") << '\n';
        if (!o.prices_csv.empty()) manifest << "PricesCsv=" << std::filesystem::absolute(o.prices_csv).lexically_normal().string() << '\n';
        manifest
            << "Collection=" << o.collection << "\nCollectionDLL=" << plugin.path().string() << "\nSignal=" << o.signal
            << "\nDataset=" << first->data_set_id << "\nIntervalMinutes=" << o.interval_minutes
            << "\nFigDataVersion=" << o.chart_version << "\nInitialCapital=" << o.capital << "\nContracts=" << o.quantity << "\nMultiplier=" << o.multiplier
            << "\nSizingMode=" << (o.quantity == 0 ? o.sizing_mode : "fixed") << "\nQuantityPct=" << o.quantity_pct
            << "\nReinvestAUM=0"
            << "\nCommissionPerContractPerSide=" << o.commission << "\nSlippagePointsPerSide=" << o.slippage_points
            << "\nForceClose=" << o.force_close << "\nStartUTC=" << o.start_date << "\nEndExclusiveUTC=" << o.end_date
            << "\nTrainEndExclusiveUTC=" << o.train_end << "\nValidationEndExclusiveUTC=" << o.validation_end
            << "\nSourceRowsRead=" << source_count << "\nAggregatedBars=" << bars.size()
            << "\nPriceCache=" << cache_status << "\nPriceCacheFile=" << used_cache.string()
            << "\nDatabaseRowsReadThisRun="
            << ((cache_status == "off" || cache_status == "database-snapshot") ? source_count : 0)
            << "\nFirstRawTime=" << first->raw_time << "\nLastRawTime=" << bars.back().raw_time
            << "\nCandidates=" << candidates.size()
            << "\nFill=signal bar close plus/minus configured slippage\nMonths=UTC\nRanking=training net profit only\n"
            << "Segments=continuous positions/equity, marked at boundaries; not separate restarted strategies\n"
            << "Partial first and final buckets included; prices fetched from live database are not a transaction "
               "snapshot\n";
        auto input = file(o.output_directory / "prices.csv");
        input << "Id,DataSetId,RawTime,Open,High,Low,Close,Volume\n";
        // Format one row per write using the same general/max_digits10 representation as the reports.
        for (const auto& p : bars) {
            char row[256];
            char* next = row;
            auto field = [&](auto value, char separator) {
                std::to_chars_result parsed;
                if constexpr (std::is_floating_point_v<decltype(value)>)
                    parsed = std::to_chars(next, std::end(row)-1, value, std::chars_format::general,
                                           std::numeric_limits<Decimal>::max_digits10);
                else
                    parsed = std::to_chars(next, std::end(row)-1, value);
                if (parsed.ec != std::errc{}) throw std::runtime_error("Price CSV row exceeds buffer");
                next = parsed.ptr;
                *next++ = separator;
            };
            field(p.id, ','); field(p.data_set_id, ','); field(p.raw_time, ',');
            field(p.open, ','); field(p.high, ','); field(p.low, ','); field(p.close, ','); field(p.volume, '\n');
            input.write(row, next-row);
        }
        auto mapping = file(o.output_directory / "candidate-files.csv");
        mapping << "RunId,InputParameterFile\n";
        for (std::size_t n = 0; n < paths.size(); ++n)
            mapping << candidates[n].id << ',' << csv_quoted(paths[n].string()) << '\n';
    }
    std::cout << bars.size() << " aggregated bars; " << candidates.size() << " candidates; " << o.jobs << " workers."
              << std::endl;
    std::vector<Result> results(candidates.size());
    std::atomic_size_t next{}, done{};
    std::atomic_bool failed{};
    std::exception_ptr error;
    std::mutex output_mutex;
    std::vector<std::jthread> workers;
    for (int worker = 0; worker < o.jobs; ++worker)
        workers.emplace_back(
            [&]
            {
                try
                {
                    while (!failed)
                    {
                        const auto index = next.fetch_add(1);
                        if (index >= candidates.size())
                            break;
                        const auto run_start = steady_clock::now();
                        const auto& candidate = candidates[index];
                        auto collection =
                            registry.create(StudyCollectionConfig{.type = o.collection, .parameters = candidate.json},
                                            Ticker{},
                                            Interval{.length_seconds = o.interval_minutes * 60});
                        Ledger ledger(o);
                        std::ofstream chart_file(o.output_directory / (candidate.id + "-chart.figdata"), std::ios::binary);
                        chart_file.exceptions(std::ios::failbit | std::ios::badbit);
                        figdata::Writer chart(chart_file, bars.size() - first_index,
                                              static_cast<uint32_t>(o.interval_minutes * 60), o.collection, o.chart_version,
                                              [&](const std::string& column) { return plugin.is_json_column(o.collection,column); });
                        auto* stream = dynamic_cast<StreamingStudyCollection*>(collection.get());
                        StudyBar owned;
                        bool signal_seen = false;
                        for (std::size_t n = 0; n < bars.size(); ++n)
                        {
                            if (failed)
                                return;
                            const auto& study = stream ? stream->process_view(bars[n]) : (owned = collection->process(bars[n]));
                            auto found = study.studies.find(o.signal);
                            bool available = found != study.studies.end() && found->second.has_value();
                            signal_seen |= available;
                            if (n < first_index)
                                continue;
                            chart.write(study);
                            
                            if (!available && (signal_seen || study.text_studies.contains(o.signal)))
                                throw std::runtime_error("Collection does not provide the selected position signal: " +
                                                         o.signal);
                            ledger.process(bars[n], available ? found->second : std::optional<Decimal>(0),
                                           n + 1 == bars.size());
                        }
                        if (!signal_seen) throw std::runtime_error("Collection never provided signal: " + o.signal);
                        chart.finish();
                        chart_file.close(); // Surface disk/write failures before marking the run complete.
                        results[index] = save(candidate, ledger, o.output_directory);
                        std::ostringstream elapsed;
                        elapsed << std::fixed << std::setprecision(3)
                                << duration<double>(steady_clock::now() - run_start).count();
                        std::lock_guard lock(output_mutex);
                        std::cout << "Completed " << ++done << '/' << candidates.size() << ": " << candidate.id
                                  << " NAV=" << results[index].nav << " Duration=" << elapsed.str() << "s" << std::endl;
                    }
                }
                catch (...)
                {
                    failed = true;
                    std::lock_guard lock(output_mutex);
                    if (!error)
                        error = std::current_exception();
                }
            });
    workers.clear(); // jthread joins before reading results.
    if (error)
        std::rethrow_exception(error);
    std::stable_sort(results.begin(),
                     results.end(),
                     [](const Result& a, const Result& b)
                     { return a.segments[0].end - a.segments[0].start > b.segments[0].end - b.segments[0].start; });
    auto summary = file(o.output_directory / "results.csv");
    summary << "TrainingProfitRank,RunId,NetProfit,FinalNAV,RealizedGrossProfit,UnrealizedProfit,Commissions,"
               "MaxDrawdownPct,MaxDrawdownNAVPoints,ClosedTrades,WinRatePct,ProfitFactor,OpenContracts";
    for (const auto* name : {"Train", "Validation", "Test"})
        summary << ',' << name << "Bars," << name << "NetProfit," << name << "ReturnPct," << name << "MaxDrawdownPct,"
                << name << "ClosedTrades";
    summary << ",ParametersJSON\n";
    for (std::size_t n = 0; n < results.size(); ++n)
    {
        const auto& r = results[n];
        summary << n + 1 << ',' << r.id << ',' << r.profit << ',' << r.nav << ',' << r.realized << ',' << r.unrealized
                << ',' << r.fees << ',' << r.dd << ',' << r.dd_points << ',' << r.trades << ',' << r.win_rate << ',';
        if (r.profit_factor)
            summary << *r.profit_factor;
        summary << ',' << r.position;
        for (const auto& s : r.segments)
        {
            summary << ',' << s.bars << ',';
            if (s.bars)
                summary << s.end - s.start;
            summary << ',';
            if (s.bars && s.start > 0)
                summary << 100 * (s.end / s.start - 1);
            summary << ',';
            if (s.bars)
                summary << s.drawdown;
            summary << ',' << s.trades;
        }
        const auto c = std::find_if(
            candidates.begin(), candidates.end(), [&](const Candidate& value) { return value.id == r.id; });
        auto json = c->json;
        json.erase(std::remove(json.begin(), json.end(), '\r'), json.end());
        json.erase(std::remove(json.begin(), json.end(), '\n'), json.end());
        summary << ',' << csv_quoted(json) << '\n';
    }
    std::cout << "Batch complete. Reports: " << o.output_directory.string() << std::endl;
}

void backtest_self_test()
{
    auto check = [](bool ok)
    {
        if (!ok)
            throw std::runtime_error("Backtest accounting regression failed");
    };
    check(csv_quoted("{\"x\":1}") == "\"{\"\"x\"\":1}\"");
    check(signal_position(0, "LADX_SIDE") == 0);
    for (const Decimal value : {0.00001L, 0.5L, 1.0L, 1.1L, 1.2L, 2.0L})
    {
        check(signal_position(value, "LADX_SIDE") == 1);
        check(signal_position(-value, "ANY_SIDE") == -1);
    }
    for (const auto value : {std::optional<Decimal>{},
                             std::optional<Decimal>{std::numeric_limits<Decimal>::quiet_NaN()},
                             std::optional<Decimal>{std::numeric_limits<Decimal>::infinity()},
                             std::optional<Decimal>{-std::numeric_limits<Decimal>::infinity()}})
    {
        bool invalid = false;
        try { (void)signal_position(value, "selected signal"); }
        catch (const std::runtime_error&) { invalid = true; }
        check(invalid);
    }
    BacktestOptions o;
    {
        // Unlike a file, a string stream cannot seek beyond its existing extent.
        std::ostringstream binary(std::string(16384, '\0'), std::ios::binary | std::ios::out);
        figdata::Writer writer(binary, 2, 300, "Test");
        StudyBar bar{PriceBar{.raw_time = 100, .close = 12.5}, {}};
        bar.studies["Missing"] = std::nullopt;
        bar.text_studies["Text"] = "comma, quote\"";
        writer.write(bar);
        bar.price.raw_time = 400;
        bar.studies["Missing"] = 0;
        bar.text_studies["Text"] = "";
        writer.write(bar);
        writer.finish();
        const auto data = binary.str();
        figdata::FileHeader h{};
        std::memcpy(&h, data.data(), sizeof(h));
        check(h.rowCount == 2 && h.columnCount == 13 && h.fileBytes <= data.size());
        check(h.firstTimestamp == 100 && h.lastTimestamp == 400 && h.intervalSeconds == 300);
        figdata::ColumnDescriptor d{};
        std::memcpy(&d, data.data() + h.columnsOffset + 11 * sizeof(d), sizeof(d));
        check(d.validityBytes == 1 && data.at(static_cast<size_t>(d.validityOffset)) == 2);
        std::memcpy(&d, data.data() + h.columnsOffset + 12 * sizeof(d), sizeof(d));
        uint32_t entries{};
        std::memcpy(&entries, data.data() + d.dictionaryOffset, sizeof(entries));
        check(entries == 2 && d.type == figdata::ColumnType::DictionaryText);
    }
    Ledger l(o);
    const auto jan = date_time("2022-01-31"), feb = date_time("2022-02-01"), april = date_time("2022-04-01");
    Ledger subtype_ledger(o), binary_ledger(o);
    const Decimal subtypes[]{0, 1.1L, 1.2L, 1.1L, 0};
    for (std::size_t n = 0; n < std::size(subtypes); ++n)
    {
        const PriceBar bar{.raw_time = jan + static_cast<std::int64_t>(n) * 300,
                           .close = 100 + static_cast<Decimal>(n)};
        subtype_ledger.process(bar, subtypes[n]);
        binary_ledger.process(bar, subtypes[n] == 0 ? 0 : 1);
    }
    check(subtype_ledger.trades.size() == 1 && !subtype_ledger.open && subtype_ledger.fees == 48);
    check(subtype_ledger.trades[0].entry_signal == 1.1L);
    check(subtype_ledger.realized == binary_ledger.realized && subtype_ledger.equity == binary_ledger.equity &&
          subtype_ledger.trades[0].entry_time == binary_ledger.trades[0].entry_time &&
          subtype_ledger.trades[0].exit_time == binary_ledger.trades[0].exit_time);
    l.process(PriceBar{.raw_time = jan, .close = 100}, 1);
    l.process(PriceBar{.raw_time = jan + 300, .close = 102}, 1);
    check(l.fees == 24 && l.unrealized == 600 && l.trades.empty());
    l.process(PriceBar{.raw_time = feb, .close = 103}, 0);
    check(l.realized == 900 && l.fees == 48 && l.equity == o.capital + 852);
    check(l.trades.size() == 1 && l.months.size() == 2 && l.months[0].equity == l.months[1].start);
    l.process(PriceBar{.raw_time = april, .close = 99}, 0);
    check(l.months.size() == 4 && l.months[2].bars == 0 && l.months[2].equity == l.months[1].equity);
    Decimal monthly_profit{};
    for (const auto& m : l.months)
        monthly_profit += m.equity - m.start;
    check(monthly_profit == l.equity - o.capital);
    Ledger shorts(o);
    shorts.process(PriceBar{.raw_time = jan, .close = 100}, -1.1L);
    shorts.process(PriceBar{.raw_time = feb, .close = 98}, -1.2L);
    check(shorts.trades.empty() && shorts.fees == 24 && shorts.unrealized == 600);
    check(shorts.months.back().position == -o.quantity);
    shorts.process(PriceBar{.raw_time = april, .close = 97}, 0);
    check(shorts.realized == 900 && shorts.fees == 48 && shorts.equity == o.capital + 852);
    check(shorts.trades[0].side == -1 && shorts.months[2].position == -o.quantity);
    check(shorts.trades[0].entry_signal == -1.1L);
    Ledger reversals(o);
    reversals.process(PriceBar{.raw_time = jan, .close = 100}, 1);
    reversals.process(PriceBar{.raw_time = jan + 300, .close = 102}, -1);
    check(reversals.realized == 600 && reversals.fees == 72 && reversals.position_side == -1);
    reversals.process(PriceBar{.raw_time = jan + 600, .close = 103}, 1);
    check(reversals.realized == 300 && reversals.fees == 120 && reversals.position_side == 1);
    reversals.process(PriceBar{.raw_time = jan + 900, .close = 104}, 0);
    check(reversals.realized == 600 && reversals.fees == 144 && reversals.trades.size() == 3);
    check(reversals.trades[0].reason == "REVERSAL" && reversals.trades[1].side == -1);
    check(reversals.months.back().trades == 3 && reversals.segments[0].trades == 3);
    o.slippage_points = 0.25L;
    o.force_close = true;
    Ledger forced(o);
    forced.process(PriceBar{.raw_time = jan, .close = 100}, 1);
    forced.process(PriceBar{.raw_time = feb, .close = 101}, 1, true);
    check(!forced.open && forced.realized == 150 && forced.fees == 48 && forced.equity == o.capital + 102);
    Ledger short_forced(o);
    short_forced.process(PriceBar{.raw_time = jan, .close = 100}, -1);
    short_forced.process(PriceBar{.raw_time = feb, .close = 99}, -1, true);
    check(short_forced.trades[0].entry == 99.75L && short_forced.trades[0].exit == 99.25L);
    check(short_forced.realized == 150 && short_forced.fees == 48 && !short_forced.open);
    Ledger final_reversal(o);
    final_reversal.process(PriceBar{.raw_time = jan, .close = 100}, 1);
    final_reversal.process(PriceBar{.raw_time = jan + 300, .close = 101}, -1, true);
    check(final_reversal.trades.size() == 2 && final_reversal.months.back().trades == 2);
    check(final_reversal.segments[0].trades == 2 && final_reversal.realized == 0 && final_reversal.fees == 96);
    check(final_reversal.trades[1].reason == "END_OF_DATA" && !final_reversal.open);
    o.force_close = false;
    Ledger short_marked(o);
    short_marked.process(PriceBar{.raw_time = jan, .close = 100}, -1);
    short_marked.process(PriceBar{.raw_time = feb, .close = 99}, -1, true);
    check(short_marked.unrealized == 225 && short_marked.fees == 24 && short_marked.open);
    Ledger marked(o);
    marked.process(PriceBar{.raw_time = jan, .close = 100}, 1);
    marked.process(PriceBar{.raw_time = date_time("2023-01-01"), .close = 101}, 1, true);
    check(marked.open && marked.trades.empty() && marked.fees == 24 && marked.unrealized == 225);
    check(marked.segments[0].end - marked.segments[0].start + marked.segments[1].end - marked.segments[1].start ==
          marked.equity - o.capital);
    BacktestOptions sized_options;
    sized_options.capital = 1200000;
    sized_options.quantity = 0;
    validate(sized_options);
    Ledger sized(sized_options);
    const auto check_near = [&](Decimal a, Decimal b) { check(std::abs(a - b) < 0.000001L); };
    // HLC3 is 5000, while close is 4900: proves sizing does not use close alone.
    sized.process(PriceBar{.raw_time = jan, .high = 5200, .low = 4900, .close = 4900}, 1);
    check(sized.position_quantity == 12);
    check_near(sized.fees, 19.2L);
    sized.process(PriceBar{.raw_time = feb, .high = 20000, .low = 20000, .close = 20000}, 1);
    check(sized.position_quantity == 12 && sized.months.back().position == 12);
    check_near(sized.unrealized, 3624000);
    sized.process(PriceBar{.raw_time = feb + 300, .close = 5100}, 0);
    check(sized.trades[0].quantity == 12 && !sized.open);
    check_near(sized.trades[0].gross, 48000);
    check_near(sized.trades[0].fees, 38.4L);
    // Initial AUM is retained despite profits; reinvesting would round up to three.
    sized.process(PriceBar{.raw_time = feb + 600, .high = 31500, .low = 28500, .close = 30000}, 1);
    check(sized.position_quantity == 2);
    sized.process(PriceBar{.raw_time = april, .close = 29900}, 0);
    check(sized.trades[1].quantity == 2 && sized.months[2].position == 2);
    check_near(sized.equity, 1243955.2L);
    Decimal sized_month_profit{};
    for (const auto& m : sized.months)
        sized_month_profit += m.equity - m.start;
    check_near(sized_month_profit, sized.equity - sized_options.capital);
    Ledger sized_short(sized_options);
    sized_short.process(PriceBar{.raw_time = jan, .high = 5200, .low = 4900, .close = 4900}, -1);
    check(sized_short.position_quantity == 12 && sized_short.months.back().position == -12);
    sized_short.process(PriceBar{.raw_time = feb, .close = 4800}, 0);
    check_near(sized_short.realized, 24000);
    check_near(sized_short.fees, 38.4L);
    sized_options.quantity_pct = 0.5L;
    sized_options.force_close = true;
    Ledger fractional(sized_options);
    fractional.process(PriceBar{.raw_time = jan, .high = 30850, .low = 30850, .close = 30850}, 1);
    check(fractional.position_quantity == 1); // ceil(30000 / 30850), not truncation to zero.
    fractional.process(PriceBar{.raw_time = feb, .close = 30950}, 1, true);
    check(fractional.trades[0].quantity == 1 && !fractional.open);
    check_near(fractional.equity, 1201996.8L);
    // Capped sizing: floor at both close and fill, not HLC3; fixed initial AUM.
    BacktestOptions cap;
    cap.capital=1000;cap.multiplier=1;cap.quantity=0;cap.commission=0;cap.sizing_mode="capped-entry-notional";
    validate(cap);
    Ledger capped(cap);
    capped.process(PriceBar{.raw_time=jan,.high=400,.low=100,.close=400},1);
    check(capped.position_quantity==2); // HLC3=300 would allow3; close notional would exceed1000.
    capped.process(PriceBar{.raw_time=jan+300,.close=1000},0);
    capped.process(PriceBar{.raw_time=jan+600,.high=400,.low=400,.close=400},1);
    check(capped.position_quantity==2); // No reinvestment despite realized profits.
    cap.slippage_points=1;
    Ledger fill_cap(cap);fill_cap.process(PriceBar{.raw_time=jan,.high=250,.low=250,.close=250},1);
    check(fill_cap.position_quantity==3 && fill_cap.entry==251);
    Ledger short_cap(cap);short_cap.process(PriceBar{.raw_time=jan,.high=250.1L,.low=250.1L,.close=250.1L},-1);
    check(short_cap.position_quantity==3); // Lower short fill must not permit an extra contract above close cap.
    cap.slippage_points=0;
    Ledger exact(cap);exact.process(PriceBar{.raw_time=jan,.high=250,.low=250,.close=250},1);check(exact.position_quantity==4);
    cap.quantity_pct=.5L;cap.commission=2;
    Ledger skip(cap);skip.process(PriceBar{.raw_time=jan,.high=600,.low=600,.close=600},1);
    check(!skip.open && skip.fees==0 && skip.equity==cap.capital && skip.months.size()==1);
    skip.process(PriceBar{.raw_time=jan+300,.high=200,.low=200,.close=200},1);check(!skip.open); // No delayed entry into skipped signal.
    skip.process(PriceBar{.raw_time=jan+600,.close=200},0);
    skip.process(PriceBar{.raw_time=jan+900,.high=200,.low=200,.close=200},1);check(skip.open && skip.position_quantity==2);
    skip.process(PriceBar{.raw_time=jan+1200,.high=600,.low=600,.close=600},-1);
    check(!skip.open && skip.trades.size()==1 && skip.fees==8); // Close old trade, skip unaffordable reversal.
    for (const auto invalid_mode : {"invalid", "capped-entry-notional"}) {
        auto bad=cap;bad.sizing_mode=invalid_mode;bad.quantity=1;bool failed=false;
        try { validate(bad); } catch(const std::invalid_argument&) { failed=true; } check(failed);
    }
    bool rejected = false;
    try
    {
        Ledger invalid(sized_options);
        invalid.process(PriceBar{.raw_time = jan}, 1);
    }
    catch (const std::runtime_error&)
    {
        rejected = true;
    }
    check(rejected);
    rejected = false;
    try
    {
        Ledger invalid(sized_options);
        invalid.process(PriceBar{.raw_time = jan, .high = 1e-20L}, 1);
    }
    catch (const std::runtime_error&)
    {
        rejected = true;
    }
    check(rejected);
}
} // namespace fig
