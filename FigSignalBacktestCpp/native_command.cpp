#include "fig/studies/backtest.hpp"
#include "fig/studies/collection_plugin.hpp"
#include "fig/studies/study_report.hpp"
#include "price_csv.hpp"
#include "sql_connection.hpp"
#include <iostream>
#include <set>

namespace {
std::string utf8(const std::wstring& s) {
    auto bytes = std::filesystem::path(s).u8string();
    return {reinterpret_cast<const char*>(bytes.data()), bytes.size()};
}
struct Arguments {
    std::map<std::wstring,std::wstring> values;
    Arguments(int count,wchar_t** args) {
        for (int i=2;i<count;i++) {
            std::wstring key(args[i]);
            if (key == L"--fixed-output-dir") values[key]=L"1";
            else if (++i<count) values[key]=args[i];
            else throw std::invalid_argument("Missing option value");
        }
    }
    auto take(const wchar_t* key,std::wstring fallback=L"") {
        auto entry=values.extract(key);
        return entry.empty()?fallback:entry.mapped();
    }
    auto str(const wchar_t* key,std::string fallback="") {
        auto entry=values.extract(key);
        return entry.empty()?fallback:utf8(entry.mapped());
    }
    template<class T> T number(const wchar_t* key,T fallback) {
        auto entry=values.extract(key);
        if(entry.empty()) return fallback;
        auto s=utf8(entry.mapped());
        auto [end, ec]=std::from_chars(s.data(),s.data()+s.size(),fallback);
        if(ec!=std::errc{} || end!=s.data()+s.size()) throw std::invalid_argument("Invalid numeric option: "+utf8(key));
        return fallback;
    }
    void finish() const { if(!values.empty()) throw std::invalid_argument("Unsupported option: "+utf8(values.begin()->first)); }
};
std::string parameters(const std::filesystem::path& p) {
    if(p.empty()) return "{}";
    std::ifstream file(p,std::ios::binary);
    if(!file) throw std::runtime_error("Cannot open parameter file");
    return {std::istreambuf_iterator<char>(file),{}};
}
}
int native_command(int argc,wchar_t** argv) {
    using namespace fig;
    std::wstring_view command(argv[1]);
    Arguments args(argc,argv);
    auto dll=args.take(L"--collection-dll");
    if(command==L"--self-test") {
        args.finish(); backtest_self_test(); study_report_self_test();
        std::cout<<"Native backtest self-test passed\n"; return 0;
    }
    if(command==L"--list-collections" || command==L"--test-collection") {
        StudyRegistry registry;
        CollectionPlugin plugin(dll);
        plugin.register_collections(registry);
        if(command==L"--list-collections") {
            args.finish(); for(auto& type:registry.types()) std::cout<<type<<'\n';
        } else {
            auto name=args.str(L"--collection","LADX");
            auto json=parameters(args.take(L"--parameters"));
            auto minutes=args.number(L"--interval-minutes",5);
            if(minutes<1 || minutes>INT_MAX/60) throw std::invalid_argument("Invalid interval");
            args.finish(); plugin.self_test();
            Interval interval{.id=std::to_string(minutes)+"M",.length_seconds=60*minutes};
            StudyCollectionConfig cfg{.type=name,.parameters=json};
            auto a=registry.create(cfg,{},interval), b=registry.create(cfg,{},interval);
            for(int i=0;i<400;++i) {
                double v=100+(i%17)*.25;
                PriceBar p{i,3,1700000000LL+i*int64_t(interval.length_seconds),v,v+1,v-1,v+.125,100};
                auto x=a->process(p), y=b->process(p);
                if(x.studies!=y.studies || x.text_studies!=y.text_studies) throw std::runtime_error("Plugin instance isolation test failed");
            }
            std::cout<<"Collection self-test passed: "<<name<<"; lookback="<<a->maximum_lookback()<<'\n';
        }
        return 0;
    }
    if(command!=L"--calculate-studies" && command!=L"--backtest-batch") throw std::invalid_argument("Unknown backtest command");
    bool batch=command==L"--backtest-batch";
    auto dataset=args.number(L"--dataset",0), maxbars=args.number(L"--max-bars",0), interval=args.number(L"--interval-minutes",batch?5:1);
    std::filesystem::path csv=args.take(L"--prices-csv");
    auto connection=args.str(L"--connection-string");
    if((csv.empty() && (dataset<=0 || connection.empty())) || maxbars<0 || interval<1 || interval>INT_MAX/60)
        throw std::invalid_argument("Invalid price source, dataset, maximum or interval");
    MainRepository repository(csv.empty() ? odbc_from_sqlclient(connection) : "", true);
    if(!csv.empty()) repository.price_reader=[csv](int, const auto& consume,int maximum) { return read_price_csv(csv,consume,maximum); };
    auto name=args.str(L"--collection",batch?"LADX":"");
    if (!batch) {
        StudyReportOptions o;
        o.interval_minutes=interval; o.period=args.number(L"--period",14); o.adx_smoothing=args.number(L"--adx-smoothing",static_cast<int>(o.period));
        o.source=args.str(L"--source","close"); o.collection_dll=dll;
        auto params=args.take(L"--parameters"); auto output=args.take(L"--output"); args.finish();
        if(output.empty() || (!params.empty() && name.empty())) throw std::invalid_argument("Invalid output or parameters");
        if(!csv.empty() && std::filesystem::exists(output) && std::filesystem::equivalent(csv,output)) throw std::invalid_argument("Output would overwrite price input");
        StudyCollectionConfig cfg{.type=name,.parameters=parameters(params)};
        std::ofstream file(output,std::ios::binary); if(!file) throw std::runtime_error("Cannot create report");
        write_study_report(repository,dataset,o,file,maxbars,name.empty()?nullptr:&cfg);
        return 0;
    }
    BacktestOptions o;
    o.collection_dll=dll; o.collection=name; o.dataset=dataset; o.maximum_source_rows=maxbars; o.interval_minutes=interval;
    o.signal=args.str(L"--signal","LADX_SIDE"); o.parameters_directory=args.take(L"--parameters-dir"); o.output_directory=args.take(L"--output-dir");
    o.start_date=args.str(L"--start",o.start_date); o.end_date=args.str(L"--end"); o.train_end=args.str(L"--train-end",o.train_end);
    o.validation_end=args.str(L"--validation-end",o.validation_end); o.jobs=args.number(L"--jobs",o.jobs);
    o.capital=args.number(L"--capital",o.capital); o.quantity=args.number(L"--quantity",o.quantity);
    o.sizing_mode=args.str(L"--sizing-mode",o.sizing_mode);
    o.quantity_pct=args.number(L"--quantity-pct",o.quantity_pct); o.multiplier=args.number(L"--multiplier",o.multiplier);
    o.commission=args.number(L"--commission",o.commission); o.slippage_points=args.number(L"--slippage-points",o.slippage_points);
    auto force=args.number(L"--force-close",0); if(force!=0 && force!=1) throw std::invalid_argument("Invalid force-close flag");
    o.force_close=force==1;
    o.fixed_output=!args.take(L"--fixed-output-dir").empty();
    o.price_cache_directory=args.take(L"--price-cache-dir"); o.price_cache_mode=args.str(L"--price-cache-mode","off");
    o.price_cache_source=connection; o.prices_csv=csv;
    if(!csv.empty()) o.price_cache_mode="off";
    o.chart_version=args.number(L"--figdata-version",3);
    if(o.chart_version!=2 && o.chart_version!=3) throw std::invalid_argument("Invalid FIGDATA version");
    args.finish();
    run_backtest_batch(repository,o);
    return 0;
}
