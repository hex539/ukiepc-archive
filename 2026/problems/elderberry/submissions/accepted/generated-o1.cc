// Note: This code was generated via Gemini.
#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

void solve_optimal() {
    long double E, S, W;
    if (!(cin >> E >> S >> W)) return;

    // Use __int128 to maintain absolute precision without double rounding issues at 10^18
    // We scale everything by 30 to make division exact (LCM of 3 and 10 is 30)
    // Scale target ratios: 3x -> 90x, 10x -> 300x
    __int128 E_scaled = (__int128)E * 10; // E / 3 * 30
    __int128 S_scaled = (__int128)S * 10; // S / 3 * 30
    __int128 W_scaled = (__int128)W * 3;  // W / 10 * 30

    // Find the maximum scaled value which dictates the total recipe size
    __int128 max_scaled = max({E_scaled, S_scaled, W_scaled});

    // Calculate final needed amounts scaled
    // To match max_scaled: 
    // target E = max_scaled * 3 / 30 = max_scaled / 10
    // target W = max_scaled * 10 / 30 = max_scaled / 3
    double target_E = (double)max_scaled / 10.0;
    double target_S = (double)max_scaled / 10.0;
    double target_W = (double)max_scaled / 3.0;

    double E_ordered = target_E - E;
    double S_ordered = target_S - S;
    double W_ordered = target_W - W;

    // Clean up negative zero representation if any floating point precision boundaries arise
    if (E_ordered < 1e-9) E_ordered = 0.0;
    if (S_ordered < 1e-9) S_ordered = 0.0;
    if (W_ordered < 1e-9) W_ordered = 0.0;

    cout << fixed << setprecision(6) 
         << E_ordered << " " << S_ordered << " " << W_ordered << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    solve_optimal();
    return 0;
}

