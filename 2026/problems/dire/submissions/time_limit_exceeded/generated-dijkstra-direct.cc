// Note: This code was generated via Gemini.
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

// -----------------------------------------------------------------------------
// 1. Core Geometric Structures and Robust Primitives
// -----------------------------------------------------------------------------

struct Point {
    double x{0.0};
    double y{0.0};

    Point() = default;
    Point(double x, double y) : x(x), y(y) {}
};

struct ShortestPathResult {
    double total_distance{std::numeric_limits<double>::infinity()};
    std::vector<int> path_indices;       // Indices in the original polygon
    std::vector<Point> path_points;       // Coordinates of path vertices
};

constexpr double EPS = 1e-9;

inline double cross_product(const Point& a, const Point& b, const Point& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Checks whether point p lies strictly on the open segment (a, b)
inline bool is_point_on_open_segment(const Point& p, const Point& a, const Point& b) {
    double cp = cross_product(a, b, p);
    double seg_len_sq = (b.x - a.x) * (b.x - a.x) + (b.y - a.y) * (b.y - a.y);
    if (seg_len_sq < EPS * EPS) return false;

    // Perpendicular distance check
    if ((cp * cp) > (EPS * EPS * seg_len_sq)) return false;

    // Parameter t: projection onto segment
    double dot = (p.x - a.x) * (b.x - a.x) + (p.y - a.y) * (b.y - a.y);
    double t = dot / seg_len_sq;
    return (t > EPS && t < (1.0 - EPS));
}

// Checks whether open segments (a, b) and (c, d) properly intersect (cross interiors)
inline bool segments_properly_intersect(const Point& a, const Point& b,
                                       const Point& c, const Point& d) {
    double cp1 = cross_product(a, b, c);
    double cp2 = cross_product(a, b, d);
    double cp3 = cross_product(c, d, a);
    double cp4 = cross_product(c, d, b);

    bool cd_straddles_ab = ((cp1 > EPS && cp2 < -EPS) || (cp1 < -EPS && cp2 > EPS));
    bool ab_straddles_cd = ((cp3 > EPS && cp4 < -EPS) || (cp3 < -EPS && cp4 > EPS));

    return cd_straddles_ab && ab_straddles_cd;
}

// Ray-casting (Jordan curve theorem) point-in-polygon test
inline bool is_point_in_polygon(const Point& pt, const std::vector<Point>& poly) {
    int n = static_cast<int>(poly.size());
    bool inside = false;
    for (int i = 0, j = n - 1; i < n; j = i++) {
        const Point& p1 = poly[i];
        const Point& p2 = poly[j];

        if ((p1.y > pt.y) != (p2.y > pt.y)) {
            double x_intersect = p1.x + (pt.y - p1.y) * (p2.x - p1.x) / (p2.y - p1.y);
            if (x_intersect > pt.x) {
                inside = !inside;
            }
        }
    }
    return inside;
}

// Visibility determination between two polygon vertices
bool is_visible(const std::vector<Point>& poly, int u, int v) {
    int n = static_cast<int>(poly.size());
    if (u == v) return false;

    // 1. Consecutive vertices along the boundary are always visible
    if ((u + 1) % n == v || (v + 1) % n == u) {
        return true;
    }

    const Point& A = poly[u];
    const Point& B = poly[v];

    // 2. Open segment (A, B) must not touch any other polygon vertex
    for (int k = 0; k < n; ++k) {
        if (k == u || k == v) continue;
        if (is_point_on_open_segment(poly[k], A, B)) {
            return false;
        }
    }

    // 3. Open segment (A, B) must not properly cross any polygon edge
    for (int k = 0; k < n; ++k) {
        int next_k = (k + 1) % n;
        if (k == u || k == v || next_k == u || next_k == v) {
            continue; // Edges sharing endpoints with AB cannot properly intersect
        }
        if (segments_properly_intersect(A, B, poly[k], poly[next_k])) {
            return false;
        }
    }

    // 4. Midpoint must lie strictly within the polygon
    Point mid{(A.x + B.x) * 0.5, (A.y + B.y) * 0.5};
    return is_point_in_polygon(mid, poly);
}

// -----------------------------------------------------------------------------
// 2. Shortest Path Subroutine
// -----------------------------------------------------------------------------

ShortestPathResult find_shortest_path_by_index(
    const std::vector<Point>& p,
    int start_idx,
    int end_idx) 
{
    int n = static_cast<int>(p.size());

    if (start_idx < 0 || start_idx >= n || end_idx < 0 || end_idx >= n) {
        return {}; // Invalid indices
    }

    if (start_idx == end_idx) {
        ShortestPathResult res;
        res.total_distance = 0.0;
        res.path_indices = {start_idx};
        res.path_points = {p[start_idx]};
        return res;
    }

    // Step 1: Identify reflex vertices (cross product < 0 for CCW order)
    std::vector<bool> is_candidate(n, false);
    is_candidate[start_idx] = true;
    is_candidate[end_idx] = true;

    for (int i = 0; i < n; ++i) {
        int prev = (i - 1 + n) % n;
        int next = (i + 1) % n;
        // In CCW order: right turn means interior angle > 180 degrees
        if (cross_product(p[prev], p[i], p[next]) < -EPS) {
            is_candidate[i] = true;
        }
    }

    // Step 2: Build candidate vertex list V_cand
    std::vector<int> candidates;
    for (int i = 0; i < n; ++i) {
        if (is_candidate[i]) {
            candidates.push_back(i);
        }
    }

    int K = static_cast<int>(candidates.size());
    int start_node = -1, end_node = -1;
    for (int i = 0; i < K; ++i) {
        if (candidates[i] == start_idx) start_node = i;
        if (candidates[i] == end_idx) end_node = i;
    }

    // Step 3: Construct visibility graph over V_cand
    std::vector<std::vector<std::pair<int, double>>> adj(K);
    for (int i = 0; i < K; ++i) {
        for (int j = i + 1; j < K; ++j) {
            int u = candidates[i];
            int v = candidates[j];
            if (is_visible(p, u, v)) {
                double d = std::hypot(p[u].x - p[v].x, p[u].y - p[v].y);
                adj[i].push_back({j, d});
                adj[j].push_back({i, d});
            }
        }
    }

    // Step 4: Run Dijkstra's Algorithm
    std::vector<double> dist(K, std::numeric_limits<double>::infinity());
    std::vector<int> parent(K, -1);
    using State = std::pair<double, int>; // (distance, node)
    std::priority_queue<State, std::vector<State>, std::greater<State>> pq;

    dist[start_node] = 0.0;
    pq.push({0.0, start_node});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u] + EPS) continue;
        if (u == end_node) break;

        for (const auto& [v, weight] : adj[u]) {
            if (dist[u] + weight < dist[v] - EPS) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (std::isinf(dist[end_node])) {
        return {}; // No path found
    }

    // Step 5: Path Reconstruction
    std::vector<int> path_cand;
    for (int curr = end_node; curr != -1; curr = parent[curr]) {
        path_cand.push_back(curr);
    }
    std::reverse(path_cand.begin(), path_cand.end());

    ShortestPathResult result;
    result.total_distance = dist[end_node];
    for (int cand_idx : path_cand) {
        int poly_idx = candidates[cand_idx];
        result.path_indices.push_back(poly_idx);
        result.path_points.push_back(p[poly_idx]);
    }

    return result;
}

int main(){
  int n, a, b;
  std::cin >> n >> a >> b; --a; --b;
  std::vector<Point> p(n); for (auto &i : p) std::cin >> i.x >> i.y;
  auto path=find_shortest_path_by_index(p,a,b);
  std::cout.precision(8);
  std::cout << path.total_distance << std::endl;
}
