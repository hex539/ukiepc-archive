// Note: This code was generated via Gemini.
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Quick I/O
void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
}

int main() {
    fast_io();

    string s;
    if (!(cin >> s)) return 0;

    int n = s.length();
    int max_nodes = n / 2 + 2;

    // Parallel arrays for fast access
    vector<int> parent(max_nodes, -1);
    vector<int> start_idx(max_nodes, -1);
    vector<int> end_idx(max_nodes, -1);
    vector<int> letter_count(max_nodes, 0);
    vector<int> subtree_letter_count(max_nodes, 0);
    vector<vector<int>> children(max_nodes);

    int curr_node = 0;
    int next_node_id = 1;
    vector<int> all_nodes;
    all_nodes.reserve(max_nodes);

    // 1. Parse parenthesized expressions
    for (int i = 0; i < n; ++i) {
        char c = s[i];
        if (c == '(') {
            int node_id = next_node_id++;
            parent[node_id] = curr_node;
            start_idx[node_id] = i;
            children[curr_node].push_back(node_id);
            all_nodes.push_back(node_id);
            curr_node = node_id;
        } else if (c == ')') {
            end_idx[curr_node] = i;
            curr_node = parent[curr_node];
        } else {
            letter_count[curr_node]++;
        }
    }

    start_idx[0] = -1;
    end_idx[0] = n;

    // 2. Compute subtree letter counts bottom-up
    for (auto it = all_nodes.rbegin(); it != all_nodes.rend(); ++it) {
        int node_id = *it;
        int sc = letter_count[node_id];
        for (int child_id : children[node_id]) {
            sc += subtree_letter_count[child_id];
        }
        subtree_letter_count[node_id] = sc;
    }

    int sc = letter_count[0];
    for (int child_id : children[0]) {
        sc += subtree_letter_count[child_id];
    }
    subtree_letter_count[0] = sc;

    int L = subtree_letter_count[0];
    if (L % 3 != 0) {
        cout << "impossible\n";
        return 0;
    }
    int K = L / 3;

    int fn1_node = -1, fn2_node = -1;

    // Case 1: Check for disjoint nodes with subtree count equal to K
    vector<int> nodes_K;
    for (int node_id : all_nodes) {
        if (subtree_letter_count[node_id] == K) {
            nodes_K.push_back(node_id);
        }
    }

    if (nodes_K.size() >= 2) {
        int min_end = 2e9;
        int best_x = -1;
        for (int y : nodes_K) {
            if (min_end < start_idx[y]) {
                fn1_node = best_x;
                fn2_node = y;
                break;
            }
            if (end_idx[y] < min_end) {
                min_end = end_idx[y];
                best_x = y;
            }
        }
    }

    bool nested_case = false;

    // Case 2: Check for nested nodes (ancestor of count 2K and descendant of count K)
    if (fn1_node == -1) {
        vector<int> path = {0};
        vector<int> active_2K;
        if (subtree_letter_count[0] == 2 * K) {
            active_2K.push_back(0);
        }

        for (int node_id : all_nodes) {
            while (!path.empty() && path.back() != parent[node_id]) {
                int popped = path.back();
                path.pop_back();
                if (subtree_letter_count[popped] == 2 * K) {
                    active_2K.pop_back();
                }
            }

            if (subtree_letter_count[node_id] == K && !active_2K.empty()) {
                fn1_node = active_2K.back();
                fn2_node = node_id;
                nested_case = true;
                break;
            }

            path.push_back(node_id);
            if (subtree_letter_count[node_id] == 2 * K) {
                active_2K.push_back(node_id);
            }
        }
    }

    if (fn1_node == -1) {
        cout << "impossible\n";
        return 0;
    }

    // 3. Reconstruct output strings using C++ substring slices
    string main_text, fn1_text, fn2_text;
    if (nested_case) {
        // fn1_node is the ancestor, fn2_node is the descendant
        main_text = s.substr(0, start_idx[fn1_node]) + "[1]" + s.substr(end_idx[fn1_node] + 1);
        fn1_text = s.substr(start_idx[fn1_node] + 1, start_idx[fn2_node] - start_idx[fn1_node] - 1) + "[2]" + s.substr(end_idx[fn2_node] + 1, end_idx[fn1_node] - end_idx[fn2_node] - 1);
        fn2_text = s.substr(start_idx[fn2_node] + 1, end_idx[fn2_node] - start_idx[fn2_node] - 1);
    } else {
        // Disjoint case: order by start index to maintain [1] and [2] sequence
        if (start_idx[fn1_node] > start_idx[fn2_node]) {
            swap(fn1_node, fn2_node);
        }
        main_text = s.substr(0, start_idx[fn1_node]) + "[1]" + s.substr(end_idx[fn1_node] + 1, start_idx[fn2_node] - end_idx[fn1_node] - 1) + "[2]" + s.substr(end_idx[fn2_node] + 1);
        fn1_text = s.substr(start_idx[fn1_node] + 1, end_idx[fn1_node] - start_idx[fn1_node] - 1);
        fn2_text = s.substr(start_idx[fn2_node] + 1, end_idx[fn2_node] - start_idx[fn2_node] - 1);
    }

    cout << main_text << "\n";
    cout << "[1] " << fn1_text << "\n";
    cout << "[2] " << fn2_text << "\n";

    return 0;
}

