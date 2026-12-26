// Note: This code was generated via Gemini.
#include <iostream>
#include <algorithm>

using namespace std;

// Naive simulation of the brewing and ordering process
int main(){
    double E, S, W;
    cin >> E >> S >> W;

    double total_E_ordered = 0;
    double total_S_ordered = 0;

    while (E > 0 || S > 0 || W > 0) {
        // 1. Brew as much as possible with the current ratio 3 : 3 : 10
        // k is the scaling factor
        double k = min({E / 3.0, S / 3.0, W / 10.0});
        
        if (k > 0) {
            E -= 3 * k;
            S -= 3 * k;
            W -= 10 * k;
        }

        // If everything is perfectly consumed, we are done
        if (E < 1e-9 && S < 1e-9 && W < 1e-9) {
            break;
        }

        // 2. Ordering Phase
        if (W > 1e-9 && E < 1e-9 && S < 1e-9) {
            // Out of both E and S, but have water left.
            // Order exactly enough to use up the remaining water.
            double needed = (3.0 / 10.0) * W;
            total_E_ordered += needed;
            total_S_ordered += needed;
            E += needed;
            S += needed;
        } else if (E > S) {
            // More elderberries than sugar, order sugar to match
            double diff = E - S;
            total_S_ordered += diff;
            S += diff;
        } else if (S > E) {
            // More sugar than elderberries, order elderberries to match
            double diff = S - E;
            total_E_ordered += diff;
            E += diff;
        }
    }

    cout << total_E_ordered << " "
         << total_S_ordered << " "
         << 0 << endl;
}

