using FIGCommon.Models.FIGProviderAPI;

namespace FIGCommon.Interfaces;

/// <summary>Optional SDK capability; subscriptions own their request and callback lifetime.</summary>
public interface IStreamingBarProvider
{
    IProviderBarSubscription SubscribeBars(InstrumentLookupRequest instrument,string barSize,string duration,bool includeExtendedHours);
}
public interface IProviderBarSubscription : IDisposable
{
    IAsyncEnumerable<BarData> ReadAllAsync(CancellationToken ct);
}
