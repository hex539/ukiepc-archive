// Note: This code was generated via Gemini.
#include <algorithm>
#include <cassert>
#include <deque>
#include <iomanip>
#include <iostream>
#include <vector>

struct Line {
    double m, c;
    int p; // original index for reconstruction
    double eval(double x) const { return m * x + c; }
};

// Intersection x-coordinate between two lines
double intersect(const Line& l1, const Line& l2) {
    return (l2.c - l1.c) / (l1.m - l2.m);
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n, l;
    assert((std::cin >> n >> l));

    std::vector<std::pair<double,int>> v(n + 1);
    for (int i = 1; i <= n; ++i) {
        v[i].second = i;
        std::cin >> v[i].first;
    }

    // Sort speeds descending
    std::sort(v.begin() + 1, v.end(), std::greater<std::pair<double,int>>());

    int effective_lanes = std::min(n, l);
    std::vector<std::vector<double>> dp(effective_lanes + 1, std::vector<double>(n + 1, 0.0));
    std::vector<std::vector<int>> parent(effective_lanes + 1, std::vector<int>(n + 1, 0));

    // Base case for 1 lane
    for (int i = 1; i <= n; ++i) {
        dp[1][i] = i * v[i].first;
        parent[1][i] = 0;
    }

    // DP transitions using Convex Hull Trick
    for (int j = 2; j <= effective_lanes; ++j) {
        std::deque<Line> hull;

        for (int i = j; i <= n; ++i) {
            // Add previous line corresponding to p = i - 1
            int p = i - 1;
            Line newLine = { -static_cast<double>(p), dp[j - 1][p], p };

            while (hull.size() >= 2) {
                Line l1 = hull[hull.size() - 2];
                Line l2 = hull.back();
                if (intersect(l1, newLine) <= intersect(l1, l2)) {
                    hull.pop_back();
                } else {
                    break;
                }
            }
            hull.push_back(newLine);

            // Query at x = v[i]
            double x = v[i].first;
            while (hull.size() >= 2 && hull[0].eval(x) <= hull[1].eval(x)) {
                hull.pop_front();
            }

            dp[j][i] = i * v[i].first + hull.front().eval(x);
            parent[j][i] = hull.front().p;
        }
    }

    // Reconstruct lane assignments
    std::vector<int> lanes(n + 1);
    int curr_i = n;
    for (int j = effective_lanes; j >= 1; --j) {
        int prev_i = parent[j][curr_i];
        for (int k = prev_i + 1; k <= curr_i; k++) {
          lanes[v[k].second] = j;
        }
        curr_i = prev_i;
    }

    // Output results
    double max_average_speed = dp[effective_lanes][n] / n;
    std::cout << std::fixed << std::setprecision(6) << max_average_speed << "\n";

    for (size_t i = 1; i <= n; ++i) {
        std::cout << lanes[i] << (i == n ? "\n" : " ");
    }
}
