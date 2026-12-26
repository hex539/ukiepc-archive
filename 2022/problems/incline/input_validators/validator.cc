#include <iostream>
#include <string>
#include <vector>

int main() {
    int r, c;
    if (!(std::cin >> r >> c)) return 43;
    if (r < 1 || r > 1000 || c < 1 || c > 1000) return 43;

    int s_count = 0, t_count = 0;
    for (int i = 0; i < r; ++i) {
        std::string row;
        if (!(std::cin >> row) || static_cast<int>(row.size()) != c) return 43;
        for (int j = 0; j < c; ++j) {
            char ch = row[j];
            if (ch != '.' && ch != 'x' && ch != 's' && ch != 't') return 43;
            if ((i == 0 || i == r - 1 || j == 0 || j == c - 1) && ch != 'x') return 43;
            if (ch == 's') ++s_count;
            if (ch == 't') ++t_count;
        }
    }
    if (s_count != 1 || t_count != 1) return 43;

    std::string extra;
    if (std::cin >> extra) return 43;
    return 42;
}
