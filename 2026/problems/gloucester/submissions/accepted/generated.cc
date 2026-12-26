// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <iomanip>

/**
 * ...Hook, line, and sinker.
 */

using namespace std;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

struct Point {
    double x, y;
};

// 2D cross product of OA and OB vectors
double cross(const Point& O, const Point& A, const Point& B) {
    return (A.x - O.x) * (B.y - O.y) - (A.y - O.y) * (B.x - O.x);
}

// Compute the Convex Hull using Monotone Chain algorithm (returns CCW order)
vector<Point> convex_hull(vector<Point> pts) {
    int n = pts.size();
    if (n <= 3) return pts;
    sort(pts.begin(), pts.end(), [](const Point& a, const Point& b) {
        if (abs(a.x - b.x) > 1e-9) return a.x < b.x;
        return a.y < b.y;
    });
    vector<Point> lower, upper;
    for (int i = 0; i < n; ++i) {
        while (lower.size() >= 2 && cross(lower[lower.size()-2], lower.back(), pts[i]) <= 1e-9) {
            lower.pop_back();
        }
        lower.push_back(pts[i]);
    }
    for (int i = n - 1; i >= 0; --i) {
        while (upper.size() >= 2 && cross(upper[upper.size()-2], upper.back(), pts[i]) <= 1e-9) {
            upper.pop_back();
        }
        upper.push_back(pts[i]);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

double dist(const Point& a, const Point& b) {
    return hypot(a.x - b.x, a.y - b.y);
}

int main() {
    // Optimize input/output operations
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    double m;
    if (!(cin >> n >> m)) return 0;

    vector<Point> pts(n);
    for (int i = 0; i < n; ++i) {
        cin >> pts[i].x >> pts[i].y;
    }

    // 1. Get the CCW convex hull of the cheese
    vector<Point> H = convex_hull(pts);
    int k = H.size();

    // 2. Identify the starting pivot (lowest y, breaking ties with greatest x)
    double min_y = H[0].y;
    for (int i = 1; i < k; ++i) {
        if (H[i].y < min_y) {
            min_y = H[i].y;
        }
    }

    int start_idx = -1;
    double max_x = -1e18;
    for (int i = 0; i < k; ++i) {
        if (abs(H[i].y - min_y) < 1e-9) {
            if (H[i].x > max_x) {
                max_x = H[i].x;
                start_idx = i;
            }
        }
    }

    double X_pivot = H[start_idx].x;
    if (X_pivot > m) {
        cout << 0 << "\n";
        return 0;
    }

    double total_angle = 0.0;

    // 3. First Step simulation
    int curr = start_idx;
    int nxt = (start_idx + 1) % k;
    double d1 = dist(H[curr], H[nxt]);
    double theta1 = atan2(H[nxt].y - H[curr].y, H[nxt].x - H[curr].x);
    if (theta1 < 0) theta1 += 2 * M_PI;

    if (X_pivot + d1 > m) {
        total_angle += theta1;
        X_pivot += d1;
    } else {
        X_pivot += d1;
        total_angle += theta1;

        // 4. Precalculate distances and angles for a full cycle
        vector<double> cycle_dist(k);
        vector<double> cycle_angle(k);
        double perimeter = 0.0;

        for (int j = 0; j < k; ++j) {
            int c_curr = (start_idx + 1 + j) % k;
            int c_nxt = (c_curr + 1) % k;
            int c_prev = (c_curr - 1 + k) % k;

            cycle_dist[j] = dist(H[c_curr], H[c_nxt]);
            perimeter += cycle_dist[j];

            Point v_prev = {H[c_prev].x - H[c_curr].x, H[c_prev].y - H[c_curr].y};
            Point v_nxt = {H[c_nxt].x - H[c_curr].x, H[c_nxt].y - H[c_curr].y};

            double alpha_prev = atan2(v_prev.y, v_prev.x);
            double alpha_nxt = atan2(v_nxt.y, v_nxt.x);

            double diff = alpha_prev - alpha_nxt;
            while (diff < 0) diff += 2 * M_PI;
            while (diff >= 2 * M_PI) diff -= 2 * M_PI;

            double theta = M_PI - diff;
            while (theta < 0) theta += 2 * M_PI;
            while (theta >= 2 * M_PI) theta -= 2 * M_PI;

            cycle_angle[j] = theta;
        }

        // 5. Fast-forward the cycles
        if (m - X_pivot > perimeter) {
            long long num_cycles = (m - X_pivot) / perimeter;
            if (num_cycles > 1) {
                long long fast_forward = num_cycles - 1;
                X_pivot += fast_forward * perimeter;
                total_angle += fast_forward * 2 * M_PI;
            }
        }

        // 6. Simulate final steps
        int step_idx = 0;
        while (true) {
            double d = cycle_dist[step_idx % k];
            double theta = cycle_angle[step_idx % k];

            if (X_pivot + d > m) {
                X_pivot += d;
                total_angle += theta;
                break;
            }
            X_pivot += d;
            total_angle += theta;
            step_idx++;
        }
    }

    // 7. Calculate and round up total revolutions
    double revolutions = total_angle / (2 * M_PI);
    long long ans = ceil(revolutions - 1e-11);
    if (ans < 0) ans = 0;

    cout << ans << "\n";

    return 0;
}

