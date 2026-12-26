// Note: This code was generated via Gemini.
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

struct Move {
    char type; // 'y' for row, 'x' for col
    int index;
    char color;
};

int main() {
    // Optimize standard I/O operations
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;
    if (!(cin >> N >> M)) return 0;

    vector<string> grid(N);
    for (int i = 0; i < N; ++i) {
        cin >> grid[i];
    }

    // color_counts[0][i][c] -> count of color 'c' in row i
    // color_counts[1][j][c] -> count of color 'c' in col j
    vector<vector<vector<int>>> color_counts(2);
    color_counts[0].assign(N, vector<int>(26, 0));
    color_counts[1].assign(M, vector<int>(26, 0));

    // unique_colors[0][i] -> number of distinct colors in row i
    // unique_colors[1][j] -> number of distinct colors in col j
    vector<vector<int>> unique_colors(2);
    unique_colors[0].assign(N, 0);
    unique_colors[1].assign(M, 0);

    // Track total non-wildcard pixels remaining in each line
    vector<vector<int>> active_pixels(2);
    active_pixels[0].assign(N, M);
    active_pixels[1].assign(M, N);

    // Populate initial counts
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            int c = grid[i][j] - 'a';
            
            if (color_counts[0][i][c] == 0) unique_colors[0][i]++;
            color_counts[0][i][c]++;

            if (color_counts[1][j][c] == 0) unique_colors[1][j]++;
            color_counts[1][j][c]++;
        }
    }

    // Queue stores pairs of {type, index} where type 0 = row, 1 = col
    queue<pair<int, int>> q;
    vector<vector<bool>> visited(2);
    visited[0].assign(N, false);
    visited[1].assign(M, false);

    // A line is a candidate if it has exactly 1 unique color remaining
    for (int i = 0; i < N; ++i) {
        if (unique_colors[0][i] <= 1) {
            q.push({0, i});
            visited[0][i] = true;
        }
    }
    for (int j = 0; j < M; ++j) {
        if (unique_colors[1][j] <= 1) {
            q.push({1, j});
            visited[1][j] = true;
        }
    }

    vector<Move> reverse_ans;
    int remaining_pixels = N * M;

    while (!q.empty()) {
        auto [type, idx] = q.front();
        q.pop();

        // Determine the color to paint. 
        // If the line is already entirely wildcards, pick any arbitrary color (e.g., 'a')
        char choice_color = 'a';
        for (int c = 0; c < 26; ++c) {
            if (color_counts[type][idx][c] > 0) {
                choice_color = 'a' + c;
                break;
            }
        }

        // Record the move
        reverse_ans.push_back({type == 0 ? 'y' : 'x', idx + 1, choice_color});

        // Erase the line and update perpendicular lines
        if (type == 0) { // Row
            int i = idx;
            for (int j = 0; j < M; ++j) {
                if (grid[i][j] != '?') {
                    int c = grid[i][j] - 'a';
                    grid[i][j] = '?';
                    remaining_pixels--;

                    // Update column j
                    color_counts[1][j][c]--;
                    active_pixels[1][j]--;
                    if (color_counts[1][j][c] == 0) {
                        unique_colors[1][j]--;
                    }

                    // Check if column j becomes a candidate
                    if (!visited[1][j] && unique_colors[1][j] <= 1) {
                        q.push({1, j});
                        visited[1][j] = true;
                    }
                }
            }
        } else { // Column
            int j = idx;
            for (int i = 0; i < N; ++i) {
                if (grid[i][j] != '?') {
                    int c = grid[i][j] - 'a';
                    grid[i][j] = '?';
                    remaining_pixels--;

                    // Update row i
                    color_counts[0][i][c]--;
                    active_pixels[0][i]--;
                    if (color_counts[0][i][c] == 0) {
                        unique_colors[0][i]--;
                    }

                    // Check if row i becomes a candidate
                    if (!visited[0][i] && unique_colors[0][i] <= 1) {
                        q.push({0, i});
                        visited[0][i] = true;
                    }
                }
            }
        }
    }

    // If there are still pixels left un-erased, a valid configuration is impossible
    if (remaining_pixels > 0) {
        cout << "no\n";
    } else {
        // Reverse the order since we solved it backward
        reverse(reverse_ans.begin(), reverse_ans.end());
        
        cout << reverse_ans.size() << "\n";
        for (const auto& move : reverse_ans) {
            cout << move.type << "=" << move.index << " " << move.color << "\n";
        }
    }

    return 0;
}
