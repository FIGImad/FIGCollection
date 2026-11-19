#include <algorithm>
#include <cmath>
#include <cstdint>
#include <climits>

struct Account {
    double capital, multiplier, commission, slippage, fraction;
    int contracts, force_close;
    double equity, peak, realized, unrealized, fees, entry, entry_signal;
    int side, quantity, open;
    std::int64_t entry_time;
};
struct Closed {
    std::int64_t entry_time;
    double entry, exit, gross, fees, signal;
    int quantity, side, reason;
};
// A final reversal can realize two trades on the same bar.
extern "C" __declspec(dllexport) int fig_account(Account* a, std::int64_t time, double high, double low,
    double close, double signal, int final, Closed* trades) noexcept {
    const int side = (signal > 0) - (signal < 0);
    int count = 0;
    auto close_trade = [&](int reason) {
        const double exit = close - a->side * a->slippage;
        const double gross = (exit - a->entry) * a->side * a->quantity * a->multiplier;
        trades[count++] = {a->entry_time, a->entry, exit, gross, 2.0 * a->quantity * a->commission,
            a->entry_signal, a->quantity, a->side, reason};
        a->realized += gross;
        a->fees += a->quantity * a->commission;
        a->open = 0;
    };
    if (a->open && side != a->side) close_trade(side == 0 ? 0 : 1);
    if (!a->open && side != 0) {
        int quantity = a->contracts;
        if (!quantity) {
            const double hlc = (high + low + close) / 3;
            if (!std::isfinite(hlc) || hlc <= 0) return -1;
            const double sized = std::ceil(a->capital * a->fraction / a->multiplier / hlc);
            if (!std::isfinite(sized) || sized < 1 || sized > INT_MAX) return -2;
            quantity = static_cast<int>(sized);
        }
        a->entry_signal = signal;
        a->side = side;
        a->quantity = quantity;
        a->entry = close + side * a->slippage;
        a->entry_time = time;
        a->fees += quantity * a->commission;
        a->open = 1;
    }
    if (a->open && final && a->force_close) close_trade(2);
    a->unrealized = a->open ? (close - a->entry) * a->side * a->quantity * a->multiplier : 0;
    a->equity = a->capital + a->realized + a->unrealized - a->fees;
    a->peak = std::max(a->peak, a->equity);
    return count;
}
