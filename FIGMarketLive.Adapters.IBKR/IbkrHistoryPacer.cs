namespace FIGMarketLive.Adapters.IBKR;

/// <summary>Paces request starts only. Incoming subscribed updates never pass through this limiter.</summary>
public sealed class IbkrHistoryPacer
{
    private readonly SemaphoreSlim gate=new(1,1);
    private readonly Queue<(long At,string Contract,string Request)> small=[];
    private long lastStart=long.MinValue/2;
    public async Task WaitAsync(int seconds,string contract,string request,CancellationToken ct)
    {
        await gate.WaitAsync(ct);
        try
        {
            while(true)
            {
                long now=Environment.TickCount64;
                while(small.TryPeek(out var old)&&now-old.At>=600_000)small.Dequeue();
                long delay=Math.Max(0,250-(now-lastStart));
                if(seconds<=30)
                {
                    if(small.Count>=60)delay=Math.Max(delay,600_001-(now-small.Peek().At));
                    var same=small.Where(x=>x.Contract==contract&&now-x.At<2000).ToArray();
                    if(same.Length>=5)delay=Math.Max(delay,2001-(now-same[0].At));
                    foreach(var item in small.Where(x=>x.Request==request))delay=Math.Max(delay,15_001-(now-item.At));
                }
                if(delay<=0){lastStart=now;if(seconds<=30)small.Enqueue((now,contract,request));return;}
                await Task.Delay(TimeSpan.FromMilliseconds(Math.Min(delay,1000)),ct);
            }
        }
        finally{gate.Release();}
    }
}
