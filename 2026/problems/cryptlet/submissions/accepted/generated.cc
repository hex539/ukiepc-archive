// Note: This code was generated via Gemini.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    string in;
    { char buf[1 << 16]; size_t k;
      while ((k = fread(buf, 1, sizeof buf, stdin)) > 0) in.append(buf, k); }

    size_t w = 0;
    for (char c : in) if (!isspace((unsigned char)c)) in[w++] = c;
    in.resize(w);

    size_t p = in.find('+'), q = in.find('=');
    string_view S(in);
    string_view V[3] = { S.substr(0, p), S.substr(p + 1, q - p - 1), S.substr(q + 1) };
    int sgn[3] = { 1, 1, -1 };

    const ll MD[2] = { 1000000007LL, 998244353LL };
    ll coef[2][5] = {};
    for (int m = 0; m < 2; ++m) {
        for (int t = 0; t < 3; ++t) {
            ll pw = 1;
            for (size_t i = V[t].size(); i-- > 0; ) {
                int l = V[t][i] - 'a';
                coef[m][l] = (coef[m][l] + sgn[t] * pw % MD[m] + MD[m]) % MD[m];
                pw = pw * 10 % MD[m];
            }
        }
    }

    size_t L = max({ V[0].size(), V[1].size(), V[2].size() });
    auto at = [&](string_view s, size_t i) -> int {
        return i < s.size() ? (int)(s[s.size() - 1 - i] - 'a') : -1;
    };
    auto exact = [&](int d[5]) -> bool {
        ll carry = 0;
        for (size_t i = 0; i < L; ++i) {
            ll v = carry; int t;
            if ((t = at(V[0], i)) >= 0) v += d[t];
            if ((t = at(V[1], i)) >= 0) v += d[t];
            if ((t = at(V[2], i)) >= 0) v -= d[t];
            if (((v % 10) + 10) % 10) return false;
            carry = v / 10;
        }
        return carry == 0;
    };

    int d[5];
    for (d[0] = 0; d[0] < 10; ++d[0])
    for (d[1] = 0; d[1] < 10; ++d[1]) { if (d[1] == d[0]) continue;
    for (d[2] = 0; d[2] < 10; ++d[2]) { if (d[2] == d[0] || d[2] == d[1]) continue;
    for (d[3] = 0; d[3] < 10; ++d[3]) { if (d[3] == d[0] || d[3] == d[1] || d[3] == d[2]) continue;
    for (d[4] = 0; d[4] < 10; ++d[4]) { if (d[4] == d[0] || d[4] == d[1] || d[4] == d[2] || d[4] == d[3]) continue;
        bool ok = true;
        for (int m = 0; m < 2 && ok; ++m) {
            ll v = 0;
            for (int l = 0; l < 5; ++l) v = (v + coef[m][l] * d[l]) % MD[m];
            if (v) ok = false;
        }
        if (ok && exact(d)) { printf("%d%d%d%d%d\n", d[0], d[1], d[2], d[3], d[4]); return 0; }
    }}}}
    puts("impossible");
}

