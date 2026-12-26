// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

struct Point {
    long long x, y;
};

// Tests whether midpoint (px, py) is strictly inside an axis-aligned polygon.
// Because px and py are midpoints, they never intersect vertices or horizontal edges.
bool point_in_polygon(double px, double py, const vector<Point>& poly) {
    int crossings = 0;
    int n = poly.size();
    for (int i = 0; i < n; ++i) {
        int next = (i + 1 == n ? 0 : i + 1);
        if (poly[i].x == poly[next].x) { // Vertical segment
            double vx = poly[i].x;
            double vy1 = min(poly[i].y, poly[next].y);
            double vy2 = max(poly[i].y, poly[next].y);
            // Ray shot horizontally to +infinity
            if (vx > px && py > vy1 && py < vy2) {
                crossings++;
            }
        }
    }
    return (crossings % 2 == 1);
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

    vector<Point> front = read_polygon(); // (x, z)
    vector<Point> side  = read_polygon(); // (y, z)
    vector<Point> top   = read_polygon(); // (x, y)

    if (front.empty() || side.empty() || top.empty()) {
        cout << 0 << "\n";
        return 0;
    }

    // 1. Collect unique grid coordinates
    vector<long long> X, Y, Z;
    for (const auto& p : front) { X.push_back(p.x); Z.push_back(p.y); }
    for (const auto& p : side)  { Y.push_back(p.x); Z.push_back(p.y); }
    for (const auto& p : top)   { X.push_back(p.x); Y.push_back(p.y); }

    auto compress = [](vector<long long>& v) {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    };
    compress(X);
    compress(Y);
    compress(Z);

    int U = X.size() - 1;
    int V = Y.size() - 1;
    int W = Z.size() - 1;

    // 2. Precompute 2D occupancy tables using interval midpoints
    vector<vector<bool>> in_front(U, vector<bool>(W, false));
    for (int i = 0; i < U; ++i) {
        double mx = (X[i] + X[i + 1]) / 2.0;
        for (int k = 0; k < W; ++k) {
            double mz = (Z[k] + Z[k + 1]) / 2.0;
            in_front[i][k] = point_in_polygon(mx, mz, front);
        }
    }

    vector<vector<bool>> in_side(V, vector<bool>(W, false));
    for (int j = 0; j < V; ++j) {
        double my = (Y[j] + Y[j + 1]) / 2.0;
        for (int k = 0; k < W; ++k) {
            double mz = (Z[k] + Z[k + 1]) / 2.0;
            in_side[j][k] = point_in_polygon(my, mz, side);
        }
    }

    vector<vector<bool>> in_top(U, vector<bool>(V, false));
    for (int i = 0; i < U; ++i) {
        double mx = (X[i] + X[i + 1]) / 2.0;
        for (int j = 0; j < V; ++j) {
            double my = (Y[j] + Y[j + 1]) / 2.0;
            in_top[i][j] = point_in_polygon(mx, my, top);
        }
    }

    // 3. Accumulate volume over all 3D cells (voxel intersection)
    __int128 total_volume = 0;
    for (int k = 0; k < W; ++k) {
        long long dz = Z[k + 1] - Z[k];
        for (int i = 0; i < U; ++i) {
            if (!in_front[i][k]) continue;
            long long dx = X[i + 1] - X[i];

            for (int j = 0; j < V; ++j) {
                if (in_side[j][k] && in_top[i][j]) {
                    long long dy = Y[j + 1] - Y[j];
                    total_volume += (__int128)dx * dy * dz;
                }
            }
        }
    }

    print_int128(total_volume);
    cout << "\n";

    return 0;
}

