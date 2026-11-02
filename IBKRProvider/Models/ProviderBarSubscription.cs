using System.Threading.Channels;
using FIGCommon.Interfaces;
using FIGCommon.Models.FIGProviderAPI;
using IBApi;
using System.Globalization;

namespace IBKRProvider.Models;

public sealed class ProviderBarSubscription(Action cancel):IProviderBarSubscription
{
    private readonly Channel<BarData> bars=Channel.CreateBounded<BarData>(new BoundedChannelOptions(4096){SingleReader=true,SingleWriter=false,FullMode=BoundedChannelFullMode.Wait});
    private int disposed;
    public void Publish(Bar bar)
    {
        try
        {
            var value=new BarData(long.Parse(bar.Time,CultureInfo.InvariantCulture),bar.Open,bar.High,bar.Low,bar.Close,bar.Volume);
            if(!bars.Writer.TryWrite(value))Fail(new InvalidDataException("Streaming bar buffer overflow; historical reconciliation is required."));
        }
        catch(Exception ex){Fail(ex);}
    }
    public void Fail(Exception error)=>bars.Writer.TryComplete(error);
    public IAsyncEnumerable<BarData> ReadAllAsync(CancellationToken ct)=>bars.Reader.ReadAllAsync(ct);
    public void Dispose()
    {
        if(Interlocked.Exchange(ref disposed,1)!=0)return;
        bars.Writer.TryComplete();cancel();
    }
}
