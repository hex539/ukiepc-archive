// Note: This code was generated via Gemini.
#include <bits/stdc++.h>
using namespace std;

struct SAResult {
    long long min_distance;
    vector<string> layout;
};

SAResult solve_simulated_annealing(
    const vector<string>& hops,
    int k,
    double time_limit_sec = 0.01L) {

    auto start_time = chrono::steady_clock::now();
    
    // 1. Map string names to integer IDs [0, k-1]
    unordered_map<string, int> name_to_id;
    vector<string> id_to_name;
    for (const auto& s : hops) {
        if (name_to_id.find(s) == name_to_id.end()) {
            name_to_id[s] = id_to_name.size();
            id_to_name.push_back(s);
        }
    }
    
    // Fill up to k if needed
    int dummy_count = 0;
    while ((int)id_to_name.size() < k) {
        string dummy = string("x") + (char)('a'+(dummy_count++));
        name_to_id[dummy] = id_to_name.size();
        id_to_name.push_back(dummy);
    }

    // 2. Build Adjacency Matrix
    vector<vector<int>> W(k, vector<int>(k, 0));
    for (size_t i = 0; i < hops.size() - 1; ++i) {
        int u = name_to_id[hops[i]];
        int v = name_to_id[hops[i+1]];
        if (u != v) {
            W[u][v]++;
            W[v][u]++;
        }
    }

    // 3. Initial State: Random or identity layout
    vector<int> layout(k);
    vector<int> pos(k);
    iota(layout.begin(), layout.end(), 0);
    
    mt19937 rng(1337);
    shuffle(layout.begin(), layout.end(), rng);
    for (int i = 0; i < k; ++i) pos[layout[i]] = i;

    // Calculate initial energy E
    long long current_energy = 0;
    for (int i = 0; i < k; ++i) {
        for (int j = i + 1; j < k; ++j) {
            if (W[i][j] > 0) {
                current_energy += 1LL * W[i][j] * abs(pos[i] - pos[j]);
            }
        }
    }

    long long best_energy = current_energy;
    vector<int> best_layout = layout;

    // 4. Simulated Annealing Parameters
    double T_initial = 1000.0;
    double T_final = 0.01;
    double T = T_initial;

    uniform_real_distribution<double> dist_01(0.0, 1.0);
    uniform_int_distribution<int> pick_node(0, k - 1);

    long long iterations = 0;

    // 5. Main Annealing Loop (Time-driven cooling)
    while (true) {
        // Periodically check time to avoid clock query overhead
        if ((iterations & 4095) == 0) {
            auto now = chrono::steady_clock::now();
            double elapsed = chrono::duration<double>(now - start_time).count();
            if (elapsed >= time_limit_sec) break;
            
            // Exponential temperature decay over time
            double progress = elapsed / time_limit_sec;
            T = T_initial * pow(T_final / T_initial, progress);
        }
        iterations++;

        // Pick two distinct positions to swap
        int p_u = pick_node(rng);
        int p_v = pick_node(rng);
        if (p_u == p_v) continue;

        int u = layout[p_u];
        int v = layout[p_v];

        // Compute delta E in O(k)
        long long delta = 0;
        for (int w = 0; w < k; ++w) {
            if (w == u || w == v) continue;
            int weight_diff = W[u][w] - W[v][w];
            if (weight_diff != 0) {
                int dist_diff = abs(p_v - pos[w]) - abs(p_u - pos[w]);
                delta += 1LL * weight_diff * dist_diff;
            }
        }

        // Metropolis acceptance criterion
        if (delta < 0 || dist_01(rng) < exp(-delta / T)) {
            // Accept swap
            current_energy += delta;
            swap(layout[p_u], layout[p_v]);
            pos[u] = p_v;
            pos[v] = p_u;

            if (current_energy < best_energy) {
                best_energy = current_energy;
                best_layout = layout;
            }
        }
    }

    // 6. Format Result
    vector<string> result_layout(k);
    for (int i = 0; i < k; ++i) {
        result_layout[i] = id_to_name[best_layout[i]];
    }

    return { best_energy, result_layout };
}

int main(){
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int k;
  if (!(cin >> k)) return 0;

  int n;
  if (!(cin >> n)) return 0;

  vector<string> names(n);
  for (auto &i : names) cin>>i;

  SAResult ans = solve_simulated_annealing(names,k);
  for (int i = 0; i < k; i++) {
    cout << ans.layout[i] << (i + 1 == k ? '\n' : ' ');
  }
}
