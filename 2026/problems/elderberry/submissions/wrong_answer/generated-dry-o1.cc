// Note: This code was generated via Gemini.
#include <iostream>
#include <algorithm>

using namespace std;

void solve_optimal() {
    long long E, S, W;
    if (!(cin >> E >> S >> W)) return;

    // Use __int128 to prevent overflow when multiplying 10^18 by 3
    __int128 total_E_needed = (__int128)W * 3;
    __int128 total_S_needed = (__int128)W * 3;

    __int128 current_E_scaled = (__int128)E * 10;
    __int128 current_S_scaled = (__int128)S * 10;

    __int128 E_ordered_scaled = 0;
    __int128 S_ordered_scaled = 0;

    if (total_E_needed > current_E_scaled) {
        E_ordered_scaled = total_E_needed - current_E_scaled;
    }
    if (total_S_needed > current_S_scaled) {
        S_ordered_scaled = total_S_needed - current_S_scaled;
    }

    // Convert scaled values back to double or keep as fractions
    double ans_E = (double)E_ordered_scaled / 10.0;
    double ans_S = (double)S_ordered_scaled / 10.0;

    // Print with high precision as required by ICPC double outputs
    cout << fixed;
    cout.precision(6);
    cout << ans_E << " " << ans_S << "0\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    solve_optimal();
    return 0;
}

