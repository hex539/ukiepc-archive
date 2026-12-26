#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
const int NMAX = 105;
// mt19937 g(chrono::high_resolution_clock::now().time_since_epoch().count());

struct Point {
    int x = 0, y = 0, v = 0, id = 0;
    Point() {;}
    Point(int _x, int _y, int _v) {x = _x, y = _y; v = _v;}
};

int H;
int dp[NMAX][NMAX];
int can[NMAX][NMAX];
int M, mtx[NMAX][NMAX];
vector<int> reach[NMAX];
vector<int> oth[NMAX];

int solve_dp(vector<Point> points) {
    ++M;
    sort(begin(points), end(points), [&](Point &a, Point &b) {return a.y < b.y;});
    int N = points.size();
    if(N == 3) {
        N++;
        N--;
    }
    vector<int> inv(N, 0);
    for(int i = 0; i < points.size(); i++)
        inv[ points[i].id ] = i;
    int ans = 0;
    vector<int> low;
    for(int i = 0; i < N; i++)  oth[i].clear();
    for(int i = 0; i < N; i++)
        if(points[i].y <= 100)
            low.push_back(i);

    for(int i = 0; i < low.size(); i++)
        for(int j = i + 1; j < low.size(); j++) {
            int x = low[i], y = low[j];
            oth[ x ].push_back( y );
            oth[ x ].push_back( y);
            dp[x][y] = points[x].v + points[y].v;
            mtx[x][y] = M;
        }

    for(int i = 0; i < N; i++) {
        int id = points[i].id;
        if(points[i].y >= H) {
            for(int j = 0; j < reach[id].size(); j++)
                for(int k = j + 1; k < reach[id].size(); k++) {
                    int jj = reach[id][j], kk = reach[id][k];
                    int ix = inv[jj], iy = inv[kk];
                    if(ix > iy) swap(ix, iy);
                    if(mtx[ ix ][iy] == M) {
                        ans = max(ans, dp[ix][iy] + points[i].v);
                    }
                }
        }

        for(auto j: reach[id]) {
            int jid = inv[j];
            for(auto k: oth[jid]) {
                if(k ==i)   continue;
                int vl;
                if(jid < k) vl = dp[jid][k];
                else vl = dp[k][jid];

                vl += points[i].v;
                int x = i, y = k;
                if(x > y)   swap(x, y);
                if(mtx[x][y] != M) {
                    mtx[x][y] = M;
                    dp[x][y] = vl;
                    oth[x].push_back(y);
                    oth[y].push_back(x);
                } else {
                    dp[x][y] = max(dp[x][y], vl);
                }
            }
        }
    }

    return ans;
}

int solve(vector<Point> points) {
    int N = points.size();
    sort(begin(points), end(points), [&](Point &a, Point &b) { return a.x < b.x; });

    for(int i = 0; i < N; i++)
        for(int j = 0; j < N; j++) {
            if(points[i].y > points[j].y) {
                int x = points[i].x, y = points[i].y;
                int a = points[j].x , b = points[j].y;
                if(1LL * (a - x) * (a - x) + 1LL * (b - y) * (b - y) <= 10000LL) {
                    can[i][j] = 1;
                }
            }
        }
    vector<int> dp(N, 0);
    for(int i = 0; i < N; i++) {
        int last = i == 0 ? 0 : dp[i - 1];
        vector<Point> now;
        for(int j = i; j < N; j++) {
            now.push_back(points[j]);
            now.back().id = j - i;
            reach[j - i].clear();
            for(int k = j - 1; k >= i; k--) {
                if(can[j][k]) {
                    reach[j - i].push_back(k - i);
                }
                if(can[k][j]) {
                    reach[k - i].push_back(j - i);
                }
            }
            int ans = solve_dp(now);
            dp[j] = max(dp[j], ans + last);
        }
    }
    return dp[N - 1];
}


void solve_test() {
    int N;
    cin >> N >> H;
    map<string, vector<Point>> mp;
    for(int i = 0; i < N; i++) {
        int x, y, v;
        string name;
        cin >> x >> y >> name >> v;
        if(!mp.count(name)) mp[name] = vector<Point>();
        mp[name].push_back(Point(x, y, v));
    }
    int ans = 0;
    for(auto [name, color]: mp) {
        auto s = solve(color);
        ans += s;
    }
    printf("%d\n", ans);
}

int main() {
#ifdef USEFOPEN
    freopen("1.in", "r", stdin);
    //freopen("1.out", "w", stdout);
#endif

    cin.sync_with_stdio(false); cin.tie(0);

    int T = 1;
//    scanf("%d", &T);
    for(int t = 1; t <= T; t++) {
        //printf("Case #%d: ", t);
        solve_test();
    }

    return 0;
}
