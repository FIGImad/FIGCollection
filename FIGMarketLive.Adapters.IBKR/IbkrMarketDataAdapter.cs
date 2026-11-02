using System.Globalization;
using FIGCommon.Interfaces;
using FIGCommon.Models.FIGProviderAPI;
using FIGMarketLive.MarketData;

namespace FIGMarketLive.Adapters.IBKR;

/// <summary>All calls share a gate. Cancellation never releases it while SDK work is still running.</summary>
public sealed class IbkrMarketDataAdapter(IProviderService provider,IProviderConnectionSignal signal,int connectionTimeoutSeconds,int requestTimeoutSeconds,Action? release=null) : IMarketDataAdapter
{
    private readonly SemaphoreSlim gate=new(1,1);
    private readonly IbkrHistoryPacer historyPacer=new();
    private bool disposed;
    private volatile bool ready;
    private long connectionGeneration;
    public string ProviderId=>"IBKR";
    public bool IsConnected=>!disposed && ready && provider.IsConnected;

    private async Task<T> ExecuteAsync<T>(Func<T> action,CancellationToken ct,bool requireConnection=true)
    {
        await gate.WaitAsync(ct).ConfigureAwait(false);
        try
        {
            ObjectDisposedException.ThrowIf(disposed,this);ct.ThrowIfCancellationRequested();
            if(requireConnection && !IsConnected)throw new InvalidOperationException("Connect the market-data adapter first.");
            var result=await Task.Run(action,CancellationToken.None).ConfigureAwait(false);
            if(ct.IsCancellationRequested&&result is IProviderBarSubscription subscription)subscription.Dispose();
            ct.ThrowIfCancellationRequested();return result;
        }
        finally{gate.Release();}
    }

    public Task ConnectAsync(CancellationToken ct)=>ExecuteAsync(()=>
    {
        if(IsConnected)return true;
        ready=false;
        signal.NotifyDisconnected();
        try
        {
            provider.CreateConnection();
            // IsConnected alone tests only the socket; wait for the API handshake callback too.
            signal.WaitForConnectionAsync().WaitAsync(TimeSpan.FromSeconds(connectionTimeoutSeconds),ct).GetAwaiter().GetResult();
            if(!provider.IsConnected)throw new IOException("Provider disconnected during handshake.");connectionGeneration++;ready=true;return true;
        }
        catch{provider.Disconnect();signal.NotifyDisconnected();throw;}
    },ct,false);

    public Task DisconnectAsync(CancellationToken ct)=>ExecuteAsync(()=>{connectionGeneration++;ready=false;provider.Disconnect();signal.NotifyDisconnected();return true;},ct,false);

    public Task<IReadOnlyList<MarketInstrument>> SearchAsync(InstrumentQuery query,CancellationToken ct)
    {
        if(string.IsNullOrWhiteSpace(query.Symbol) || query.SecurityType is not ("FUT" or "STK"))throw new InvalidDataException("Enter a symbol and FUT/STK security type.");
        return ExecuteAsync<IReadOnlyList<MarketInstrument>>(()=>
        {
            if(query.SecurityType=="FUT")
            {
                if(string.IsNullOrWhiteSpace(query.Expiry))
                {
                    if(provider is not IContractChainProvider chains)throw new NotSupportedException("This provider does not support futures contract-list discovery.");
                    return chains.ContractChain(new(){Symbol=query.Symbol.Trim(),SecType="FUT",Exchange=query.Exchange.Trim(),Currency=query.Currency.Trim()},requestTimeoutSeconds*1000)
                        .Where(c=>c is not null&&c.SecType=="FUT"&&string.Equals(c.Symbol,query.Symbol.Trim(),StringComparison.OrdinalIgnoreCase))
                        .Select(Map).DistinctBy(c=>c.ProviderInstrumentId).OrderBy(c=>c.Expiry,StringComparer.Ordinal).ToArray();
                }
                ValidateExpiry(query.Expiry);
                var contract=provider.ContractInfo(new(){Symbol=query.Symbol.Trim(),SecType=query.SecurityType,Exchange=query.Exchange.Trim(),Currency=query.Currency.Trim(),LastTradeDateOrContractMonth=query.Expiry},requestTimeoutSeconds*1000);
                return contract is null?[]:[Map(contract)];
            }
            var result=provider.SymbolLookup(query.Symbol.Trim(),requestTimeoutSeconds*1000)??throw new IOException("IBKR symbol lookup failed.");
            return result.Where(c=>c is not null&&c.SecType=="STK" && (string.IsNullOrWhiteSpace(query.Currency)||string.Equals(c.Currency,query.Currency,StringComparison.OrdinalIgnoreCase))
                && (string.IsNullOrWhiteSpace(query.Exchange)||string.Equals(c.Exchange,query.Exchange,StringComparison.OrdinalIgnoreCase)||string.Equals(c.PrimaryExch,query.Exchange,StringComparison.OrdinalIgnoreCase)||query.Exchange.Equals("SMART",StringComparison.OrdinalIgnoreCase)))
                .Select(Map).ToArray();
        },ct);
    }

    public Task<MarketInstrument> ResolveAsync(MarketInstrument instrument,CancellationToken ct)=>ExecuteAsync(()=>
    {
        if(instrument.SecurityType=="FUT")ValidateExpiry(instrument.Expiry);
        bool stockListing=instrument.SecurityType=="STK"&&(instrument.Exchange.Equals("NYSE",StringComparison.OrdinalIgnoreCase)||instrument.Exchange.Equals("NASDAQ",StringComparison.OrdinalIgnoreCase));
        var result=provider.ContractInfo(new(){Symbol=instrument.Symbol,SecType=instrument.SecurityType,
            ConId=int.TryParse(instrument.ProviderInstrumentId,NumberStyles.None,CultureInfo.InvariantCulture,out int conId)&&conId>0?conId:0,
            PrimaryExchange=stockListing?instrument.Exchange:instrument.PrimaryExchange,
            Exchange=stockListing?"SMART":string.IsNullOrWhiteSpace(instrument.Exchange)?instrument.PrimaryExchange:instrument.Exchange,Currency=instrument.Currency,LastTradeDateOrContractMonth=instrument.SecurityType=="STK"?"":instrument.Expiry},requestTimeoutSeconds*1000)
            ??throw new InvalidDataException("No unambiguous contract was resolved.");
        var mapped=Map(result);
        if(!string.IsNullOrEmpty(instrument.ProviderInstrumentId) && instrument.ProviderInstrumentId!=mapped.ProviderInstrumentId)throw new InvalidDataException("Resolved instrument does not match the selection.");
        return mapped;
    },ct);

    public async Task<IReadOnlyList<MarketBar>> GetHistoricalBarsAsync(HistoryQuery query,CancellationToken ct)
    {
        await historyPacer.WaitAsync(query.BarSeconds,RequestKey(query.Instrument),$"{RequestKey(query.Instrument)}|{query.BarSeconds}|{query.EndRawTime}|{query.DurationSeconds}",ct);
        return await ExecuteAsync<IReadOnlyList<MarketBar>>(()=>
    {
        if(query.BarSeconds<1 || query.DurationSeconds<1 || query.EndRawTime<=0)throw new InvalidDataException("History requires a positive UTC end, bar interval and duration.");
        if(query.Instrument.SecurityType is not ("STK" or "FUT"))throw new InvalidDataException("History supports stocks and individual futures contracts.");
        var bars=provider.HistoricalDataRequest(new(){Ticker=Ticker(query.Instrument),Instrument=Contract(query.Instrument),StartRawTime=query.EndRawTime,NumBars=0,
            IntervalId=BarSize(query.BarSeconds),Duration=query.DurationSeconds>=86400?$"{(query.DurationSeconds+86399L)/86400} D":$"{query.DurationSeconds} S"},requestTimeoutSeconds*1000)??throw new IOException("IBKR historical request failed.");
        return bars.OrderBy(b=>b.RawTime).Select(b=>new MarketBar(b.RawTime,(decimal)b.Open,(decimal)b.High,(decimal)b.Low,(decimal)b.Close,b.Volume)).ToArray();
        },ct);
    }
    public async IAsyncEnumerable<MarketBar> StreamBarsAsync(BarStreamQuery query,[System.Runtime.CompilerServices.EnumeratorCancellation] CancellationToken ct)
    {
        if(query.BarSeconds<5||query.BarSeconds>=86400)throw new NotSupportedException("IBKR streaming bars support intraday intervals of 5 seconds or greater.");
        if(provider is not IStreamingBarProvider streaming)throw new NotSupportedException("Installed IBKR provider does not support bar subscriptions.");
        string size=BarSize(query.BarSeconds);
        await historyPacer.WaitAsync(query.BarSeconds,RequestKey(query.Instrument),$"{RequestKey(query.Instrument)}|stream|{size}|{query.IncludeExtendedHours}",ct);
        long generation=0;
        var subscription=await ExecuteAsync(()=>{generation=connectionGeneration;return streaming.SubscribeBars(Contract(query.Instrument),size,$"{Math.Max(60,query.BarSeconds*2)} S",query.IncludeExtendedHours);},ct);
        try
        {
        await using var reader=subscription.ReadAllAsync(ct).GetAsyncEnumerator(ct);
        while(true)
        {
            bool more;
            try{more=await reader.MoveNextAsync();}
            catch(IOException)when(!ct.IsCancellationRequested)
            {
                await ExecuteAsync(()=>
                {
                    // An older subscription must not disconnect a replacement connection
                    // already established by another dataset worker.
                    if(generation==connectionGeneration){connectionGeneration++;ready=false;provider.Disconnect();signal.NotifyDisconnected();}
                    return true;
                },ct,false);
                throw;
            }
            if(!more)throw new IOException("IBKR bar subscription ended; catch-up and resubscription required.");
            var b=reader.Current;yield return new(b.RawTime,(decimal)b.Open,(decimal)b.High,(decimal)b.Low,(decimal)b.Close,b.Volume);
        }
        }
        finally
        {
            // Cancellation is also an SDK request; serialize it with history/search/connect calls.
            await gate.WaitAsync().ConfigureAwait(false);
            try{subscription.Dispose();}finally{gate.Release();}
        }
    }
    private static string RequestKey(MarketInstrument i)=>$"{i.ProviderInstrumentId}|{i.Symbol}|{i.Expiry}|{i.Exchange}|{i.Currency}|TRADES";
    private static InstrumentLookupRequest Contract(MarketInstrument i)
    {
        bool listing=i.SecurityType=="STK"&&(i.Exchange.Equals("NYSE",StringComparison.OrdinalIgnoreCase)||i.Exchange.Equals("NASDAQ",StringComparison.OrdinalIgnoreCase));
        return new(){ConId=int.TryParse(i.ProviderInstrumentId,out int id)?id:0,Symbol=i.Symbol,SecType=i.SecurityType,Currency=i.Currency,
            Exchange=listing?"SMART":i.Exchange,PrimaryExchange=listing?i.Exchange:i.PrimaryExchange,LastTradeDateOrContractMonth=i.SecurityType=="STK"?"":i.Expiry};
    }
    public Task<decimal?> GetSnapshotAsync(MarketInstrument instrument,CancellationToken ct)=>ExecuteAsync(()=>provider.TickerSnapshot(Ticker(instrument),requestTimeoutSeconds*1000),ct);
    public static string BarSize(int seconds)=>seconds switch
    {1=>"1 secs",5=>"5 secs",10=>"10 secs",15=>"15 secs",30=>"30 secs",60=>"1 min",120=>"2 mins",180=>"3 mins",300=>"5 mins",600=>"10 mins",900=>"15 mins",1200=>"20 mins",1800=>"30 mins",3600=>"1 hour",7200=>"2 hours",10800=>"3 hours",14400=>"4 hours",28800=>"8 hours",86400=>"1 day",_=>throw new InvalidDataException("Unsupported IBKR historical bar interval.")};
    private static TickerInfo Ticker(MarketInstrument i)=>new(){Symbol=i.Symbol,SecType=i.SecurityType,Exchange=i.Exchange,Currency=i.Currency,ContractMonth=int.TryParse(i.Expiry,out int month)?month:0};
    private static void ValidateExpiry(string expiry)
    {if(expiry.Length is not (6 or 8)||!expiry.All(char.IsAsciiDigit))throw new InvalidDataException("Futures require YYYYMM or YYYYMMDD expiry.");}
    private static MarketInstrument Map(ContractInfo c)=>new(){ProviderInstrumentId=c.ConId>0?c.ConId.ToString(CultureInfo.InvariantCulture):"",Symbol=c.Symbol??"",LocalSymbol=string.IsNullOrWhiteSpace(c.LocalSymbol)&&c.SecType=="STK"?c.Symbol??"":c.LocalSymbol??"",Name=c.Name??"",
        SecurityType=c.SecType??"",Exchange=string.IsNullOrWhiteSpace(c.Exchange)&&c.SecType=="STK"?"SMART":c.Exchange??"",PrimaryExchange=c.PrimaryExch??"",Currency=c.Currency??"",Expiry=c.LastTradeDateOrContractMonth??"",ExpirationDate=c.RealExpirationDate??"",MinimumTick=c.MinTick,
        ContractMultiplier=string.IsNullOrWhiteSpace(c.Multiplier)?1:decimal.Parse(c.Multiplier,CultureInfo.InvariantCulture)};

    public async ValueTask DisposeAsync()
    {
        await gate.WaitAsync().ConfigureAwait(false);
        try{if(disposed)return;disposed=true;ready=false;await Task.Run(provider.Disconnect).ConfigureAwait(false);}
        finally{if(disposed){release?.Invoke();release=null;}gate.Release();}
    }
}
