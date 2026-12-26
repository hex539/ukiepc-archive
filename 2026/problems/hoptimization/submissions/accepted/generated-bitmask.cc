// Note: This code was generated via Gemini.
#include <bits/stdc++.h>
using namespace std;

static const int MAXK = 16;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int k;
  if (!(cin >> k)) return 0;

  int n;
  if (!(cin >> n)) return 0;

  unordered_map<string, int> id;
  vector<string> names;
  long long w[MAXK][MAXK] = {};

  int prev = -1;
  for (int i = 0; i < n; ++i) {
    string s;
    cin >> s;
    auto it = id.find(s);
    int cur;
    if (it == id.end()) {
      cur = names.size();
      id[s] = cur;
      names.push_back(s);
    } else {
      cur = it->second;
    }

    if (prev >= 0 && prev != cur) {
      ++w[prev][cur];
      ++w[cur][prev];
    }
    prev = cur;
  }

  // Pad up to K distinct finger names if fewer were provided
  for (int i = 1; (int)names.size() < k; ++i) {
    string cand = string("extra") + ((char) ('a' + i - 1));
    if (id.count(cand)) continue;
    id[cand] = names.size();
    names.push_back(cand);
  }

  // 1. Precompute cut costs for all 2^K subsets
  int total_states = 1 << k;
  vector<long long> cut(total_states, 0);
  for (int mask = 1; mask < total_states; ++mask) {
    int v = __builtin_ctz(mask);
    int sub = mask ^ (1 << v);
    cut[mask] = cut[sub];
    for (int u = 0; u < k; ++u) {
      if ((sub >> u) & 1) {
        cut[mask] -= w[v][u]; // Edge (v, u) was crossing, now internal
      } else if (u != v) {
        cut[mask] += w[v][u]; // Edge (v, u) was external, now crossing
      }
    }
  }

  // 2. Bitmask DP
  vector<long long> dp(total_states, LLONG_MAX);
  vector<int> last_finger(total_states, -1);
  dp[0] = 0;

  for (int mask = 0; mask < total_states; ++mask) {
    if (dp[mask] == LLONG_MAX) continue;

    for (int v = 0; v < k; ++v) {
      if (!((mask >> v) & 1)) {
        int next_mask = mask | (1 << v);
        long long cost = dp[mask] + cut[next_mask];
        if (cost < dp[next_mask]) {
          dp[next_mask] = cost;
          last_finger[next_mask] = v;
        }
      }
    }
  }

  // 3. Reconstruct optimal sequence (from right to left)
  vector<int> order(k);
  int curr = total_states - 1;
  for (int i = k - 1; i >= 0; --i) {
    int v = last_finger[curr];
    order[i] = v;
    curr ^= (1 << v);
  }

  // 4. Print fingers in optimal left-to-right order
  for (int i = 0; i < k; ++i) {
    cout << names[order[i]] << (i+1 == k ? '\n' : ' ');
  }
  return 0;
}
