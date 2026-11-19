using System.Runtime.InteropServices;
namespace FIGSignalBacktest;

public sealed partial class Ledger
{
    [StructLayout(LayoutKind.Sequential)]
    private struct Account
    {
        public double Capital, Multiplier, Commission, Slippage, Fraction;
        public int Contracts, ForceClose;
        public double Equity, Peak, Realized, Unrealized, Fees, Entry, EntrySignal;
        public int Side, Quantity, Open;
        public long EntryTime;
    }
    [StructLayout(LayoutKind.Sequential)]
    private struct Closed
    {
        public long EntryTime;
        public double Entry, Exit, Gross, Fees, Signal;
        public int Quantity, Side, Reason;
    }
    private Account account = new() { Capital = options.Capital, Multiplier = options.Multiplier,
        Commission = options.Commission, Slippage = options.Slippage, Fraction = options.QuantityPct,
        Contracts = options.Quantity, ForceClose = options.ForceClose ? 1 : 0, Peak = options.Capital, Equity = options.Capital };
    [DllImport("FIGSignalBacktest.exe")]
    private static extern unsafe int fig_account(ref Account account, long time, double high, double low,
        double close, double signal, int final, Closed* trades);
    private unsafe int AccountBar(Price bar, double signal, bool final)
    {
        Closed* trades = stackalloc Closed[2];
        int count = fig_account(ref account, bar.Time, bar.High, bar.Low, bar.Close, signal, final ? 1 : 0, trades);
        if (count < 0) throw new InvalidDataException(count == -1 ? "EFS sizing requires positive finite HLC3" : "EFS quantity outside supported range");
        for (int i = 0; i < count; i++)
        {
            ref var t = ref trades[i];
            Trades.Add(new(t.EntryTime, bar.Time, t.Entry, t.Exit, t.Gross, t.Fees,
                t.Reason switch { 0 => "SIGNAL", 1 => "REVERSAL", _ => "END_OF_DATA" }, t.Quantity, t.Side, t.Signal));
        }
        Equity = account.Equity; Peak = account.Peak; Realized = account.Realized; Unrealized = account.Unrealized;
        Fees = account.Fees; Entry = account.Entry; EntryTime = account.EntryTime;
        Open = account.Open != 0; Side = account.Side; Quantity = account.Quantity;
        return count;
    }
}
