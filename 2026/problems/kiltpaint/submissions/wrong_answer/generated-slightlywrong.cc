// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

struct Instruction {
    char type; // 'x' for column, 'y' for row
    int index; // 1-based index
    char color;
};

// Global variables for dimensions and grid
int N, M;
vector<string> grid;

// Helper to run Topological Sort on the dependency graph.
// Returns an empty vector if a cycle is found.
vector<Instruction> solve_dag(const vector<Instruction>& operations, const vector<pair<int, int>>& edges) {
    int num_ops = operations.size();
    vector<vector<int>> adj(num_ops);
    vector<int> in_degree(num_ops, 0);

    for (const auto& edge : edges) {
        adj[edge.first].push_back(edge.second);
        in_degree[edge.second]++;
    }

    queue<int> q;
    for (int i = 0; i < num_ops; ++i) {
        if (in_degree[i] == 0) {
            q.push(i);
        }
    }

    vector<Instruction> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(operations[u]);

        for (int v : adj[u]) {
            if (--in_degree[v] == 0) {
                q.push(v);
            }
        }
    }

    if (order.size() != num_ops) {
        return {}; // Cycle detected
    }
    return order;
}

// Attempts to solve assuming a subset of dimensions are fixed to be painted.
// transpose = false: All rows are painted.
// transpose = true: All columns are painted.
vector<Instruction> try_solve(bool transpose) {
    int rows = transpose ? M : N;
    int cols = transpose ? N : M;

    // We keep track of which columns must be painted
    vector<bool> paint_col(cols, false);
    vector<char> col_color(cols, ' ');
    vector<char> row_color(rows, ' ');

    // 1. Assign colors and determine which columns are forced
    for (int r = 0; r < rows; ++r) {
        // Find the majority background color for row r
        // (In any valid grid, any cell that doesn't match its row's paint must match its column's paint)
        // If we don't paint a column, the pixel MUST match the row's color.
        // We look for a column that is NOT forced, but a simpler baseline is:
        // The row's color must be the character that appears at any cell where the column is NOT painted.
        // Since we don't know which columns are painted yet, we can determine the row's background color.
        // If a column is painted, its color is dictated by the cell where they intersect.
    }

    // A simpler way:
    // For each row, the background paint MUST match the color of at least one cell in that row.
    // If we assume a specific background color for each row (there can be up to 26 choices, but we only 
    // need to match the cells), we can solve this quickly.
    // Since rows/cols are <= 200, we can iterate over the possible background colors of rows, 
    // but actually, if row r is painted, its color must match some cell (r, c) which is NOT overwritten by column c.
    // Thus, row r's color is uniquely determined if there is at least one cell not overwritten.
    // If ALL cells in row r are overwritten, row r's color can be anything (it doesn't matter, we can pick any).
    // Let's find the valid colors.
    
    // To implement this robustly:
    // If a column c is painted, its color must be uniform across all cells (r, c) that are overwritten by c.
    // If we paint all rows, then for each column c:
    //   - If column c is NOT painted, then for all r, grid[r][c] must equal row_color[r].
    //   - If column c IS painted, its color must be the color of the cells where it overwrites the rows.
    // Since we want to MINIMIZE the number of painted columns, we should ONLY paint a column c if 
    // there exists some cell (r, c) where grid[r][c] != row_color[r].
    // This gives us a unique target color for each row r:
    // If column c is NOT painted, row_color[r] must match grid[r][c].
    // What if we greedily set row_color[r] to be the most frequent color in row r?
    // Let's find the row_color that minimizes the number of mismatched columns!
    // Since each mismatch forces us to paint that column, we want to choose row_color[r] to maximize 
    // the number of columns c that have NO mismatches (so they don't need to be painted).
    // However, columns that are painted can have any color, but they must be internally consistent:
    // All mismatched cells in column c must have the SAME color. If column c has multiple different 
    // mismatched colors, the configuration is invalid.
    
    // Let's scan all possible background colors for each row r:
    // Since N, M <= 200, we can determine the row colors directly:
    // If we choose row_color[r] for each row, we get a set of forced columns.
    // A column c is forced if there is some r where grid[r][c] != row_color[r].
    // All such forced r for a column c must have the same value grid[r][c], which becomes col_color[c].
    // If there's a conflict (column c needs to be two different colors), this row selection is invalid.
    
    // How do we find the optimal row colors? 
    // For each row r, there are at most 26 possible colors. But we can observe:
    // If column c is NOT painted, then row_color[r] must be exactly grid[r][c] for all r.
    // This means if we pick at least one column c to NOT be painted, its values define the row colors!
    // What if ALL columns are painted? Then we paint N rows and M columns, which is N+M operations.
    // If we want fewer than N+M operations, at least one column is NOT painted.
    // Let's iterate over which column `candidate_unpainted_c` is left unpainted:
    // This column completely fixes row_color[r] = grid[r][candidate_unpainted_c] for all r!
    
    int min_ops = rows + cols + 1;
    vector<Instruction> best_seq;

    // Baseline: Paint everything (N + M operations).
    // This is always valid if no other constraints prevent it, but we can usually do better.
    
    // We iterate over the column `unpainted_c` that we choose NOT to paint.
    for (int unpainted_c = 0; unpainted_c < cols; ++unpainted_c) {
        vector<char> r_color(rows);
        for (int r = 0; r < rows; ++r) {
            r_color[r] = transpose ? grid[unpainted_c][r] : grid[r][unpainted_c];
        }

        vector<bool> active_col(cols, false);
        vector<char> c_color(cols, ' ');
        bool possible = true;

        for (int c = 0; c < cols; ++c) {
            if (c == unpainted_c) continue;
            for (int r = 0; r < rows; ++r) {
                char cell = transpose ? grid[c][r] : grid[r][c];
                if (cell != r_color[r]) {
                    active_col[c] = true;
                    if (c_color[c] == ' ') {
                        c_color[c] = cell;
                    } else if (c_color[c] != cell) {
                        possible = false; // Contradiction in column color
                        break;
                    }
                }
            }
            if (!possible) break;
        }

        if (!possible) continue;

        // Construct operations list
        vector<Instruction> ops;
        // Nodes in our DAG: 
        // Rows: indices 0 to rows-1
        // Active Columns: mapped dynamically
        vector<int> col_node_idx(cols, -1);
        for (int r = 0; r < rows; ++r) {
            ops.push_back({transpose ? 'x' : 'y', r + 1, r_color[r]});
        }
        for (int c = 0; c < cols; ++c) {
            if (active_col[c]) {
                col_node_idx[c] = ops.size();
                ops.push_back({transpose ? 'y' : 'x', c + 1, c_color[c]});
            }
        }

        // Build directed edges based on cell colors
        vector<pair<int, int>> edges;
        for (int c = 0; c < cols; ++c) {
            if (!active_col[c]) continue;
            int c_node = col_node_idx[c];
            for (int r = 0; r < rows; ++r) {
                char cell = transpose ? grid[c][r] : grid[r][c];
                int r_node = r;
                if (cell == r_color[r]) {
                    // Cell matches row's color -> Row must be painted AFTER column (col -> row)
                    edges.push_back({c_node, r_node});
                } else if (cell == c_color[c]) {
                    // Cell matches column's color -> Column must be painted AFTER row (row -> col)
                    edges.push_back({r_node, c_node});
                } else {
                    possible = false;
                    break;
                }
            }
            if (!possible) break;
        }

        if (!possible) continue;

        vector<Instruction> seq = solve_dag(ops, edges);
        if (!seq.empty()) {
            if (seq.size() < min_ops) {
                min_ops = seq.size();
                best_seq = seq;
            }
        }
    }

    return best_seq;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> N >> M)) return 0;

    grid.resize(N);
    for (int i = 0; i < N; ++i) {
        cin >> grid[i];
    }

    // Solve for both Case A (All Rows Painted) and Case B (All Columns Painted)
    vector<Instruction> ans1 = try_solve(false); // Case A
    vector<Instruction> ans2 = try_solve(true);  // Case B

    vector<Instruction> final_ans;
    if (ans1.empty() && ans2.empty()) {
        cout << "impossible\n";
        return 0;
    } else if (ans1.empty()) {
        final_ans = ans2;
    } else if (ans2.empty()) {
        final_ans = ans1;
    } else {
        final_ans = (ans1.size() < ans2.size()) ? ans1 : ans2;
    }

    cout << final_ans.size() << "\n";
    for (const auto& op : final_ans) {
        cout << op.type << "=" << op.index << " " << op.color << "\n";
    }

    return 0;
}

