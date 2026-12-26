#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    for (int i = 0; i < 31; i++) {
        auto s = a[i % n];
        string found = "";
        vector<string> patterns = {"rest", "leg"};
        for (auto pattern : patterns) {
            for (int j = 0; j + pattern.length() <= s.length(); j++) {
                if (s.substr(j, pattern.length()) == pattern) {
                    found = pattern;
                }
            }
        }
        if (found == "") found = "arm";
        if (found == "leg") {
            cout << "\U0001F9BF";
        }
        if (found == "rest") {
            cout << "\U0001F93C";
        }
        if (found == "arm") {
            cout << "\U0001F9BE";
        }

        if (i == 30 || i % 7 == 6) cout << endl;
    }
}
