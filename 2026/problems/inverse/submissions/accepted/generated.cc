// Note: This code was generated via Gemini.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    cin >> n;

    vector<pair<long long,int>> factors;
    long long temp = n;
    for (long long p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            int e = 0;
            while (temp % p == 0) { e++; temp /= p; }
            factors.push_back({p, 2 * e});
        }
    }
    if (temp > 1) factors.push_back({temp, 2});

    vector<long long> divs = {1};
    for (auto& [p, maxE] : factors) {
        int sz = divs.size();
        long long pw = 1;
        for (int e = 1; e <= maxE; e++) {
            pw *= p;
            for (int i = 0; i < sz; i++) divs.push_back(divs[i] * pw);
        }
    }

    long long best_x = 0;
    for (long long d : divs) if (d < n) best_x = max(best_x, d);
    long long y = (n * n) / best_x;

    cout << best_x + n << " " << y + n << "\n";
}
