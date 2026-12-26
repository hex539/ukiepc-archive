// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

using namespace std;

void solve() {
    int t, s;
    if (!(cin >> t >> s)) return;

    vector<long long> d(t);
    for (int i = 0; i < t; ++i) {
        cin >> d[i];
    }
    // O(t log t) sorting dominates total runtime
    sort(d.begin(), d.end());

    const int max_blocks = s - t + 1;
    long long min_scaled_time = -1;

    auto update_best = [&](long long v) {
        if (min_scaled_time == -1 || v < min_scaled_time) {
            min_scaled_time = v;
        }
    };

    // Case 1: All tasks run on isolated 100% processors (c1 = t, b = 0, c3 = 0)
    if (t <= max_blocks) {
        update_best(3LL * d[t - 1]);
    }

    // Case 2: b >= 1. Evaluated in O(t) total steps using b = b_max(c1)
    for (int c1 = 0; c1 <= min(t - 2, max_blocks - 1); ++c1) {
        int b = min((t - c1) / 2, max_blocks - c1);
        if (b < 1) continue;

        int c2 = 2 * b;
        int c3 = t - c1 - c2;

        long long current_v = 0;
        if (c3 > 0) {
            current_v = max(current_v, 10LL * d[c3 - 1]);       // Monotonically non-decreasing
        }
        if (c2 > 0) {
            current_v = max(current_v, 5LL * d[t - c1 - 1]);    // Monotonically non-increasing
        }
        if (c1 > 0) {
            current_v = max(current_v, 3LL * d[t - 1]);         // Invariant floor
        }

        update_best(current_v);
    }

    cout << fixed << setprecision(9) << (static_cast<double>(min_scaled_time) / 3.0) << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    solve();

    return 0;
}

