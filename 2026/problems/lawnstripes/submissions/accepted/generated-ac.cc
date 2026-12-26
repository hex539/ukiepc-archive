// Note: This code was generated via Gemini.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, r0, c0;
    if (scanf("%d %d %d", &n, &r0, &c0) != 3) return 0;
    --r0; --c0;
    vector<string> g(n);
    for (auto &s : g) { char buf[256]; scanf("%s", buf); s = buf; }

    const int DR[4] = {0, 0, -1, 1};      // l, r, u, d
    const int DC[4] = {-1, 1, 0, 0};
    const char CH[4] = {'l', 'r', 'u', 'd'};
    auto di = [](char c) { return c == 'l' ? 0 : c == 'r' ? 1 : c == 'u' ? 2 : 3; };
    auto opp = [](int d) { return d ^ 1; };               // l<->r, u<->d

    int N = n * n;
    auto id = [&](int r, int c) { return r * n + c; };
    vector<int> dirOf(N), f(N, -1);
    for (int r = 0; r < n; ++r)
        for (int c = 0; c < n; ++c) {
            int v = id(r, c), d = di(g[r][c]);
            dirOf[v] = d;
            int nr = r + DR[d], nc = c + DC[d];
            if (0 <= nr && nr < n && 0 <= nc && nc < n) f[v] = id(nr, nc);
        }

    auto pred = [&](int v) {                              // cell "behind" v
        int r = v / n, c = v % n, d = dirOf[v];
        int pr = r - DR[d], pc = c - DC[d];
        return (0 <= pr && pr < n && 0 <= pc && pc < n) ? id(pr, pc) : -1;
    };
    auto okTerm = [&](int E) { int p = pred(E); return p >= 0 && f[p] == E; };

    vector<int> off;
    for (int v = 0; v < N; ++v) if (f[v] < 0) off.push_back(v);
    if (off.size() > 1) { puts("impossible"); return 0; }

    int E = -1;
    if (off.size() == 1) {
        if (okTerm(off[0])) E = off[0];
    } else {                                              // E must lie on a cycle
        vector<int> state(N, 0), pos(N, -1);
        vector<char> onCyc(N, 0);
        for (int s = 0; s < N; ++s) {
            if (state[s]) continue;
            vector<int> path;
            int v = s;
            while (state[v] == 0) { state[v] = 1; pos[v] = path.size(); path.push_back(v); v = f[v]; }
            if (state[v] == 1)
                for (size_t i = pos[v]; i < path.size(); ++i) onCyc[path[i]] = 1;
            for (int u : path) state[u] = 2;
        }
        for (int v = 0; v < N && E < 0; ++v) if (onCyc[v] && okTerm(v)) E = v;
    }
    if (E < 0) { puts("impossible"); return 0; }

    vector<vector<int>> ch(N);                            // in-tree children
    for (int v = 0; v < N; ++v) if (v != E && f[v] >= 0) ch[f[v]].push_back(v);

    vector<char> vis(N, 0); vector<int> stk{E}; vis[E] = 1; int cnt = 1;
    while (!stk.empty()) {
        int v = stk.back(); stk.pop_back();
        for (int c : ch[v]) if (!vis[c]) { vis[c] = 1; ++cnt; stk.push_back(c); }
    }
    if (cnt != N) { puts("impossible"); return 0; }               // unreachable cells / extra cycle

    int p = pred(E);                                      // must be visited last
    iter_swap(find(ch[E].begin(), ch[E].end(), p), ch[E].end() - 1);

    vector<int> steps;
    for (int cur = id(r0, c0); cur != E; cur = f[cur]) steps.push_back(dirOf[cur]);

    vector<int> idx(N, 0); stk.assign(1, E);              // iterative Euler tour
    while (!stk.empty()) {
        int v = stk.back();
        if (idx[v] < (int)ch[v].size()) {
            int c = ch[v][idx[v]++];
            steps.push_back(opp(dirOf[c]));               // v -> c
            stk.push_back(c);
        } else {
            stk.pop_back();
            if (!stk.empty()) steps.push_back(dirOf[v]);  // v -> parent (last exit)
        }
    }

    vector<pair<int, char>> mv;                           // compress runs
    for (size_t i = 0; i < steps.size();) {
        size_t j = i;
        while (j < steps.size() && steps[j] == steps[i]) ++j;
        mv.emplace_back((int)(j - i), CH[steps[i]]);
        i = j;
    }
    printf("%d\n", (int)mv.size());
    for (auto &m : mv) printf("%d %c\n", m.first, m.second);
    return 0;
}

