#include <iostream>
#include <set>
#include <string>
#include <utility>

int main() {
    int n, h;
    if (!(std::cin >> n >> h)) return 43;
    if (n < 1 || n > 100 || h <= 100 || h > 10000) return 43;

    std::set<std::pair<int, int>> seen;
    for (int i = 0; i < n; ++i) {
        int x, y, v;
        std::string c;
        if (!(std::cin >> x >> y >> c >> v)) return 43;
        if (x < 0 || x > 10000 || y < 0 || y > 10000) return 43;
        if (c.empty() || c.size() > 10) return 43;
        for (char ch : c) {
            if (ch < 'a' || ch > 'z') return 43;
        }
        if (v < 1 || v > 1000) return 43;
        if (!seen.emplace(x, y).second) return 43;
    }

    std::string extra;
    if (std::cin >> extra) return 43;
    return 42;
}
