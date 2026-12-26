///O(n**2), dar dfs->bfs e brute force: apelez bfs numai din nodurile din care are sens(e.g. marcate in switches[]).
#include <bits/stdc++.h>
#define aaa system("read -r -p \"Press enter to continue...\" key");
#define dbg(x) std::cerr<<(#x)<<": "<<(x)<<'\n',aaa
#define dbga(x,n) std::cerr<<(#x)<<"[]: ";for(int _=0;_<n;_++)std::cerr<<x[_]<<' ';std::cerr<<'\n',aaa
#define dbgs(x) std::cerr<<(#x)<<"[stl]: ";for(auto _:x)std::cerr<<_<<' ';std::cerr<<'\n',aaa
#define dbgp(x) std::cerr<<(#x)<<": "<<x.first<<' '<<x.second<<'\n',aaa
#define dbgsp(x) std::cerr<<(#x)<<"[stl pair]:\n";for(auto _:x)std::cerr<<_.first<<' '<<_.second<<'\n';aaa
 
const int maxn = 100'000, inf = (1 << 30) - 1;
std::vector<int> g[maxn];
int df_index = 0, df_time = 0;
int df_poz[maxn], tata[maxn], subtree_size[maxn], depth[maxn];
std::pair<int, int> df_times[maxn];
bool switches[maxn]; ///nodurile din care avem voie sa schimbam din bfs in dfs (sau invers), e.g. toti ancestorii lui k.
 
void dfs(int nod, int t) {
    tata[nod] = t;
    if (t != -1) depth[nod] = 1 + depth[t];
    df_poz[nod] = df_index++;
    df_times[nod].first = df_time++;
    for (int nn: g[nod]) if (nn != t) dfs(nn, nod);
    df_times[nod].second = df_time++;
}
 
///am nevoie de subtree_size doar ca sa determin indexul lui k in bfs(z). astfel calculez subtree_size doar pana la depth[k].
void dfs_subtree_k(int k, int nod, int t) {
    subtree_size[nod] = 1;
 
    for (int nn: g[nod]) {
        if (nn != t && depth[nod] < depth[k]) {
            dfs_subtree_k(k, nn, nod);
            subtree_size[nod] += subtree_size[nn]; 
        }
    }
}

///bfs din z. tatal lui z e t. intoarce poz lui k in bfs(z).
int bfs_from(int n, int k, int z, int t) {
    std::vector<int> qu_index(n, inf);
 
    std::queue<int> qu;
    qu.push(z);
    qu_index[z] = 1;
 
    int qi = 2;
    while (!qu.empty()) {
        int nod = qu.front(); qu.pop();
        for (int nn: g[nod]) {
            if (nn != t && qu_index[nn] == inf) {
                qu.push(nn);
                qu_index[nn] = qi++;
                if (nn == k) return qu_index[k];
            }
        }
    }
 
    return qu_index[k];
}
 
int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(0); std::cout.tie(0);
    
    int n, k; std::cin >> n >> k;
    k--;
 
    for (int i = 0; i < n-1; i++) {
        int a, b; std::cin >> a >> b;
        a--; b--;
        g[a].push_back(b);
        g[b].push_back(a);
    }
 
    dfs(0, -1);
    dfs_subtree_k(k, 0, -1);

    {
        int tmp = k;
        while (tmp != -1) {
            switches[tmp] = true;
            tmp = tata[tmp];
        }
    }
 
    int z = k, ans_dfs_bfs = inf;

    for (int i = 0; i < n; i++) {
        if (switches[i]) {
            ans_dfs_bfs = std::min(ans_dfs_bfs, df_poz[i] + bfs_from(n, k, i, tata[i]));
        }
    }
  
    int ans_bfs_dfs = inf, bfs_iter = 0;
    std::queue<int> qu;
    qu.push(0);
 
    while (!qu.empty()) {
        int nod = qu.front(); qu.pop();
        bfs_iter++;
 
        if (switches[nod]) {
            ans_bfs_dfs = std::min(ans_bfs_dfs, bfs_iter + df_poz[k] - df_poz[nod]);
        }
 
        for (int nn: g[nod]) {
            if (nn != tata[nod]) qu.push(nn);
        }
    }
 
    std::cout << ans_bfs_dfs << '\n' << ans_dfs_bfs << '\n';
 
    return 0;
}
