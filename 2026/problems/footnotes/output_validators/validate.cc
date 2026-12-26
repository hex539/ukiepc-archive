#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

const int CORRECT = 42;
const int WRONG_ANSWER = 43;
const int JUDGE_ERROR = 1;

// Trims leading and trailing whitespace characters (including CRLF)
void trim(string &s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ' || s.back() == '\t' || s.back() == '\n')) {
        s.pop_back();
    }
    size_t start = 0;
    while (start < s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')) {
        start++;
    }
    s = s.substr(start);
}

// Counts lowercase Latin letters 'a' through 'z'
int count_letters(const string &str) {
    int cnt = 0;
    for (char c : str) {
        if (c >= 'a' && c <= 'z') cnt++;
    }
    return cnt;
}

// Counts non-overlapping occurrences of a substring
int count_occurrences(const string &str, const string &sub) {
    int cnt = 0;
    size_t pos = 0;
    while ((pos = str.find(sub, pos)) != string::npos) {
        cnt++;
        pos += sub.size();
    }
    return cnt;
}

// Verifies that all square brackets are strictly valid [1] or [2] references
bool validate_square_brackets(const string &str) {
    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '[') {
            if (i + 2 >= str.size()) return false;
            if ((str[i + 1] != '1' && str[i + 1] != '2') || str[i + 2] != ']') return false;
            i += 2;
        } else if (str[i] == ']') {
            return false;
        }
    }
    return true;
}

// Checks that round brackets are properly balanced, ignoring [1] and [2]
bool is_balanced(const string &str) {
    int depth = 0;
    for (size_t i = 0; i < str.size(); ++i) {
        if (i + 2 < str.size() && str[i] == '[' && (str[i + 1] == '1' || str[i + 1] == '2') && str[i + 2] == ']') {
            i += 2;
            continue;
        }
        if (str[i] == '(') {
            depth++;
        } else if (str[i] == ')') {
            depth--;
            if (depth < 0) return false;
        }
    }
    return depth == 0;
}

// Parses a footnote definition line (e.g. "[1] text..." or "[2]text...")
bool parse_footnote_definition(const string &line, int &id, string &content) {
    if (line.size() < 3 || line[0] != '[' || (line[1] != '1' && line[1] != '2') || line[2] != ']') {
        return false;
    }
    id = line[1] - '0';
    size_t start = 3;
    while (start < line.size() && (line[start] == ' ' || line[start] == '\t')) {
        start++;
    }
    content = line.substr(start);
    return true;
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

    if (!data.is_open()) {
        cerr << "Failed to open input data file: " << argv[1] << endl;
        return JUDGE_ERROR;
    }
    if (!jury.is_open()) {
        cerr << "Failed to open jury answer file: " << argv[2] << endl;
        return JUDGE_ERROR;
    }

    // 2. Read test case input and jury verdict
    string s;
    if (!(data >> s)) {
        cerr << "Failed to read input string s from data.in" << endl;
        return JUDGE_ERROR;
    }

    string jury_first_token;
    if (!(jury >> jury_first_token)) {
        cerr << "Failed to read jury answer" << endl;
        return JUDGE_ERROR;
    }
    bool jury_is_impossible = (jury_first_token == "impossible");

    // 3. Read team's output lines
    string line1;
    while (getline(team, line1)) {
        trim(line1);
        if (!line1.empty()) break;
    }

    if (line1.empty()) {
        cout << "Empty output" << endl;
        return WRONG_ANSWER;
    }

    // 4. Handle "impossible" answers
    if (line1 == "impossible") {
        string extra;
        if (team >> extra) {
            cout << "Trailing output after 'impossible'" << endl;
            return WRONG_ANSWER;
        }
        if (jury_is_impossible) {
            return CORRECT;
        } else {
            cout << "Team claimed impossible, but a valid solution exists" << endl;
            return WRONG_ANSWER;
        }
    }

    // 5. Read remaining lines for 3-line format
    string line2, line3;
    while (getline(team, line2)) {
        trim(line2);
        if (!line2.empty()) break;
    }
    if (line2.empty()) {
        cout << "Expected 3 output lines, received only 1" << endl;
        return WRONG_ANSWER;
    }

    while (getline(team, line3)) {
        trim(line3);
        if (!line3.empty()) break;
    }
    if (line3.empty()) {
        cout << "Expected 3 output lines, received only 2" << endl;
        return WRONG_ANSWER;
    }

    // Ensure no additional non-whitespace content remains
    string trailing_token;
    if (team >> trailing_token) {
        cout << "Trailing output detected after 3 lines" << endl;
        return WRONG_ANSWER;
    }

    // 6. Parse footnote definitions from lines 2 and 3
    int id2 = 0, id3 = 0;
    string content2, content3;
    if (!parse_footnote_definition(line2, id2, content2)) {
        cout << "Line 2 must start with footnote label [1] or [2]" << endl;
        return WRONG_ANSWER;
    }
    if (!parse_footnote_definition(line3, id3, content3)) {
        cout << "Line 3 must start with footnote label [1] or [2]" << endl;
        return WRONG_ANSWER;
    }
    if (id2 == id3) {
        cout << "Lines 2 and 3 must define different footnotes ([1] and [2])" << endl;
        return WRONG_ANSWER;
    }

    string f1 = (id2 == 1) ? content2 : content3;
    string f2 = (id2 == 2) ? content2 : content3;

    // 7. Validate that all square brackets are strictly [1] or [2]
    if (!validate_square_brackets(line1) || !validate_square_brackets(f1) || !validate_square_brackets(f2)) {
        cout << "Invalid or malformed square brackets detected" << endl;
        return WRONG_ANSWER;
    }

    // 8. Validate reference counts and DAG topology
    int c1_line1 = count_occurrences(line1, "[1]");
    int c2_line1 = count_occurrences(line1, "[2]");
    int c1_f1 = count_occurrences(f1, "[1]");
    int c2_f1 = count_occurrences(f1, "[2]");
    int c1_f2 = count_occurrences(f2, "[1]");
    int c2_f2 = count_occurrences(f2, "[2]");

    if (c1_line1 + c1_f1 + c1_f2 != 1) {
        cout << "Footnote [1] must be referenced exactly once" << endl;
        return WRONG_ANSWER;
    }
    if (c2_line1 + c2_f1 + c2_f2 != 1) {
        cout << "Footnote [2] must be referenced exactly once" << endl;
        return WRONG_ANSWER;
    }
    if (c1_f1 != 0) {
        cout << "Footnote [1] cannot reference itself" << endl;
        return WRONG_ANSWER;
    }
    if (c2_f2 != 0) {
        cout << "Footnote [2] cannot reference itself" << endl;
        return WRONG_ANSWER;
    }
    if (c1_line1 + c2_line1 == 0) {
        cout << "Main text must contain at least one footnote reference" << endl;
        return WRONG_ANSWER;
    }

    // 9. Verify matched round brackets within components
    if (!is_balanced(line1)) {
        cout << "Round brackets in main text are not properly matched" << endl;
        return WRONG_ANSWER;
    }
    if (!is_balanced(f1)) {
        cout << "Round brackets in footnote [1] are not properly matched" << endl;
        return WRONG_ANSWER;
    }
    if (!is_balanced(f2)) {
        cout << "Round brackets in footnote [2] are not properly matched" << endl;
        return WRONG_ANSWER;
    }

    // 10. Verify letter counts
    int total_letters = count_letters(s);
    if (total_letters % 3 != 0) {
        cout << "Total Latin letters not divisible by 3; solution should be impossible" << endl;
        return WRONG_ANSWER;
    }

    int target_letters = total_letters / 3;
    if (count_letters(line1) != target_letters) {
        cout << "Main text does not contain exactly one-third of the Latin letters ("
             << count_letters(line1) << " vs " << target_letters << ")" << endl;
        return WRONG_ANSWER;
    }
    if (count_letters(f1) != target_letters) {
        cout << "Footnote [1] does not contain exactly one-third of the Latin letters ("
             << count_letters(f1) << " vs " << target_letters << ")" << endl;
        return WRONG_ANSWER;
    }
    if (count_letters(f2) != target_letters) {
        cout << "Footnote [2] does not contain exactly one-third of the Latin letters ("
             << count_letters(f2) << " vs " << target_letters << ")" << endl;
        return WRONG_ANSWER;
    }

    // 11. Reconstruct original string by expanding footnotes into brackets
    string expanded_f1 = f1;
    string expanded_f2 = f2;

    if (c2_f1 == 1) {
        // Footnote 1 references footnote 2
        string temp = "";
        for (size_t i = 0; i < f1.size(); ++i) {
            if (i + 2 < f1.size() && f1[i] == '[' && f1[i + 1] == '2' && f1[i + 2] == ']') {
                temp += "(" + f2 + ")";
                i += 2;
            } else {
                temp += f1[i];
            }
        }
        expanded_f1 = temp;
    } else if (c1_f2 == 1) {
        // Footnote 2 references footnote 1
        string temp = "";
        for (size_t i = 0; i < f2.size(); ++i) {
            if (i + 2 < f2.size() && f2[i] == '[' && f2[i + 1] == '1' && f2[i + 2] == ']') {
                temp += "(" + f1 + ")";
                i += 2;
            } else {
                temp += f2[i];
            }
        }
        expanded_f2 = temp;
    }

    string reconstructed = "";
    for (size_t i = 0; i < line1.size(); ++i) {
        if (i + 2 < line1.size() && line1[i] == '[' && line1[i + 1] == '1' && line1[i + 2] == ']') {
            reconstructed += "(" + expanded_f1 + ")";
            i += 2;
        } else if (i + 2 < line1.size() && line1[i] == '[' && line1[i + 1] == '2' && line1[i + 2] == ']') {
            reconstructed += "(" + expanded_f2 + ")";
            i += 2;
        } else {
            reconstructed += line1[i];
        }
    }

    if (reconstructed != s) {
        cout << "Reconstructed message does not match original input string" << endl;
        return WRONG_ANSWER;
    }

    // 12. Check for judge inconsistency
    if (jury_is_impossible) {
        cerr << "Judge Error: Jury returned impossible, but team found a valid decomposition." << endl;
        return JUDGE_ERROR;
    }

    return CORRECT;
}

