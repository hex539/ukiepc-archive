// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <queue>
#include <array>

using namespace std;

struct Point {
    long long x, y;
};

Point operator-(Point a, Point b) { return {a.x - b.x, a.y - b.y}; }
long long cross(Point a, Point b) { return a.x * b.y - a.y * b.x; }
long long orient(Point a, Point b, Point c) { return cross(b - a, c - a); }
double dist(Point a, Point b) { return hypot(a.x - b.x, a.y - b.y); }
bool same_point(Point a, Point b) { return a.x == b.x && a.y == b.y; }

// Check if p lies inside or on the boundary of CCW triangle (a, b, c)
bool in_triangle(Point p, Point a, Point b, Point c) {
    return orient(a, b, p) >= 0 && orient(b, c, p) >= 0 && orient(c, a, p) >= 0;
}

// Ear test for vertex i
bool is_ear(int i, const vector<int>& prv, const vector<int>& nxt, const vector<Point>& pts) {
    int p = prv[i], q = nxt[i];
    if (orient(pts[p], pts[i], pts[q]) <= 0) return false;
    for (int v = nxt[q]; v != p; v = nxt[v]) {
        if (in_triangle(pts[v], pts[p], pts[i], pts[q])) return false;
    }
    return true;
}

struct Portal {
    int left, right;
};

struct EdgeEntry {
    int u, v, tri;
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, a, b;
    if (!(cin >> n >> a >> b)) return 0;
    a--; b--; // Convert to 0-based indexing

    vector<Point> pts(n);
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].x >> pts[i].y;
    }

    // ----------------- 1. Ear Clipping Triangulation -----------------
    vector<int> prv(n), nxt(n);
    for (int i = 0; i < n; ++i) {
        prv[i] = (i - 1 + n) % n;
        nxt[i] = (i + 1) % n;
    }

    vector<array<int, 3>> triangles;
    int rem = n, cur = 0;
    while (rem > 3) {
        if (is_ear(cur, prv, nxt, pts)) {
            triangles.push_back({prv[cur], cur, nxt[cur]});
            nxt[prv[cur]] = nxt[cur];
            prv[nxt[cur]] = prv[cur];
            rem--;
            cur = prv[cur]; // Step back to check newly modified neighbor
        } else {
            cur = nxt[cur];
        }
    }
    triangles.push_back({prv[cur], cur, nxt[cur]});
    int m = (int)triangles.size();

    // Check if a and b share a single triangle (direct line of sight)
    for (int t = 0; t < m; ++t) {
        bool has_a = false, has_b = false;
        for (int j = 0; j < 3; ++j) {
            if (triangles[t][j] == a) has_a = true;
            if (triangles[t][j] == b) has_b = true;
        }
        if (has_a && has_b) {
            cout << fixed << setprecision(10) << dist(pts[a], pts[b]) << "\n";
            return 0;
        }
    }

    // ----------------- 2. Dual Tree & Sleeve BFS -----------------
    vector<EdgeEntry> edges;
    edges.reserve(3 * m);
    for (int t = 0; t < m; ++t) {
        for (int j = 0; j < 3; ++j) {
            int u = triangles[t][j], v = triangles[t][(j + 1) % 3];
            edges.push_back({min(u, v), max(u, v), t});
        }
    }
    sort(edges.begin(), edges.end(), [](const EdgeEntry& e1, const EdgeEntry& e2) {
        if (e1.u != e2.u) return e1.u < e2.u;
        return e1.v < e2.v;
    });

    vector<vector<int>> adj(m);
    for (size_t i = 0; i + 1 < edges.size(); ++i) {
        if (edges[i].u == edges[i + 1].u && edges[i].v == edges[i + 1].v) {
            adj[edges[i].tri].push_back(edges[i + 1].tri);
            adj[edges[i + 1].tri].push_back(edges[i].tri);
        }
    }

    queue<int> q;
    vector<int> parent_tri(m, -1);
    vector<bool> vis(m, false);

    for (int t = 0; t < m; ++t) {
        for (int j = 0; j < 3; ++j) {
            if (triangles[t][j] == a) {
                vis[t] = true;
                q.push(t);
                break;
            }
        }
    }

    int target_tri = -1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        bool has_b = false;
        for (int j = 0; j < 3; ++j) {
            if (triangles[u][j] == b) has_b = true;
        }
        if (has_b) {
            target_tri = u;
            break;
        }
        for (int v : adj[u]) {
            if (!vis[v]) {
                vis[v] = true;
                parent_tri[v] = u;
                q.push(v);
            }
        }
    }

    vector<int> sleeve;
    for (int cur_t = target_tri; cur_t != -1; cur_t = parent_tri[cur_t]) {
        sleeve.push_back(cur_t);
    }
    reverse(sleeve.begin(), sleeve.end());

    // ----------------- 3. Portal Extraction -----------------
    vector<Portal> portals;
    portals.push_back({a, a});

    for (size_t i = 0; i + 1 < sleeve.size(); ++i) {
        int t1 = sleeve[i], t2 = sleeve[i + 1];
        for (int j = 0; j < 3; ++j) {
            int p = triangles[t1][j], q_pt = triangles[t1][(j + 1) % 3];
            bool in_t2_p = false, in_t2_q = false;
            for (int k = 0; k < 3; ++k) {
                if (triangles[t2][k] == p) in_t2_p = true;
                if (triangles[t2][k] == q_pt) in_t2_q = true;
            }
            if (in_t2_p && in_t2_q) {
                // CCW edge p -> q has Left = q, Right = p
                portals.push_back({q_pt, p});
                break;
            }
        }
    }
    portals.push_back({b, b});

    // ----------------- 4. Simple Stupid Funnel Algorithm -----------------
    Point apex = pts[portals[0].left];
    Point portalLeft = pts[portals[0].left];
    Point portalRight = pts[portals[0].right];
    int apexIndex = 0, leftIndex = 0, rightIndex = 0;

    vector<Point> path;
    path.push_back(apex);

    for (size_t i = 1; i < portals.size(); ++i) {
        Point left = pts[portals[i].left];
        Point right = pts[portals[i].right];

        // 1. Update Right Ray
        if (same_point(apex, portalRight) || orient(apex, portalRight, right) >= 0) {
            if (same_point(apex, portalLeft) || orient(apex, portalLeft, right) <= 0) {
                portalRight = right;
                rightIndex = (int)i;
            } else {
                // Right crossed over Left: collapse at portalLeft
                path.push_back(portalLeft);
                apex = portalLeft;
                apexIndex = leftIndex;
                portalLeft = apex;
                portalRight = apex;
                i = apexIndex;
                continue;
            }
        }

        // 2. Update Left Ray
        if (same_point(apex, portalLeft) || orient(apex, portalLeft, left) <= 0) {
            if (same_point(apex, portalRight) || orient(apex, portalRight, left) >= 0) {
                portalLeft = left;
                leftIndex = (int)i;
            } else {
                // Left crossed over Right: collapse at portalRight
                path.push_back(portalRight);
                apex = portalRight;
                apexIndex = rightIndex;
                portalLeft = apex;
                portalRight = apex;
                i = apexIndex;
                continue;
            }
        }
    }

    if (!same_point(path.back(), pts[b])) {
        path.push_back(pts[b]);
    }

    double total_len = 0;
    for (size_t i = 0; i + 1 < path.size(); ++i) {
        total_len += dist(path[i], path[i + 1]);
    }

    cout << fixed << setprecision(10) << total_len << "\n";
    return 0;
}

