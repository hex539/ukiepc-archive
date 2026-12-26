#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <cmath>

using namespace std;

// Standard ICPC/Kattis/DOMjudge exit codes expected by the harness
const int CORRECT = 42;
const int WRONG_ANSWER = 43;
const int JUDGE_ERROR = 1;

const int MAXK = 16;

// Helper to calculate total hopping distance for a given layout
long long calculate_distance(const vector<string>& hops, const vector<string>& layout) {
    unordered_map<string, int> pos;
    for (int i = 0; i < layout.size(); ++i) {
        pos[layout[i]] = i;
    }
    
    long long total_dist = 0;
    for (size_t i = 0; i < hops.size() - 1; ++i) {
        // If either consecutive hop name is not present in the layout mapping,
        // it means the team failed to place a required name from the input.
        if (pos.find(hops[i]) == pos.end() || pos.find(hops[i+1]) == pos.end()) {
            return -1; // Invalid layout
        }
        total_dist += abs(pos[hops[i]] - pos[hops[i+1]]);
    }
    return total_dist;
}

int main(int argc, char** argv) {
    // 1. Setup streams based on the requested harness
    if (argc != 3 && argc != 4) {
        cerr << "usage: " << argv[0] << " data.in jury.ans (./feedback) < team.ans" << endl;
        return JUDGE_ERROR;
    }

    ifstream data(argv[1]);
    ifstream jury(argv[2]);
    istream &team = cin;

    if (argc == 4) {
        // Redirect stdout to feedback file
        string feedback_path = string(argv[3]) + "/feedback.txt";
        if (!freopen(feedback_path.c_str(), "w", stdout)) {
            cerr << "Failed to open feedback file: " << feedback_path << endl;
            return JUDGE_ERROR;
        }
    }

    // 2. Read and parse input data
    int k,n;
    if (!(data >> k >> n)) {
        cout << "Judge error: Cannot read 'k' and 'n' from input data." << endl;
        return JUDGE_ERROR;
    }

    vector<string> hops(n);
    unordered_set<string> unique_input_names;
    for (int i = 0; i < n; ++i) {
        data >> hops[i];
        unique_input_names.insert(hops[i]);
    }

    // 3. Read Jury's Layout and calculate optimal distance
    vector<string> jury_layout(k);
    for (int i = 0; i < k; ++i) {
        if (!(jury >> jury_layout[i])) {
            cout << "Judge error: Cannot read jury output." << endl;
            return JUDGE_ERROR;
        }
    }
    long long jury_distance = calculate_distance(hops, jury_layout);
    if (jury_distance == -1) {
        cout << "Judge error: Jury layout does not cover all input hops." << endl;
        return JUDGE_ERROR;
    }

    // 4. Read and Validate Team's Layout
    vector<string> team_layout(k);
    unordered_set<string> team_names_set;
    for (int i = 0; i < k; ++i) {
        if (!(team >> team_layout[i])) {
            cout << "Wrong Answer: Team output has fewer than " << k << " cell names." << endl;
            return WRONG_ANSWER;
        }
        
        // Validate name format
        if (team_layout[i].length() < 1 || team_layout[i].length() > 10) {
            cout << "Wrong Answer: Name \"" << team_layout[i] << "\" has invalid length." << endl;
            return WRONG_ANSWER;
        }
        for (char c : team_layout[i]) {
            if (c < 'a' || c > 'z') {
                cout << "Wrong Answer: Name \"" << team_layout[i] << "\" contains non-lowercase characters." << endl;
                return WRONG_ANSWER;
            }
        }
        team_names_set.insert(team_layout[i]);
    }

    // Ensure there are no extra strings in the team's output
    string extra;
    if (team >> extra) {
        cout << "Wrong Answer: Team output contains extra tokens." << endl;
        return WRONG_ANSWER;
    }

    // Ensure all elements in the layout are distinct
    if (team_names_set.size() != k) {
        cout << "Wrong Answer: Team layout contains duplicate cell names." << endl;
        return WRONG_ANSWER;
    }

    // Ensure the layout contains all unique names that were present in the input
    for (const auto& name : unique_input_names) {
        if (team_names_set.find(name) == team_names_set.end()) {
            cout << "Wrong Answer: Layout is missing required input name: \"" << name << "\"." << endl;
            return WRONG_ANSWER;
        }
    }

    // 5. Calculate and verify optimal hopping distance
    long long team_distance = calculate_distance(hops, team_layout);
    if (team_distance == -1) {
        // Defensive check (should be caught by the previous unique_input_names loop)
        cout << "Wrong Answer: Team layout is missing required path transitions." << endl;
        return WRONG_ANSWER;
    }

    if (team_distance > jury_distance) {
        cout << "Wrong Answer: Hopping distance (" << team_distance 
             << "m) is suboptimal. Jury achieved " << jury_distance << "m." << endl;
        return WRONG_ANSWER;
    } else if (team_distance < jury_distance) {
        // This suggests either a code bug in the validator or an incorrect jury solution.
        cout << "Judge error: Team found a better solution (" << team_distance 
             << "m) than the jury (" << jury_distance << "m)!" << endl;
        return JUDGE_ERROR;
    }

    // Everything checks out!
    cout << "Correct! Achieved minimal distance: " << team_distance << "m." << endl;
    return CORRECT;
}

