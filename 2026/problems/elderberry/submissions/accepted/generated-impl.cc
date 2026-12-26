// Note: This code was generated via Gemini.
#include <iostream>
#include <algorithm>
#include <iomanip>

using namespace std;

int main(){
    long double E, S, W;
    if (!(cin >> E >> S >> W)) return -1;

    double total_E_ordered = 0;
    double total_S_ordered = 0;
    double total_W_ordered = 0;

    while (E > 1e-9 || S > 1e-9 || W > 1e-9) {
        // Brew using the strict 3 : 3 : 10 ratio
        double k = min({E / 3.0, S / 3.0, W / 10.0});
        
        if (k > 1e-9) {
            E -= 3 * k;
            S -= 3 * k;
            W -= 10 * k;
        }

        if (E < 1e-9 && S < 1e-9 && W < 1e-9) break;

        // Ordering phase: identify what is missing to utilize what we have left
        if (W > 1e-9 && E < 1e-9 && S < 1e-9) {
            double req = (3.0 / 10.0) * W;
            total_E_ordered += req; E += req;
            total_S_ordered += req; S += req;
        } 
        else if (E > 1e-9 && S > 1e-9 && W < 1e-9) {
            double req_W = (10.0 / 3.0) * max(E, S);
            total_W_ordered += req_W; W += req_W;
        }
        else if (E > S) {
            double diff = E - S;
            total_S_ordered += diff; S += diff;
        } 
        else if (S > E) {
            double diff = S - E;
            total_E_ordered += diff; E += diff;
        }
    }

    cout << fixed << setprecision(6) 
         << total_E_ordered << " " << total_S_ordered << " " << total_W_ordered << "\n";
}

