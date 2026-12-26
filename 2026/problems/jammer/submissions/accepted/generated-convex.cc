// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>

// Represents a line y = m * x + c in the Convex Hull Trick
struct Line {
  long long m, c;
  int idx; // Index of the swimmer where this block begins

  long long eval(long long x) const {
    return m * x + c;
  }
};

// Check if l2 is made redundant by adding l3 after l1 and l2
// Intersection(l2, l3) <= Intersection(l1, l2)
inline bool is_redundant(const Line& l1, const Line& l2, const Line& l3) {
  // Slopes are strictly increasing: l1.m < l2.m < l3.m
  // (l3.c - l2.c) / (l2.m - l3.m) <= (l2.c - l1.c) / (l1.m - l2.m)
  // Cross-multiplying with negative denominators keeps inequality unchanged.
  __int128 num1 = static_cast<__int128>(l3.c - l2.c) * (l1.m - l2.m);
  __int128 num2 = static_cast<__int128>(l2.c - l1.c) * (l2.m - l3.m);
  return num1 <= num2;
}

// Upper-envelope Convex Hull Trick using a Deque
struct CHT {
  std::vector<Line> dq;
  int head = 0;

  void add_line(long long m, long long c, int idx) {
    Line l3{m, c, idx};
    while (static_cast<int>(dq.size()) - head >= 2) {
      const Line& l1 = dq[dq.size() - 2];
      const Line& l2 = dq[dq.size() - 1];

      // If slopes are equal, keep only the line with the higher intercept
      if (l2.m == m) {
        if (c >= l2.c) {
          dq.pop_back();
          continue;
        } else {
          return;
        }
      }

      if (is_redundant(l1, l2, l3)) {
        dq.pop_back();
      } else {
        break;
      }
    }

    if (static_cast<int>(dq.size()) - head == 1) {
      if (dq.back().m == m) {
        if (c >= dq.back().c) {
          dq.pop_back();
        } else {
          return;
        }
      }
    }

    dq.push_back(l3);
  }

  std::pair<long long, int> query(long long x) {
    // Since query point x is strictly increasing, advance head pointer
    while (static_cast<int>(dq.size()) - head >= 2 && dq[head].eval(x) <= dq[head + 1].eval(x)) {
      head++;
    }
    return {dq[head].eval(x), dq[head].idx};
  }
};

int main() {
  // Fast I/O
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(NULL);

  int n, l;
  if (!(std::cin >> n >> l)) return 0;

  // Read speeds paired with their original 0-indexed positions
  std::vector<std::pair<long long, int>> swimmers(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> swimmers[i].first;
    swimmers[i].second = i;
  }

  // Sort swimmers by ascending speed
  std::sort(swimmers.begin(), swimmers.end(), [](const auto& a, const auto& b) {
    return a.first < b.first;
  });

  std::vector<long long> u(n);
  for (int i = 0; i < n; ++i) {
    u[i] = swimmers[i].first;
  }

  // dp[i][j]: max total speed for first i swimmers partitioned into j lanes
  // parent[i][j]: start index in the sorted array for lane j
  std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(l + 1, -1));
  std::vector<std::vector<int>> parent(n + 1, std::vector<int>(l + 1, -1));

  dp[0][0] = 0;

  for (int j = 1; j <= l; ++j) {
    CHT cht;
    for (int i = j; i <= n; ++i) {
      int k = i; // Block ending at i could start at k
      if (dp[k - 1][j - 1] != -1) {
        long long m = u[k - 1];
        long long c = dp[k - 1][j - 1] - static_cast<long long>(k - 1) * u[k - 1];
        cht.add_line(m, c, k - 1);
      }

      auto [val, idx] = cht.query(i);
      dp[i][j] = val;
      parent[i][j] = idx;
    }
  }

  // Compute maximum average speed
  double max_avg_speed = static_cast<double>(dp[n][l]) / n;

  // Backtrack to reconstruct the lane assignment
  std::vector<int> lane_assignment(n);
  int curr_i = n;
  int curr_j = l;
  while (curr_j > 0) {
    int start_idx = parent[curr_i][curr_j];
    for (int idx = start_idx; idx < curr_i; ++idx) {
      int original_idx = swimmers[idx].second;
      lane_assignment[original_idx] = curr_j; // 1-indexed lane number
    }
    curr_i = start_idx;
    curr_j--;
  }

  // Output formatted results
  std::cout << std::fixed << std::setprecision(10) << max_avg_speed << "\n";
  for (int i = 0; i < n; ++i) {
    std::cout << lane_assignment[i] << (i + 1 == n ? "" : " ");
  }
  std::cout << "\n";

  return 0;
}

