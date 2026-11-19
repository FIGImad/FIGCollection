using FIGCommon.Models;
using FIGCommon.Utilities;

namespace FIG.Studies
{
    public class CPriceList
    {
        int maxNumPrices;
        protected List<PriceDataRS> priceList;
        private List<PriceWindowDigest>? checkpointPrefixes;
        private PriceWindowDigest prefixBeforeFirst;
        private readonly CircularBuffer<PriceDataRS>? ring;
        private CircularBuffer<PriceWindowDigest>? ringPrefixes;

        // Existing subclasses may access priceList directly, so ring storage is opt-in.
        public CPriceList(int maxNumPrices, bool useRingStorage) : this(maxNumPrices)
        {
            if (useRingStorage)
            {
                if (maxNumPrices < 1) throw new ArgumentOutOfRangeException(nameof(maxNumPrices));
                ring = new CircularBuffer<PriceDataRS>(maxNumPrices, useRingStorage: true);
            }
        }

        public CPriceList(int maxNumPrices = 400000) { 
            this.maxNumPrices = maxNumPrices;
            this.priceList = new List<PriceDataRS>();
        }

        public int Count
        {
            get
            {
                return ring?.Count ?? priceList.Count;
            }
        }

        public void Add(PriceDataRS price)
        {
            if (ring != null)
            {
                while (ring.Count > 0 && ring.Items[0]!.RawTime >= price.RawTime)
                {
                    ring.RemoveFromFront();
                    ringPrefixes?.RemoveFromFront();
                }
                if (ringPrefixes != null)
                {
                    var prefix = (ringPrefixes.Count == 0 ? prefixBeforeFirst : ringPrefixes.Items[0])
                        ^ PriceWindowDigest.ForPrice(price);
                    if (ringPrefixes.Count == maxNumPrices)
                        prefixBeforeFirst = ringPrefixes.Items[maxNumPrices - 1];
                    ringPrefixes.AddToFront(prefix);
                }
                ring.AddToFront(price);
                return;
            }
            // remove all studies from studies >= newPrice.RawTime
            while (priceList.Count > 0)
            {
                var studyRawTime = priceList[priceList.Count - 1].RawTime;
                if (studyRawTime >= price.RawTime)
                {
                    // remove last price in priceList
                    priceList.RemoveAt(priceList.Count - 1);
                    checkpointPrefixes?.RemoveAt(checkpointPrefixes.Count - 1);
                    continue;
                }
                break;
            }
            priceList.Add(price);
            if (checkpointPrefixes != null)
                checkpointPrefixes.Add((checkpointPrefixes.Count == 0 ? prefixBeforeFirst : checkpointPrefixes[^1])
                    ^ PriceWindowDigest.ForPrice(price));
            if (priceList.Count > maxNumPrices)
            {
                priceList.RemoveAt(0);
                if (checkpointPrefixes != null)
                {
                    prefixBeforeFirst = checkpointPrefixes[0];
                    checkpointPrefixes.RemoveAt(0);
                }
            }
        }

        public void Clear() { 
            ring?.Clear();
            ringPrefixes?.Clear();
            this.priceList.Clear();
            checkpointPrefixes?.Clear();
            prefixBeforeFirst = default;
        }

        public List<PriceDataRS> CapturePrices() => CapturePrices(Count);
        public List<PriceDataRS> CapturePrices(int count)
        {
            if (ring == null)
                return priceList.Skip(Math.Max(0, priceList.Count - count)).Select(p => new PriceDataRS(p)).ToList();
            var result = new List<PriceDataRS>();
            for (int i = Math.Min(count, ring.Count) - 1; i >= 0; i--)
                result.Add(new PriceDataRS(ring.Items[i]!));
            return result;
        }

        public CheckpointPriceWindow CapturePriceWindow(int limit)
        {
            if (ring != null)
            {
                if (limit < 1 || ring.Count == 0) throw new InvalidDataException("Cannot reference an empty price window.");
                if (ringPrefixes == null)
                {
                    ringPrefixes = new CircularBuffer<PriceWindowDigest>(maxNumPrices, useRingStorage: true);
                    var prefix = prefixBeforeFirst;
                    for (int i = ring.Count - 1; i >= 0; i--)
                    {
                        prefix ^= PriceWindowDigest.ForPrice(ring.Items[i]!);
                        ringPrefixes.AddToFront(prefix);
                    }
                }
                int count = Math.Min(limit, ring.Count);
                var ringDigest = ringPrefixes.Items[0]
                    ^ (count == ring.Count ? prefixBeforeFirst : ringPrefixes.Items[count]);
                return new(CheckpointPriceWindow.CurrentAlgorithm, count,
                    ring.Items[count - 1]!.RawTime, ring.Items[0]!.RawTime, ringDigest.ToString());
            }
            if (limit < 1 || priceList.Count == 0) throw new InvalidDataException("Cannot reference an empty price window.");
            if (checkpointPrefixes == null)
            {
                checkpointPrefixes = new List<PriceWindowDigest>(priceList.Count);
                var prefix = prefixBeforeFirst;
                foreach (var price in priceList)
                {
                    prefix ^= PriceWindowDigest.ForPrice(price);
                    checkpointPrefixes.Add(prefix);
                }
            }
            var start = Math.Max(0, priceList.Count - limit);
            var digest = checkpointPrefixes[^1] ^ (start == 0 ? prefixBeforeFirst : checkpointPrefixes[start - 1]);
            return new(CheckpointPriceWindow.CurrentAlgorithm, priceList.Count - start,
                priceList[start].RawTime, priceList[^1].RawTime, digest.ToString());
        }

        public PriceDataRS? Get(int pos) { 
            if (ring != null)
                return pos <= 0 && pos > -ring.Count ? new PriceDataRS(ring.Items[-pos]!) : null;
            // if (pos == 0) ===> get last price
            // if (pos == -1) ===> get price before last 
            // etc.
            int index = this.priceList.Count - 1 + pos;

            if (index < 0 || index >= this.priceList.Count) 
            { 
                return null; 
            }
            return new PriceDataRS(this.priceList[index]);
        }

    }
}


