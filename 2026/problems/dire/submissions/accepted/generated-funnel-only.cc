// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <deque>
#include <cmath>
#include <algorithm>
#include <queue>
#include <iomanip>

using namespace std;

struct Point {
    long long x, y;
    int id;
};

// 128-bit cross product to avoid overflow when coordinates reach 10^9
__int128 ccw(const Point& a, const Point& b, const Point& c) {
    return (__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x);
}

double dist(const Point& a, const Point& b) {
    long long dx = a.x - b.x;
    long long dy = a.y - b.y;
    return std::hypot((double)dx, (double)dy);
}

struct EdgeOccur {
    int u, v;
    int tri_id;
    bool operator<(const EdgeOccur& other) const {
        if (u != other.u) return u < other.u;
        return v < other.v;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, a, b;
    if (!(cin >> n >> a >> b)) return 0;

    vector<Point> pts(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> pts.at(i).x >> pts.at(i).y;
        pts.at(i).id = i;
    }

    int num_tri = n - 2;
    vector<vector<int>> triangles(num_tri, vector<int>(3));
    vector<EdgeOccur> edge_records;
    edge_records.reserve(3 * num_tri);

    vector<int> T_a, T_b;
    vector<bool> in_Tb(num_tri, false);

    for (int i = 0; i < num_tri; ++i) {
        cin >> triangles.at(i).at(0) 
            >> triangles.at(i).at(1) 
            >> triangles.at(i).at(2);

        for (int j = 0; j < 3; ++j) {
            int u = triangles.at(i).at(j);
            int v = triangles.at(i).at((j + 1) % 3);
            edge_records.push_back({min(u, v), max(u, v), i});
            if (u == a) T_a.push_back(i);
            if (u == b) {
                T_b.push_back(i);
                in_Tb.at(i) = true;
            }
        }
    }

    // Direct line-of-sight check if a and b share any triangle
    for (int t : T_a) {
        if (in_Tb.at(t)) {
            cout << fixed << setprecision(10) << dist(pts.at(a), pts.at(b)) << "\n";
            return 0;
        }
    }

    // Build the dual tree by finding shared internal diagonals
    sort(edge_records.begin(), edge_records.end());
    vector<vector<int>> dual_adj(num_tri);

    for (size_t i = 0; i + 1 < edge_records.size(); ++i) {
        if (edge_records.at(i).u == edge_records.at(i + 1).u &&
            edge_records.at(i).v == edge_records.at(i + 1).v) {
            int t1 = edge_records.at(i).tri_id;
            int t2 = edge_records.at(i + 1).tri_id;
            dual_adj.at(t1).push_back(t2);
            dual_adj.at(t2).push_back(t1);
        }
    }

    // Multi-source BFS from T_b backwards to find the shortest corridor to T_a
    vector<int> parent(num_tri, -1);
    vector<int> bfs_dist(num_tri, -1);
    queue<int> q;

    for (int t : T_b) {
        bfs_dist.at(t) = 0;
        q.push(t);
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : dual_adj.at(u)) {
            if (bfs_dist.at(v) == -1) {
                bfs_dist.at(v) = bfs_dist.at(u) + 1;
                parent.at(v) = u;
                q.push(v);
            }
        }
    }

    // Select the triangle in T_a closest to T_b in the dual tree
    int start_tri = -1, min_d = 1e9;
    for (int t : T_a) {
        if (bfs_dist.at(t) != -1 && bfs_dist.at(t) < min_d) {
            min_d = bfs_dist.at(t);
            start_tri = t;
        }
    }

    // Reconstruct the triangle corridor (sleeve)
    vector<int> sleeve;
    int curr = start_tri;
    while (true) {
        sleeve.push_back(curr);
        if (in_Tb.at(curr)) break;
        curr = parent.at(curr);
    }

    // Initialize the starting portal from the counter-clockwise vertex order of start_tri
    int t0 = sleeve.at(0);
    int v_idx = -1;
    for (int j = 0; j < 3; ++j) {
        if (triangles.at(t0).at(j) == a) {
            v_idx = j;
            break;
        }
    }

    int r_node = triangles.at(t0).at((v_idx + 1) % 3);
    int l_node = triangles.at(t0).at((v_idx + 2) % 3);

    Point apex = pts.at(a);
    deque<Point> left_chain = {pts.at(a), pts.at(l_node)};
    deque<Point> right_chain = {pts.at(a), pts.at(r_node)};
    double total_path_len = 0.0;

    int cur_l = l_node;
    int cur_r = r_node;

    // Propagate the funnel through all sleeve triangles
    for (size_t i = 1; i < sleeve.size(); ++i) {
        int t_curr = sleeve.at(i);
        
        int next_shared_u = -1, next_shared_v = -1;
        if (i + 1 < sleeve.size()) {
            int t_next = sleeve.at(i + 1);
            for (int u : triangles.at(t_curr)) {
                for (int v : triangles.at(t_next)) {
                    if (u == v) {
                        if (next_shared_u == -1) next_shared_u = u;
                        else next_shared_v = u;
                    }
                }
            }
        }

        // Identify the newly introduced vertex w in t_curr
        int w = -1;
        for (int u : triangles.at(t_curr)) {
            if (u != cur_l && u != cur_r) {
                w = u;
                break;
            }
        }

        if (i + 1 < sleeve.size()) {
            bool left_remains = (cur_l == next_shared_u || cur_l == next_shared_v);
            if (!left_remains) {
                // Left boundary advances to w
                Point V = pts.at(w);
                if (right_chain.size() > 1 && ccw(apex, right_chain.at(1), V) <= 0) {
                    while (right_chain.size() > 1 && ccw(apex, right_chain.at(1), V) <= 0) {
                        total_path_len += dist(apex, right_chain.at(1));
                        apex = right_chain.at(1);
                        right_chain.pop_front();
                    }
                    left_chain = {apex, V};
                } else {
                    while (left_chain.size() >= 2 && 
                           ccw(left_chain.at(left_chain.size() - 2), left_chain.back(), V) <= 0) {
                        left_chain.pop_back();
                    }
                    left_chain.push_back(V);
                }
                cur_l = w;
            } else {
                // Right boundary advances to w
                Point V = pts.at(w);
                if (left_chain.size() > 1 && ccw(apex, left_chain.at(1), V) >= 0) {
                    while (left_chain.size() > 1 && ccw(apex, left_chain.at(1), V) >= 0) {
                        total_path_len += dist(apex, left_chain.at(1));
                        apex = left_chain.at(1);
                        left_chain.pop_front();
                    }
                    right_chain = {apex, V};
                } else {
                    while (right_chain.size() >= 2 && 
                           ccw(right_chain.at(right_chain.size() - 2), right_chain.back(), V) >= 0) {
                        right_chain.pop_back();
                    }
                    right_chain.push_back(V);
                }
                cur_r = w;
            }
        }
    }

    // Connect to target vertex b
    Point target = pts.at(b);
    if (right_chain.size() > 1 && ccw(apex, right_chain.at(1), target) <= 0) {
        while (right_chain.size() > 1 && ccw(apex, right_chain.at(1), target) <= 0) {
            total_path_len += dist(apex, right_chain.at(1));
            apex = right_chain.at(1);
            right_chain.pop_front();
        }
    } else if (left_chain.size() > 1 && ccw(apex, left_chain.at(1), target) >= 0) {
        while (left_chain.size() > 1 && ccw(apex, left_chain.at(1), target) >= 0) {
            total_path_len += dist(apex, left_chain.at(1));
            apex = left_chain.at(1);
            left_chain.pop_front();
        }
    }
    total_path_len += dist(apex, target);

    cout << fixed << setprecision(10) << total_path_len << "\n";
    return 0;
}
