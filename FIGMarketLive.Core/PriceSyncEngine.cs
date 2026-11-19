using System.Collections.Concurrent;
using System.Data;
using FIGMarketLive.MarketData;
using Microsoft.Data.SqlClient;

namespace FIGMarketLive;

/// <summary>Per-dataset subscriptions with catch-up and reconciliation; SDK pacing belongs to the adapter.</summary>
public sealed class PriceSyncEngine(MarketLiveSettings settings,IMarketDataAdapter adapter)
{
    public event Action<string>? Status;
    public event Action<string>? StateChanged;
    public event Action<int,bool>? AttentionChanged;
    private readonly ConcurrentDictionary<int,string> states=new();
    // Different datasets still share the Event trigger/index. Keep publication
    // transactions ordered, without serializing broker subscriptions or requests.
    private static readonly SemaphoreSlim publicationGate=new(1,1);
    private sealed record Worker(StudyDataSet DataSet,int Seconds,CancellationTokenSource Stop,Task Task);

    public async Task RunAsync(CancellationToken ct)
    {
        settings.Validate();await new PriceEventSetup(settings.ConnectionString).EnsureSchemaAsync(ct);
        var workers=new Dictionary<int,Worker>();
        try
        {
            while(true)
            {
                ct.ThrowIfCancellationRequested();
                StudyConfigurationCatalog catalog;
                try{catalog=await new StudyConfigurationStore(settings.ConnectionString).ReadAsync(ct);}
                catch(SqlException ex)
                {
                    Status?.Invoke($"Price Sync configuration unavailable; retrying: {ex.Message}");
                    StateChanged?.Invoke("Waiting for database connection; Price Sync will retry.");
                    await Task.Delay(5000,ct);continue;
                }
                var desired=catalog.DataSets.Where(d=>d.Monitor).ToDictionary(d=>d.Id);
                foreach(var (id,worker) in workers.ToArray())
                    if(!desired.TryGetValue(id,out var current)||current!=worker.DataSet||catalog.Intervals.Single(i=>i.Id==current.IntervalId).IntervalLen!=worker.Seconds)
                    {worker.Stop.Cancel();try{await worker.Task;}catch(OperationCanceledException){}worker.Stop.Dispose();workers.Remove(id);states.TryRemove(id,out _);AttentionChanged?.Invoke(id,false);}
                foreach(var dataset in desired.Values)
                    if(!workers.ContainsKey(dataset.Id))
                    {
                        int seconds=catalog.Intervals.Single(i=>i.Id==dataset.IntervalId).IntervalLen;
                        var stop=CancellationTokenSource.CreateLinkedTokenSource(ct);
                        workers.Add(dataset.Id,new(dataset,seconds,stop,RunDataSetAsync(dataset,seconds,stop.Token)));
                    }
                StateChanged?.Invoke(workers.Count==0?"No datasets enabled for price sync. Enable Monitor in Configuration → Ticker and DataSet.":string.Join(Environment.NewLine,states.OrderBy(p=>p.Key).Select(p=>p.Value)));
                await Task.Delay(1000,ct);
            }
        }
        finally
        {
            foreach(var worker in workers.Values)worker.Stop.Cancel();
            try{await Task.WhenAll(workers.Values.Select(w=>w.Task));}catch(OperationCanceledException){}
            finally{foreach(var worker in workers.Values)worker.Stop.Dispose();}
        }
    }

    private async Task RunDataSetAsync(StudyDataSet dataset,int seconds,CancellationToken ct)
    {
        var schedules=new ExchangeScheduleStore(settings.ConnectionString);
        bool startup=true,incomplete=false;
        while(true)
        {
            ct.ThrowIfCancellationRequested();
            try
            {
                if(seconds<=0||seconds>=86400)throw new NotSupportedException("Price Sync requires an intraday source dataset; use Study Collections for calendar aggregates.");
                var instrument=await new TickerProviderStore(settings.ConnectionString).ReadInstrumentAsync(dataset.TickerId,adapter.ProviderId,ct);
                var schedule=await schedules.FindAsync(instrument.Exchange,ct)??throw new InvalidDataException($"No exchange schedule configured for {instrument.Exchange}.");
                if(!startup&&!schedule.IsOpen(DateTime.UtcNow))
                {states[dataset.Id]=$"DataSet {dataset.Id}: {schedule.WaitingStatus(DateTime.UtcNow)}";await Task.Delay(1000,ct);continue;}
                states[dataset.Id]=$"DataSet {dataset.Id}: {(startup?"Starting price catch-up":"Reconciling / reconnecting")}";
                await adapter.ConnectAsync(ct);
                incomplete|=await CatchUpAsync(dataset,instrument,seconds,startup,ct);
                startup=false;AttentionChanged?.Invoke(dataset.Id,incomplete);
                if(!await schedules.IsOpenAsync(instrument.Exchange,ct))continue;
                states[dataset.Id]=$"DataSet {dataset.Id} ({instrument.Exchange}): Streaming prices.";
                await StreamSessionAsync(dataset,instrument,seconds,ct);
            }
            catch(OperationCanceledException)when(ct.IsCancellationRequested){throw;}
            catch(ScheduleClosedException)
            {Status?.Invoke($"DataSet {dataset.Id}: exchange schedule closed during sync; no prices published. Waiting for the next open.");}
            catch(Exception ex)
            {
                AttentionChanged?.Invoke(dataset.Id,true);
                states[dataset.Id]=$"DataSet {dataset.Id}: retrying price sync — {ex.Message}";
                Status?.Invoke(states[dataset.Id]);await Task.Delay(5000,ct);
            }
        }
    }

    private async Task StreamSessionAsync(StudyDataSet dataset,MarketInstrument instrument,int seconds,CancellationToken ct)
    {
        using var session=CancellationTokenSource.CreateLinkedTokenSource(ct);
        var schedules=new ExchangeScheduleStore(settings.ConnectionString);
        await using var stream=adapter.StreamBarsAsync(new(instrument,seconds,IncludeExtendedHours:true),session.Token).GetAsyncEnumerator(session.Token);
        Task<bool>? pending=null;long started=Environment.TickCount64;
        var buffered=new SortedDictionary<long,MarketBar>();
        int throttleMilliseconds=settings.TickThrottleMilliseconds;
        long nextPublish=started+throttleMilliseconds;
        Task tick=Task.Delay(throttleMilliseconds,session.Token);
        try
        {
            pending=stream.MoveNextAsync().AsTask();
            while(true)
            {
                ct.ThrowIfCancellationRequested();
                if(!adapter.IsConnected)throw new IOException("Market-data adapter disconnected.");
                // A fixed deadline (not a debounce) cannot be postponed by busy
                // streams. Keep distinct bar timestamps when a bar rolls over.
                if(Environment.TickCount64>=nextPublish)
                {
                    if(!await schedules.IsOpenAsync(instrument.Exchange,ct))return;
                    if(buffered.Count>0)
                    {
                        await PublishAsync(dataset,instrument,buffered.Values.ToArray(),false,ct);
                        buffered.Clear();
                    }
                    if(Environment.TickCount64-started>=settings.PriceReconciliationSeconds*1000L)return;
                    nextPublish=Environment.TickCount64+throttleMilliseconds;
                    tick=Task.Delay(throttleMilliseconds,session.Token);
                }
                if(await Task.WhenAny(pending,tick)!=pending)continue;
                if(!await pending)throw new IOException("Bar subscription ended; reconnect and catch-up required.");
                var bars=CaptureBars([stream.Current],instrument.HistoryStartRawTime);
                foreach(var bar in ValidateBars(bars,DateTimeOffset.UtcNow.ToUnixTimeSeconds()))buffered[bar.RawTime]=bar;
                states[dataset.Id]=$"DataSet {dataset.Id} ({instrument.Exchange}): Streaming prices.";
                pending=stream.MoveNextAsync().AsTask();
            }
        }
        finally
        {
            // Finish the in-flight read before disposal. Stale queued updates cannot overwrite
            // a newer historical reconciliation: each reconciliation starts a fresh subscription.
            session.Cancel();if(pending is not null)try{await pending;}catch(Exception)when(!ct.IsCancellationRequested){}catch(OperationCanceledException){}
        }
    }

    private async Task<bool> CatchUpAsync(StudyDataSet dataset,MarketInstrument instrument,int seconds,bool startup,CancellationToken ct)
    {
        var schedules=new ExchangeScheduleStore(settings.ConnectionString);
        long now=DateTimeOffset.UtcNow.ToUnixTimeSeconds();long? last;
        await using(var c=new SqlConnection(settings.ConnectionString))
        {await c.OpenAsync(ct);await using var cmd=new SqlCommand("SELECT MAX(RawTime) FROM dbo.PriceData WHERE DataSetId=@Id",c);cmd.Parameters.AddWithValue("@Id",dataset.Id);var value=await cmd.ExecuteScalarAsync(ct);last=value is null or DBNull?null:Convert.ToInt64(value);}
        int limit=checked(settings.PriceHistoryMinutes*60);
        long from=Math.Max(last??now-limit,instrument.HistoryStartRawTime??long.MinValue);
        bool gap=last is null&&instrument.HistoryStartRawTime is null||from<now-limit;
        int duration=(int)Math.Min(limit,Math.Max(seconds*2L,now-from+seconds));
        var collected=new SortedDictionary<long,MarketBar>();
        foreach(var query in HistoryQueries(instrument,now,seconds,duration))
        {
            if(!startup&&!await schedules.IsOpenAsync(instrument.Exchange,ct))throw new ScheduleClosedException();
            foreach(var bar in ValidateBars(await adapter.GetHistoricalBarsAsync(query,ct),now))collected[bar.RawTime]=bar;
        }
        var bars=CaptureBars(collected.Values,instrument.HistoryStartRawTime);
        if(bars.Length>0)await PublishAsync(dataset,instrument,bars,startup,ct);
        Status?.Invoke($"DataSet {dataset.Id}: reconciled {bars.Length:N0} returned bars."+(gap?$" History before the {settings.PriceHistoryMinutes}-minute catch-up window needs verification/import.":""));
        return gap;
    }

    private async Task PublishAsync(StudyDataSet dataset,MarketInstrument instrument,IReadOnlyList<MarketBar> bars,bool startup,CancellationToken ct)
    {
        await publicationGate.WaitAsync(ct);
        try
        {
            await SqlDeadlockRetry.ExecuteAsync(token=>PublishTransactionAsync(dataset,instrument,bars,startup,token),ct,
                (attempt,delay)=>Status?.Invoke($"DataSet {dataset.Id}: database deadlock; retrying price transaction ({attempt}/{SqlDeadlockRetry.MaximumRetries})."));
        }
        finally{publicationGate.Release();}
    }

    private async Task PublishTransactionAsync(StudyDataSet dataset,MarketInstrument instrument,IReadOnlyList<MarketBar> bars,bool startup,CancellationToken ct)
    {
        var schedules=new ExchangeScheduleStore(settings.ConnectionString);
        if(!startup&&!await schedules.IsOpenAsync(instrument.Exchange,ct))throw new ScheduleClosedException();
        await using var c=new SqlConnection(settings.ConnectionString);await c.OpenAsync(ct);
        await using var tx=(SqlTransaction)await c.BeginTransactionAsync(IsolationLevel.Serializable,ct);
        await using(var check=new SqlCommand("SELECT Id FROM dbo.DataSet WITH(UPDLOCK,HOLDLOCK) WHERE Id=@Id AND TickerId=@Ticker AND IntervalId=@Interval AND Monitor=1 AND EXISTS(SELECT 1 FROM dbo.Ticker WHERE Id=@Ticker AND Exchange=@Exchange)",c,tx))
        {
            check.Parameters.AddWithValue("@Id",dataset.Id);check.Parameters.AddWithValue("@Ticker",dataset.TickerId);check.Parameters.AddWithValue("@Interval",dataset.IntervalId);check.Parameters.AddWithValue("@Exchange",instrument.Exchange);
            if(await check.ExecuteScalarAsync(ct) is null)throw new InvalidDataException("Dataset changed; subscription must reload.");
        }
        if(await TickerProviderStore.ReadInstrumentAsync(c,tx,dataset.TickerId,adapter.ProviderId,ct)!=instrument)throw new InvalidDataException("Ticker contract changed; subscription must reload.");
        foreach(var bar in bars)
        {
            await using var cmd=new SqlCommand("""
                UPDATE dbo.PriceData SET [Open]=@Open,High=@High,Low=@Low,[Close]=@Close,Volume=@Volume
                WHERE DataSetId=@Id AND RawTime=@Time AND ([Open]<>@Open OR High<>@High OR Low<>@Low OR [Close]<>@Close OR Volume<>@Volume);
                IF NOT EXISTS(SELECT 1 FROM dbo.PriceData WHERE DataSetId=@Id AND RawTime=@Time)
                    INSERT dbo.PriceData(DataSetId,RawTime,[Open],High,Low,[Close],Volume) VALUES(@Id,@Time,@Open,@High,@Low,@Close,@Volume);
                """,c,tx);
            cmd.Parameters.AddWithValue("@Id",dataset.Id);cmd.Parameters.AddWithValue("@Time",bar.RawTime);
            foreach(var (name,value) in new[]{("@Open",bar.Open),("@High",bar.High),("@Low",bar.Low),("@Close",bar.Close)})
            {var p=cmd.Parameters.Add(name,SqlDbType.Decimal);p.Precision=28;p.Scale=10;p.Value=value;}
            cmd.Parameters.AddWithValue("@Volume",checked((int)bar.Volume));await cmd.ExecuteNonQueryAsync(ct);
        }
        if(!startup&&!await schedules.IsOpenAsync(instrument.Exchange,ct))throw new ScheduleClosedException();
        await tx.CommitAsync(ct);
    }

    public static IReadOnlyList<MarketBar> ValidateBars(IReadOnlyList<MarketBar> bars,long now)
    {
        var result=bars.OrderBy(b=>b.RawTime).ToArray();long previous=-1;
        foreach(var b in result)
        {
            if(b.RawTime<=previous||b.RawTime>now||b.RawTime<=0||b.Low>b.High||b.Open<b.Low||b.Open>b.High||b.Close<b.Low||b.Close>b.High||b.Volume<0||b.Volume>int.MaxValue||decimal.Truncate(b.Volume)!=b.Volume)
                throw new InvalidDataException("Provider returned invalid, duplicate or unsupported OHLCV bars; dataset was not changed.");
            previous=b.RawTime;
        }
        return result;
    }
    private sealed class ScheduleClosedException:Exception { }
    public static MarketBar[] CaptureBars(IEnumerable<MarketBar> bars,long? historyStart)=>bars.Where(b=>historyStart is null||b.RawTime>=historyStart.Value).ToArray();
    public static IReadOnlyList<HistoryQuery> HistoryQueries(MarketInstrument instrument,long end,int barSeconds,int duration)
    {
        if(end<=0||barSeconds<=0||duration<=0)throw new InvalidDataException("History range must be positive.");
        int pageSeconds=barSeconds<60?3600:86400;var result=new List<HistoryQuery>();long start=checked(end-duration);
        while(start<end){int length=(int)Math.Min(pageSeconds,end-start);result.Add(new(instrument,start+length,barSeconds,length));start+=length;}return result;
    }
}
