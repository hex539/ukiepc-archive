// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

/**
 * Faster solution with convex hull + lagrange optimisation.
 */

struct Line {
  long long m, c;
  int idx;
  long long eval(long long x) const {
    return m * x + c;
  }
};

// Intersection check using __int128 to prevent overflow
inline bool is_redundant(const Line& l1, const Line& l2, const Line& l3) {
  __int128 num1 = static_cast<__int128>(l3.c - l2.c) * (l1.m - l2.m);
  __int128 num2 = static_cast<__int128>(l2.c - l1.c) * (l2.m - l3.m);
  return num1 <= num2;
}

// O(N) DP for a fixed penalty C
pair<long long, vector<int>> run_dp(int n, const vector<long long>& u, long long C, vector<int>& parent_out) {
  vector<long long> dp(n + 1, -1);
  vector<int> cnt(n + 1, 0);
  dp[0] = 0;

  vector<Line> dq;
  int head = 0;

  for (int i = 1; i <= n; ++i) {
    // Insert line from previous state
    int k = i;
    if (dp[k - 1] != -1) {
      long long m = u[k - 1];
      long long c = dp[k - 1] - (k - 1) * u[k - 1] - C;
      Line l3{m, c, k - 1};

      while (static_cast<int>(dq.size()) - head >= 2) {
        const Line& l1 = dq[dq.size() - 2];
        const Line& l2 = dq[dq.size() - 1];
        if (l2.m == m) {
          if (c >= l2.c) {
            dq.pop_back();
            continue;
          } else {
            goto skip_add;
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
          if (c >= dq.back().c) dq.pop_back();
          else goto skip_add;
        }
      }
      dq.push_back(l3);
    }
    skip_add:

    // Query optimal line at x = i
    while (static_cast<int>(dq.size()) - head >= 2 && dq[head].eval(i) <= dq[head + 1].eval(i)) {
      head++;
    }

    dp[i] = dq[head].eval(i);
    int best_k = dq[head].idx;
    parent_out[i] = best_k;
    cnt[i] = cnt[best_k] + 1;
  }
  return {dp[n], cnt};
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int n, l;
  if (!(cin >> n >> l)) return 0;

  vector<pair<long long, int>> swimmers(n);
  for (int i = 0; i < n; ++i) {
    cin >> swimmers[i].first;
    swimmers[i].second = i;
  }

  sort(swimmers.begin(), swimmers.end());
  vector<long long> u(n);
  for (int i = 0; i < n; ++i) u[i] = swimmers[i].first;

  // Binary search over the penalty C
  long long low = 0, high = 2e12, ans_C = 0;
  vector<int> parent(n + 1, -1);

  while (low <= high) {
    long long mid = low + (high - low) / 2;
    auto [dp_val, cnt] = run_dp(n, u, mid, parent);
    if (cnt[n] >= l) {
      ans_C = mid;
      low = mid + 1; // Try to use fewer lanes by increasing penalty
    } else {
      high = mid - 1; // Use more lanes by decreasing penalty
    }
  }

  // Run the DP with the optimal penalty to reconstruct
  auto [dp_val, cnt] = run_dp(n, u, ans_C, parent);
  long long max_sum = dp_val + l * ans_C;
  double max_avg_speed = static_cast<double>(max_sum) / n;

  // 1. Backtrack all blocks into a list of segments [start, end)
  vector<pair<int, int>> blocks;
  int curr = n;
  while (curr > 0) {
    int prev = parent[curr];
    blocks.push_back({prev, curr});
    curr = prev;
  }
  reverse(blocks.begin(), blocks.end());

  // 2. Assign blocks to exactly L lanes
  vector<int> lane_assignment(n);
  int current_lane = 1;
  for (size_t b = 0; b < blocks.size(); ++b) {
    auto [start_idx, end_idx] = blocks[b];
    for (int idx = start_idx; idx < end_idx; ++idx) {
      lane_assignment[swimmers[idx].second] = current_lane;
    }
    // Advance lane number only if we have enough blocks left to fill remaining lanes
    if (blocks.size() - 1 - b >= static_cast<size_t>(l - current_lane) && current_lane < l) {
      current_lane++;
    }
  }

  cout << fixed << setprecision(10) << max_avg_speed << "\n";
  for (int i = 0; i < n; ++i) {
    cout << lane_assignment[i] << (i + 1 == n ? "" : " ");
  }
  cout << "\n";

  return 0;
}

