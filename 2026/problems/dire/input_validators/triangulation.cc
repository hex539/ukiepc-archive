#include <iostream>
#include <vector>
#include <algorithm>
#include <set>
#include <cmath>

using namespace std;

struct Point {
    long long x, y;
    int id;
};

// Exact signed double area via 128-bit cross-products to prevent overflow
__int128 ccw_check(const Point& a, const Point& b, const Point& c) {
    return (__int128)(b.x - a.x) * (c.y - a.y) - (__int128)(b.y - a.y) * (c.x - a.x);
}

// Check if two line segments (p1-q1) and (p2-q2) intersect strictly
bool segments_intersect(const Point& p1, const Point& q1, const Point& p2, const Point& q2) {
    auto cp1 = ccw_check(p1, q1, p2);
    auto cp2 = ccw_check(p1, q1, q2);
    auto cp3 = ccw_check(p2, q2, p1);
    auto cp4 = ccw_check(p2, q2, q1);

    if (((cp1 > 0 && cp2 < 0) || (cp1 < 0 && cp2 > 0)) &&
        ((cp3 > 0 && cp4 < 0) || (cp3 < 0 && cp4 > 0))) {
        return true;
    }
    return false;
}

// Global Sweep-Line variables
double sweep_x = 0;

struct Segment {
    Point p, q;
    int id;

    double get_y(double x) const {
        if (p.x == q.x) return p.y;
        return p.y + (q.y - p.y) * (x - p.x) / (q.x - p.x);
    }

    bool operator<(const Segment& other) const {
        double y1 = get_y(sweep_x);
        double y2 = other.get_y(sweep_x);
        if (abs(y1 - y2) > 1e-9) {
            return y1 < y2;
        }
        return id < other.id;
    }
};

struct Event {
    double x;
    int type; // +1 for insert, -1 for erase
    Segment seg;

    bool operator<(const Event& other) const {
        if (abs(x - other.x) > 1e-9) {
            return x < other.x;
        }
        return type > other.type; // Process insertions before deletions
    }
};

// Returns true if the polygon self-intersects
bool has_self_intersection(const vector<Point>& pts, int n) {
    vector<Event> events;
    events.reserve(2 * n);

    for (int i = 1; i <= n; ++i) {
        int next_idx = (i == n) ? 1 : i + 1;
        Segment seg = {pts.at(i), pts.at(next_idx), i};
        if (seg.p.x > seg.q.x) {
            swap(seg.p, seg.q);
        }
        events.push_back({(double)seg.p.x, 1, seg});
        events.push_back({(double)seg.q.x, -1, seg});
    }

    sort(events.begin(), events.end());
    set<Segment> active_segments;

    auto check_intersection = [&](set<Segment>::iterator it1, set<Segment>::iterator it2) {
        if (it1 == active_segments.end() || it2 == active_segments.end()) return false;
        // Adjacent edges in the polygon cycle naturally share an endpoint; they shouldn't trigger an intersection.
        int id1 = it1->id;
        int id2 = it2->id;
        int diff = abs(id1 - id2);
        if (diff == 1 || diff == n - 1) return false;
        return segments_intersect(it1->p, it1->q, it2->p, it2->q);
    };

    for (auto const& ev : events) {
        sweep_x = ev.x;
        if (ev.type == 1) {
            auto [it, inserted] = active_segments.insert(ev.seg);
            if (!inserted) continue;

            auto next_it = next(it);
            if (next_it != active_segments.end() && check_intersection(it, next_it)) return true;

            if (it != active_segments.begin()) {
                auto prev_it = prev(it);
                if (check_intersection(prev_it, it)) return true;
            }
        } else {
            // Find the segment to erase
            auto it = active_segments.find(ev.seg);
            if (it != active_segments.end()) {
                auto prev_it = (it == active_segments.begin()) ? active_segments.end() : prev(it);
                auto next_it = next(it);
                active_segments.erase(it);

                if (prev_it != active_segments.end() && next_it != active_segments.end()) {
                    if (check_intersection(prev_it, next_it)) return true;
                }
            }
        }
    }
    return false;
}

// Flat representation of a directed edge for O(N log N) sorting-based verification
struct DirectedEdge {
    int u, v;
    bool operator<(const DirectedEdge& other) const {
        if (u != other.u) return u < other.u;
        return v < other.v;
    }
    bool operator==(const DirectedEdge& other) const {
        return u == other.u && v == other.v;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, a, b;
    if (!(cin >> n >> a >> b)) {
        cerr << "Error: Failed to read header (n, a, b)\n";
        return 1;
    }

    if (n < 3 || n > 100000) {
        cerr << "Error: Vertex count " << n << " is out of bounds [3, 100000]\n";
        return 2;
    }

    if (a < 1 || a > n || b < 1 || b > n || a == b) {
        cerr << "Error: Traversal indices a=" << a << ", b=" << b << " are invalid\n";
        return 2;
    }

    vector<Point> pts(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> pts.at(i).x >> pts.at(i).y;
        pts.at(i).id = i;
    }

    // --- Constraint 1: Validate CCW winding ---
    __int128 polygon_shoelace = 0;
    for (int i = 1; i <= n; ++i) {
        int next_idx = (i == n) ? 1 : i + 1;
        __int128 area = (__int128)pts.at(i).x * pts.at(next_idx).y - (__int128)pts.at(next_idx).x * pts.at(i).y;
        polygon_shoelace += area;
    }

    if (polygon_shoelace <= 0) {
        cerr << "Error: The input polygon is not oriented CCW\n";
        return 4;
    }

    // --- Constraint 2: Bentley-Ottmann Sweep-Line for Simplicity ---
    if (has_self_intersection(pts, n)) {
        cerr << "Error: Polygon boundary contains self-intersections (not simple)\n";
        return 6;
    }

    // --- Constraint 3: Validate Triangulation Input & Duplicate Checks ---
    int num_tri = n - 2;
    vector<vector<int>> canonical_triangles;
    canonical_triangles.reserve(num_tri);

    vector<DirectedEdge> tri_edges;
    tri_edges.reserve(3 * num_tri);

    for (int i = 0; i < num_tri; ++i) {
        int u, v, w;
        cin >> u >> v >> w;

        if (u < 1 || u > n || v < 1 || v > n || w < 1 || w > n) {
            cerr << "Error: Triangle index out of bounds\n";
            return 2;
        }

        // Validate CCW orientation of individual triangles
        if (ccw_check(pts.at(u), pts.at(v), pts.at(w)) <= 0) {
            cerr << "Error: Triangle " << i + 1 << " is degenerate or not CCW\n";
            return 4;
        }

        vector<int> tri = {u, v, w};
        int min_val = min({u, v, w});
        while (tri.at(0) != min_val) {
            rotate(tri.begin(), tri.begin() + 1, tri.end());
        }
        canonical_triangles.push_back(tri);

        tri_edges.push_back({u, v});
        tri_edges.push_back({v, w});
        tri_edges.push_back({w, u});
    }

    // Sort to check for duplicates in O(N log N)
    sort(canonical_triangles.begin(), canonical_triangles.end());
    for (size_t i = 0; i + 1 < canonical_triangles.size(); ++i) {
        if (canonical_triangles.at(i) == canonical_triangles.at(i + 1)) {
            cerr << "Error: Duplicate triangle detected\n";
            return 3;
        }
    }

    // --- Constraint 4: Verify Topological Boundary Simplification ---
    sort(tri_edges.begin(), tri_edges.end());

    // Build flat boundary expectation structure
    vector<DirectedEdge> outer_edges;
    outer_edges.reserve(n);
    for (int i = 1; i <= n; ++i) {
        int next_idx = (i == n) ? 1 : i + 1;
        outer_edges.push_back({i, next_idx});
    }
    sort(outer_edges.begin(), outer_edges.end());

    size_t edge_idx = 0;
    while (edge_idx < tri_edges.size()) {
        DirectedEdge current = tri_edges.at(edge_idx);
        size_t run_end = edge_idx;
        while (run_end < tri_edges.size() && tri_edges.at(run_end) == current) {
            run_end++;
        }
        size_t count = run_end - edge_idx;
        edge_idx = run_end;

        bool is_outer = binary_search(outer_edges.begin(), outer_edges.end(), current);

        if (is_outer) {
            if (count != 1) {
                cerr << "Error: Boundary edge (" << current.u << " -> " << current.v << ") covered " << count << " times\n";
                return 5;
            }
        } else {
            // Internal diagonals must have an equivalent opposite directed counterpart
            DirectedEdge opposite = {current.v, current.u};
            auto range = equal_range(tri_edges.begin(), tri_edges.end(), opposite);
            size_t opp_count = distance(range.first, range.second);
            if (opp_count != count) {
                cerr << "Error: Unmatched internal diagonal (" << current.u << " -> " << current.v << ")\n";
                return 5;
            }
        }
    }

    cout << "Input data verification successful!\n";
    return 42;
}

