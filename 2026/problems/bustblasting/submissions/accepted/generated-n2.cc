// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>

using namespace std;

struct Point {
    long long x, y;
};

struct VEdge {
    long long coord;  // x for front, y for side
    long long bot;    // z_min
    long long top;    // z_max
    int sign;         // +1 (left boundary / enter), -1 (right boundary / exit)
};

// Compute signed area to verify CCW orientation
long long compute_signed_area(const vector<Point>& poly) {
    int n = poly.size();
    __int128 area = 0;
    for (int i = 0; i < n; ++i) {
        int next = (i + 1 == n ? 0 : i + 1);
        area += (__int128)poly[i].x * poly[next].y - (__int128)poly[next].x * poly[i].y;
    }
    return (area > 0) ? 1 : (area < 0 ? -1 : 0);
}

// Extract vertical edges with entry/exit signs (guaranteeing CCW input)
vector<VEdge> extract_vertical_edges(vector<Point>& poly) {
    if (compute_signed_area(poly) < 0) {
        reverse(poly.begin(), poly.end());
    }
    int n = poly.size();
    vector<VEdge> edges;
    for (int i = 0; i < n; ++i) {
        int next = (i + 1 == n ? 0 : i + 1);
        if (poly[i].x == poly[next].x) {
            long long x = poly[i].x;
            long long z1 = poly[i].y;
            long long z2 = poly[next].y;
            if (z1 > z2) {
                // Moving downward: interior on the left (x' > x) -> Left boundary (Enter)
                edges.push_back({x, z2, z1, +1});
            } else if (z1 < z2) {
                // Moving upward: interior on the left (x' < x) -> Right boundary (Exit)
                edges.push_back({x, z1, z2, -1});
            }
        }
    }
    return edges;
}

void print_int128(__int128 n) {
    if (n < 0) {
        cout << '-';
        n = -n;
    }
    if (n == 0) {
        cout << 0;
        return;
    }
    string s;
    while (n > 0) {
        s.push_back('0' + (int)(n % 10));
        n /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    auto read_polygon = []() {
        int n;
        if (!(cin >> n)) return vector<Point>();
        vector<Point> poly(n);
        for (int i = 0; i < n; ++i) {
            cin >> poly[i].x >> poly[i].y;
        }
        return poly;
    };

    vector<Point> front = read_polygon();
    vector<Point> side  = read_polygon();
    vector<Point> top   = read_polygon();

    if (front.empty() || side.empty() || top.empty()) {
        cout << 0 << "\n";
        return 0;
    }

    // 1. Extract vertical edges for front and side views
    vector<VEdge> front_edges = extract_vertical_edges(front);
    vector<VEdge> side_edges  = extract_vertical_edges(side);

    // Ensure top polygon is oriented CCW
    if (compute_signed_area(top) < 0) {
        reverse(top.begin(), top.end());
    }

    // 2. Coordinate compression for X and Y
    vector<long long> X, Y;
    for (const auto& p : front) X.push_back(p.x);
    for (const auto& p : top)   X.push_back(p.x);
    sort(X.begin(), X.end());
    X.erase(unique(X.begin(), X.end()), X.end());

    for (const auto& p : side) Y.push_back(p.x);
    for (const auto& p : top)  Y.push_back(p.y);
    sort(Y.begin(), Y.end());
    Y.erase(unique(Y.begin(), Y.end()), Y.end());

    int U = X.size();
    int V = Y.size();

    // Map coordinates to compressed indices
    auto get_x_idx = [&](long long x) {
        return lower_bound(X.begin(), X.end(), x) - X.begin();
    };
    auto get_y_idx = [&](long long y) {
        return lower_bound(Y.begin(), Y.end(), y) - Y.begin();
    };

    // 3. Extract top view vertical edges for parity scan
    struct TopVEdge {
        int x_idx;
        long long y_min, y_max;
    };
    vector<TopVEdge> top_vedges;
    int n_top = top.size();
    for (int i = 0; i < n_top; ++i) {
        int next = (i + 1 == n_top ? 0 : i + 1);
        if (top[i].x == top[next].x) {
            top_vedges.push_back({
                (int)get_x_idx(top[i].x),
                min(top[i].y, top[next].y),
                max(top[i].y, top[next].y)
            });
        }
    }

    // 4. Compute 2D Suffix Sums of Top polygon area
    // SuffArea[i][j] = Area(P_top \cap [X[i], \infty) \times [Y[j], \infty))
    vector<vector<long long>> suff_area(U, vector<long long>(V, 0));
    vector<int> cross_toggle(U, 0);

    for (int j = 0; j < V - 1; ++j) {
        long long y_bot = Y[j];
        long long y_top = Y[j + 1];
        long long dy = y_top - y_bot;

        fill(cross_toggle.begin(), cross_toggle.end(), 0);
        for (const auto& te : top_vedges) {
            if (te.y_min <= y_bot && te.y_max >= y_top) {
                cross_toggle[te.x_idx] ^= 1;
            }
        }

        int inside = 0;
        for (int i = 0; i < U - 1; ++i) {
            inside ^= cross_toggle[i];
            if (inside) {
                long long dx = X[i + 1] - X[i];
                suff_area[i][j] = dx * dy;
            }
        }
    }

    // 2D Suffix DP
    for (int i = U - 2; i >= 0; --i) {
        for (int j = V - 2; j >= 0; --j) {
            suff_area[i][j] += suff_area[i + 1][j] 
                             + suff_area[i][j + 1] 
                             - suff_area[i + 1][j + 1];
        }
    }

    // 5. Evaluate the closed-form Edge-Pair sum
    __int128 total_volume = 0;

    for (const auto& e1 : front_edges) {
        int x_idx = get_x_idx(e1.coord);
        for (const auto& e2 : side_edges) {
            long long delta_z = max(0LL, min(e1.top, e2.top) - max(e1.bot, e2.bot));
            if (delta_z == 0) continue;

            int y_idx = get_y_idx(e2.coord);
            long long area = suff_area[x_idx][y_idx];
            if (area == 0) continue;

            total_volume += (__int128)e1.sign * e2.sign * delta_z * area;
        }
    }

    print_int128(total_volume);
    cout << endl;

    return 0;
}

