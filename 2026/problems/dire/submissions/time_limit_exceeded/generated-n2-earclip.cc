// Note: This code was generated via Gemini.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Pt {
  ll x;
  ll y;
};

// cross(A-O, B-O) — exact integer orientation predicate
static inline ll cross3(const Pt& O, const Pt& A, const Pt& B) {
  return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}
static inline bool same(const Pt& a, const Pt& b) { return a.x == b.x && a.y == b.y; }

// ---------------- 1. Ear-clipping triangulation (polygon must be CCW) --------
static bool inTri(const Pt& p, const Pt& a, const Pt& b, const Pt& c) {
  // inclusive test: a vertex lying ON an edge also blocks the ear (safer)
  return cross3(a, b, p) >= 0 && cross3(b, c, p) >= 0 && cross3(c, a, p) >= 0;
}

vector<array<int,3>> triangulate(const vector<Pt>& P) {
  int n = (int)P.size();
  vector<int> nxt(n), prv(n);
  for (int i = 0; i < n; i++) { nxt[i] = (i + 1) % n; prv[i] = (i + n - 1) % n; }

  vector<array<int,3>> tris;
  tris.reserve(n - 2);
  int remaining = n, cur = 0, guard = 0;

  while (remaining > 3) {
    int a = prv[cur], b = cur, c = nxt[cur];
    bool ear = cross3(P[a], P[b], P[c]) > 0;       // convex corner
    if (ear) {
      for (int v = nxt[c]; v != a; v = nxt[v])     // skips a, b, c
        if (inTri(P[v], P[a], P[b], P[c])) { ear = false; break; }
    }
    if (ear) {
      tris.push_back({a, b, c});           // CCW by construction
      nxt[a] = c; prv[c] = a;
      remaining--; cur = a; guard = 0;
    } else {
      cur = nxt[cur];
      if (++guard > remaining) return {};      // not a simple polygon
    }
  }
  tris.push_back({prv[cur], cur, nxt[cur]});
  return tris;
}

// ---------------- 2. Funnel / string pulling ---------------------------------
// Convention (see derivation below): funnel opens CCW from R-direction to L-direction.
vector<Pt> funnel(const vector<Pt>& pl, const vector<Pt>& pr) {
  int m = (int)pl.size();
  vector<Pt> path;
  Pt apex = pl[0], L = apex, R = apex;
  int apexI = 0, lI = 0, rI = 0;
  path.push_back(apex);

  for (int i = 1; i < m; i++) {
    Pt nl = pl[i], nr = pr[i];

    // ---- right side ----
    if (same(R, apex) || cross3(apex, R, nr) >= 0) {     // nr tightens
      if (same(L, apex) || cross3(apex, nr, L) >= 0) {   // ...without crossing L
        R = nr; rI = i;
      } else {                       // right crossed left
        path.push_back(L);
        apex = L; apexI = lI;
        L = R = apex; lI = rI = apexI;
        i = apexI; continue;               // restart scan
      }
    }
    // ---- left side ----
    if (same(L, apex) || cross3(apex, nl, L) >= 0) {     // nl tightens
      if (same(R, apex) || cross3(apex, R, nl) >= 0) {   // ...without crossing R
        L = nl; lI = i;
      } else {                       // left crossed right
        path.push_back(R);
        apex = R; apexI = rI;
        L = R = apex; lI = rI = apexI;
        i = apexI; continue;
      }
    }
  }
  if (!same(path.back(), pl[m - 1])) path.push_back(pl[m - 1]);
  return path;
}

// ---------------- 3. Driver: shortest path between vertices s and t ----------
vector<Pt> shortestPath(vector<Pt> P, int s, int t) {
  int n = (int)P.size();

  // normalize to CCW (remap s,t if reversed)
  ll area2 = 0;
  for (int i = 0; i < n; i++) {
    int j = (i + 1) % n;
    area2 += P[i].x * P[j].y - P[j].x * P[i].y;
  }
  if (area2 < 0) {
    reverse(P.begin(), P.end());
    s = n - 1 - s; t = n - 1 - t;
  }
  if (s == t) return {P[s]};

  auto tris = triangulate(P);
  if (tris.empty()) return {};          // degenerate / non-simple input
  int T = (int)tris.size();

  // --- dual graph (a TREE for a simple polygon) ---
  unordered_map<ll,int> owner;
  owner.reserve(T * 4);
  vector<vector<int>> g(T);
  auto key = [&](int u, int v) { if (u > v) swap(u, v); return (ll)u * n + v; };
  for (int i = 0; i < T; i++)
    for (int k = 0; k < 3; k++) {
      ll e = key(tris[i][k], tris[i][(k + 1) % 3]);
      auto it = owner.find(e);
      if (it == owner.end()) owner[e] = i;
      else { g[i].push_back(it->second); g[it->second].push_back(i); }
    }

  // --- locate s and t (they are vertices, so any incident triangle works) ---
  int ts = -1, tt = -1;
  for (int i = 0; i < T && (ts < 0 || tt < 0); i++)
    for (int k = 0; k < 3; k++) {
      if (tris[i][k] == s && ts < 0) ts = i;
      if (tris[i][k] == t && tt < 0) tt = i;
    }

  // --- BFS the tree to get the sleeve ---
  vector<int> par(T, -2);
  queue<int> q; q.push(ts); par[ts] = -1;
  while (!q.empty()) {
    int u = q.front(); q.pop();
    if (u == tt) break;
    for (int v : g[u]) if (par[v] == -2) { par[v] = u; q.push(v); }
  }
  vector<int> sleeve;
  for (int v = tt; v != -1; v = par[v]) sleeve.push_back(v);
  reverse(sleeve.begin(), sleeve.end());

  auto sharedEdge = [&](int A, int B, int& u, int& v) {
    vector<int> c;
    for (int a : tris[A]) for (int b : tris[B]) if (a == b) c.push_back(a);
    u = c[0]; v = c[1];
  };

  // --- CRITICAL: trim portals incident to s (front) and t (back) -----------
  // Removes degenerate zero-width portals in the vertex fans around s and t.
  int u, v;
  while (sleeve.size() > 1) {
    sharedEdge(sleeve[0], sleeve[1], u, v);
    if (u == s || v == s) sleeve.erase(sleeve.begin()); else break;
  }
  while (sleeve.size() > 1) {
    sharedEdge(sleeve[sleeve.size()-2], sleeve.back(), u, v);
    if (u == t || v == t) sleeve.pop_back(); else break;
  }
  if (sleeve.size() == 1) return {P[s], P[t]};  // same triangle → straight line

  // --- build the oriented portal list --------------------------------------
  vector<Pt> pl, pr;
  pl.push_back(P[s]); pr.push_back(P[s]);
  for (size_t i = 0; i + 1 < sleeve.size(); i++) {
    sharedEdge(sleeve[i], sleeve[i+1], u, v);
    const auto& tr = tris[sleeve[i]];       // CCW triangle we are leaving
    for (int k = 0; k < 3; k++) {
      int x = tr[k], y = tr[(k + 1) % 3];
      if ((x == u && y == v) || (x == v && y == u)) {
        pl.push_back(P[y]);         // exiting through x→y  ⇒  left = y
        pr.push_back(P[x]);         //              right = x
        break;
      }
    }
  }
  pl.push_back(P[t]); pr.push_back(P[t]);

  return funnel(pl, pr);
}

int main() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  if (!(cin >> n)) return 0;

  // 1-indexed vertex ids
  int s, t; cin >> s >> t; --s, --t;

  vector<Pt> P(n);
  for (auto& p : P) cin >> p.x >> p.y;

  auto path = shortestPath(P, s, t);
  double len = 0;
  for (size_t i = 1; i < path.size(); i++) {
    double dx = path[i].x - path[i-1].x, dy = path[i].y - path[i-1].y;
    len += sqrt(dx*dx + dy*dy);
  }
//  cout << path.size() << "\n";
//  for (auto& p : path) cout << p.x << " " << p.y << "\n";
  cout << fixed << setprecision(9) << len << "\n";
}

