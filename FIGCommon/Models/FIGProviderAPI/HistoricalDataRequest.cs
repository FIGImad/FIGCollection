namespace FIGCommon.Models.FIGProviderAPI
{
    public class HistoricalDataRequest
    {
        public TickerInfo Ticker { get; set; } = new ();
        // Optional precise contract identity for embedded market-data adapters.
        public InstrumentLookupRequest? Instrument { get; set; }
        public string IntervalId { get; set; } = "1D";
        public string Duration { get; set; } = "1M";
        public int NumBars { get; set; } = 0;
        public long StartRawTime { get; set; } = 0;
        // Optional remote API budget; omitted values retain the server's default.
        public int? ProviderTimeoutMs { get; set; }
    }
}
