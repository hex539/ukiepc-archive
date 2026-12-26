// Note: This code was generated via Gemini.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<string> w(n);
    array<long long, 26> freq{};
    freq.fill(0);

    for (int i = 0; i < n; i++) {
        cin >> w[i];
        for (char c : w[i]) freq[c - 'a']++;
    }

    // Order letters by descending frequency.
    array<int, 26> idx{};
    iota(idx.begin(), idx.end(), 0);
    stable_sort(idx.begin(), idx.end(),
                [&](int a, int b) { return freq[a] > freq[b]; });

    array<bool, 26> keep{};
    keep.fill(false);
    int rep = -1;
    for (int i = 0; i < min(k, 26); i++) {
        keep[idx[i]] = true;
        if (rep == -1) rep = idx[i];
    }
    if (rep == -1) rep = 0;

    // Rewrite the text.
    string out;
    for (int i = 0; i < n; i++) {
        if (i) out += ' ';
        for (char c : w[i])
            out += keep[c - 'a'] ? c : char('a' + rep);
    }
    cout << out << '\n';
    return 0;
}

