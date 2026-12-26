#include <assert.h>
#include <iostream>
#include <set>
#include <vector>

struct point {
    int x, y;

    bool operator < (point const &that) const {
        return x < that.x || x == that.x && y < that.y;
    }

    int ccw(point const &l, point const &r) {
        int vmul = (l.x - x) * (r.y - y) - (l.y - y) * (r.x - x);
        return vmul > 0 ? 1 : vmul < 0 ? -1 : 0;
    }
};

int main() {
    int n, m;
    std::cin >> n >> m;
    std::vector<point> v(n);
    std::set<point> used;
    for (int i = 0; i < n; ++i) {
        std::cin >> v[i].x >> v[i].y;
        used.insert(v[i]);
    }
    assert(used.size() == n); // some points coincide
    for (int i1 = 0; i1 < n; ++i1) {
        int i2 = (i1 + 1) % n;
        for (int j1 = i1 + 2; j1 < n; ++j1) {
            int j2 = (j1 + 1) % n;
            if (v[i1].ccw(v[i2], v[j1]) * v[i1].ccw(v[i2], v[j2]) < 0 &&
                v[j1].ccw(v[j2], v[i1]) * v[j1].ccw(v[j2], v[i2]) < 0) {
                assert(false); // they intersect
            }
        }
    }
    return 42;
}
