// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_map>
#include <algorithm>

using namespace std;

struct Instruction {
    char type; // 'x' for column, 'y' for row
    int index; // 1-based index
    char color;
};

int N, M;
vector<string> grid;

// Run Kahn's Algorithm to find a valid topological order.
// Returns an empty vector if a cycle is detected.
vector<Instruction> get_topological_order(
    const vector<Instruction>& ops,
    const vector<pair<int, int>>& edges) 
{
    int V = ops.size();
    vector<vector<int>> adj(V);
    vector<int> in_degree(V, 0);

    for (const auto& [u, v] : edges) {
        adj[u].push_back(v);
        in_degree[v]++;
    }

    queue<int> q;
    for (int i = 0; i < V; ++i) {
        if (in_degree[i] == 0) q.push(i);
    }

    vector<Instruction> order;
    order.reserve(V);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(ops[u]);

        for (int v : adj[u]) {
            if (--in_degree[v] == 0) {
                q.push(v);
            }
        }
    }

    if ((int)order.size() != V) return {}; // Cycle detected
    return order;
}

// Evaluates a candidate background vector in O(NM) time.
// If transpose is false: vector is a Column Pattern of size N (Case A: all rows painted).
// If transpose is true: vector is a Row Pattern of size M (Case B: all columns painted).
vector<Instruction> evaluate_candidate(const vector<char>& bg, bool transpose) {
    int rows = transpose ? M : N;
    int cols = transpose ? N : M;

    vector<bool> active_col(cols, false);
    vector<char> col_color(cols, ' ');

    // 1. Validate that each painted column only has ONE color differing from bg
    for (int c = 0; c < cols; ++c) {
        for (int r = 0; r < rows; ++r) {
            char cell = transpose ? grid[c][r] : grid[r][c];
            if (cell != bg[r]) {
                active_col[c] = true;
                if (col_color[c] == ' ') {
                    col_color[c] = cell;
                } else if (col_color[c] != cell) {
                    return {}; // Conflict: column needs two different colors
                }
            }
        }
    }

    // 2. Build DAG operations and nodes
    vector<Instruction> ops;
    vector<int> col_node(cols, -1);

    for (int r = 0; r < rows; ++r) {
        ops.push_back({transpose ? 'x' : 'y', r + 1, bg[r]});
    }
    for (int c = 0; c < cols; ++c) {
        if (active_col[c]) {
            col_node[c] = ops.size();
            ops.push_back({transpose ? 'y' : 'x', c + 1, col_color[c]});
        }
    }

    // 3. Build precedence edges
    vector<pair<int, int>> edges;
    for (int c = 0; c < cols; ++c) {
        if (!active_col[c]) continue;
        int u_col = col_node[c];
        for (int r = 0; r < rows; ++r) {
            char cell = transpose ? grid[c][r] : grid[r][c];
            int u_row = r;
            if (cell == bg[r]) {
                // Row overwrote column -> col must precede row
                edges.push_back({u_col, u_row});
            } else if (cell == col_color[c]) {
                // Column overwrote row -> row must precede col
                edges.push_back({u_row, u_col});
            }
        }
    }

    return get_topological_order(ops, edges);
}

// Finds the optimal instructions for a given orientation in O(NM) average time
vector<Instruction> solve_orientation(bool transpose) {
    int rows = transpose ? M : N;
    int cols = transpose ? N : M;

    // Hash and group identical columns
    unordered_map<string, vector<int>> groups;
    for (int c = 0; c < cols; ++c) {
        string col_str;
        col_str.reserve(rows);
        for (int r = 0; r < rows; ++r) {
            col_str.push_back(transpose ? grid[c][r] : grid[r][c]);
        }
        groups[col_str].push_back(c);
    }

    // Sort unique patterns by frequency descending
    vector<pair<int, string>> sorted_patterns;
    for (auto& [str, indices] : groups) {
        sorted_patterns.push_back({(int)indices.size(), str});
    }
    sort(sorted_patterns.rbegin(), sorted_patterns.rend());

    vector<Instruction> best_solution;
    int best_ops = rows + cols + 1;

    // Test patterns in descending order of frequency
    for (const auto& [freq, pattern_str] : sorted_patterns) {
        // If this pattern cannot beat our best found solution, stop early
        if (rows + (cols - freq) >= best_ops) break;

        vector<char> bg(pattern_str.begin(), pattern_str.end());
        vector<Instruction> candidate_sol = evaluate_candidate(bg, transpose);

        if (!candidate_sol.empty()) {
            best_ops = candidate_sol.size();
            best_solution = candidate_sol;
            // Since patterns are sorted by frequency, the first valid one 
            // is guaranteed to be optimal for this orientation!
            break;
        }
    }

    return best_solution;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N >> M)) return 0;

    grid.resize(N);
    for (int i = 0; i < N; ++i) {
        cin >> grid[i];
    }

    // Solve Case A (All Rows Painted) and Case B (All Columns Painted)
    vector<Instruction> solA = solve_orientation(false);
    vector<Instruction> solB = solve_orientation(true);

    vector<Instruction> final_sol;
    if (solA.empty() && solB.empty()) {
        cout << "impossible\n";
        return 0;
    } else if (solA.empty()) {
        final_sol = solB;
    } else if (solB.empty()) {
        final_sol = solA;
    } else {
        final_sol = (solA.size() < solB.size()) ? solA : solB;
    }

    cout << final_sol.size() << "\n";
    for (const auto& op : final_sol) {
        cout << op.type << "=" << op.index << " " << op.color << "\n";
    }

    return 0;
}

