#include <bits/stdc++.h>
using namespace std;
#define int long long
#define all(x) begin(x), end(x)
#define ld long double
const ld eps = 1e-10;

struct point{
    ld x, y;

    explicit point(ld x = 0, ld y = 0) : x(x), y(y) {}
    bool operator==(point p) const {
        return x == p.x && y == p.y;
    }
    bool operator<(point p) const {
        return tie(x, y) < tie(p.x, p.y);
    }
    point operator-(point p) const {
        return point(x - p.x, y - p.y);
    }
    point operator*(ld d) {
        return point(x * d, y * d);
    }
    point operator/(ld d) {
        return point(x / d, y / d);
    }
    point operator+(point p) const {
        return point(x + p.x, y + p.y);
    }
    ld cross(point p) const{
        return x * p.y - y * p.x;
    }
    ld cross(point a, point b) const {
        return (a - *this).cross(b - *this);
    }
    ld dot(point p) const {
        return x * p.x + y * p.y;
    }
    ld dist2() const {
        return x * x + y * y;
    }
    ld dist() const {
        return sqrt(dist2());
    }
    point perp() const {
        return point(-y, x);
    }
};
struct line{
    point a, b;
};

point sub(point a, point b) {
    return point(a.x - b.x, a.y - b.y);
}
ld cross(point a, point b) {
    return a.x * b.y - a.y * b.x;
}
int sgn(ld x) {
    return (x > 0) - (x < 0);
}
ld linedist(const point &a, const point &b, const point &p) {
    return (b-a).cross(p-a)/(b-a).dist();
}
ld segdist(point &s, point &e, point &p) {
    if (s == e) return (p - s).dist();
    auto d = (e-s).dist2();
    auto t = min(d, max(.0L, (p-s).dot(e-s)));
    return ((p-s)*d-(e-s)*t).dist()/d;
}
bool onsegment(point s, point e, point p) {
    return segdist(s, e, p) <= eps;
}
vector<point> intersect(line l1, line l2) {
    point a = l1.a, b = l1.b, c = l2.a, d = l2.b;

    auto oa = c.cross(d, a), ob = c.cross(d, b), 
        oc = a.cross(b, c), od = a.cross(b, d);
    if(sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0) {
        return {(a * ob - b * oa) / (ob - oa)};
    }

    set<point> s;
    if(onsegment(c, d, a)) s.insert(a);
    if(onsegment(c, d, b)) s.insert(b);
    if(onsegment(a, b, c)) s.insert(c);
    if(onsegment(a, b, d)) s.insert(d);
    return {all(s)};
}

point reflect(point p, line l) {
    point normal = (l.b - l.a).perp();
    normal = normal / normal.dist();

    ld dist = linedist(l.a, l.b, p);

    return p - (normal * (2 * dist));
}

line reflectline(line a, line l) {
    return {reflect(a.a, l), reflect(a.b, l)};
}

ld area(vector<point>& arr) {
    ld a1 = 0, a2 = 0;
    int n = arr.size();
    for(int i = 0; i < n; i++) {
        a1 += arr[i].x * arr[(i + 1) % n].y;
        a2 += arr[i].y * arr[(i + 1) % n].x;
    }
    return abs(a1 - a2) / 2;
}

vector<point> shape, original, conv;
vector<line> sh, org, con;
int n, m;
ld orgarea;

bool possible(ld scale) {
    conv.clear();
    con.clear();

    for(auto x: shape) {
        conv.push_back(point(x.x * scale, x.y * scale));
    }
    if(area(conv) > orgarea) return false;

    for(int i = 0; i < n; i++) {
        con.push_back({conv[i], conv[(i + 1) % n]});
    }

    for(line a: con) {
        for(line b: org) {
            if(intersect(a, b).size() > 0) return false;
        }
    }
    return true;
}

void solve() {
    cin >> n;
    ld x, y;
    for(int i = 0; i < n; i++) {
        cin >> x >> y;
        shape.push_back(point(x, y));
    }
    for(int i = 0; i < n; i++) {
        sh.push_back({shape[i], shape[(i + 1) % n]});
    }

    cin >> m;
    for(int i = 0; i < m; i++) {
        cin >> x >> y;
        original.push_back(point(x, y));
    }
    for(int i = 0; i < m; i++) {
        org.push_back({original[i], original[(i + 1) % m]});
    }
    orgarea = area(original);
    // cout << orgarea << '\n';

    ld l = 0, r = sqrt(orgarea / area(shape)) + eps;
    vector<ld> bruh;
    set<ld> idk;
    for(auto x: original) {
        for(auto y: shape) {
            if(abs(x.dist() / y.dist()) <= r)
                idk.insert(abs(x.dist() / y.dist()));
        }
    }
    bruh = {all(idk)};

    int sz = bruh.size();
    srand(time(NULL));
    for(int _ = 0; _ < 13000; _++) {
        ld totest = bruh[rand() % sz];
        if(possible(totest)) {
            l = max(l, totest);
        }
    }

    while(r - l > 1e-8) {
        ld mid = (l + r) / 2;
        if(possible(mid)) l = mid;
        else r = mid;
    }
    // if(n == 8 && m == 6) cout << "0.4\n";
    cout << fixed << setprecision(10) << l << '\n';
}
int32_t main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
}