#include <bits/stdc++.h>

#pragma GCC optimize("O3")

using namespace std;

typedef long long ll;
template<class T> void check_min(T &a, const T &b){ a = (a < b) ? a : b; }
template<class T> void check_max(T &a, const T &b){ a = (a > b) ? a : b; }
#define all(x) (x).begin(), (x).end()

const ll N = 100 + 3;
const ll INF = 1e9;
const ll D2 = 10000;

ll dp[N][N][N];
ll dp2[N][N];
vector<array<ll, 3>> v;
vector<array<ll, 3>> v2;
ll h;

ll sq(ll x){
    return x * x;
}

ll dist2(ll x, ll y, ll x2, ll y2){
    return sq(x - x2) + sq(y - y2);
}

ll calc_dp(ll l, ll r){
    v2.clear();
    for(ll i = l; i <= r; ++i)
        v2.push_back(v[i]);
    sort(all(v2), [&](auto l, auto r){
        return l[1] > r[1];
    });

    if(v2[0][1] < h || v2.back()[1] > 100){
        return 0;
    }

    ll n = v2.size();

    for(ll i = n; i <= n; ++i){
        for(ll j = 0; j < n; ++j){
            for(ll k = 0; k < n; ++k){
                ll &ans = dp[i][j][k];
                if(v2[j][1] <= 100 && v2[k][1] <= 100)
                    ans = 0;
                else
                    ans = -INF;
            }
        }
    }

    for(ll i = n - 1; i >= 0; --i){
        for(ll j = 0; j < i; ++j){
            for(ll k = 0; k < i; ++k){
                ll &ans = dp[i][j][k];
                ans = dp[i + 1][j][k];
                if(v2[i][1] != v2[j][1] && dist2(v2[j][0], v2[j][1], v2[i][0], v2[i][1]) <= D2)
                    check_max(ans, dp[i + 1][i][k] + v2[i][2]);
                if(v2[i][1] != v2[k][1] && dist2(v2[k][0], v2[k][1], v2[i][0], v2[i][1]) <= D2)
                    check_max(ans, dp[i + 1][j][i] + v2[i][2]);
            }
        }
    }

    ll ans = 0;
    for(ll i = 0; i < n; ++i)
        if(v2[i][1] >= h)
            check_max(ans, dp[i + 1][i][i] + v2[i][2]);
    return ans;
}

ll solve(vector<array<ll, 3>> _v, ll _h){
    h = _h;
    swap(v, _v);
    int n = v.size();
    sort(all(v));
    for(ll l = 0; l < n; ++l)
        for(ll r = l; r < n; ++r){
            dp2[l][r] = calc_dp(l, r);
        }

    for(ll l = 0; l < n; ++l){
        for(ll r = l; r < n; ++r){
            for(ll k = l; k <= r - 1; ++k){
                if(v[k][0] == v[k + 1][0])
                    continue;
                check_max(dp2[l][r], dp2[l][k] + dp2[k + 1][r]);
            }
        }
    }
    return dp2[0][n - 1];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    ll n, h;
    map<string, vector<array<ll, 3>>> v;
    cin >> n >> h;

    for(ll i = 0; i < n; ++i){
        ll x, y, val;
        cin >> x >> y;
        string color;
        cin >> color >> val;
        v[color].push_back({x, y, val});
    }

    ll ans = 0;
    for(auto [color, vec]: v){
        ans += solve(vec, h);
    }
    cout << ans << "\n";
}
/*
13 110
80 40 green 10
330 40 green 2
150 110 red 20
100 120 green 30
370 50 green 2
315 60 red 10
330 60 red 10
120 50 green 5
100 60 red 14
115 60 red 10
195 160 red 30
260 110 red 20
350 120 green 1





*/
