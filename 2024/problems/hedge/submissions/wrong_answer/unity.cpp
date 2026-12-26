#include <bits/stdc++.h>
using namespace std;

using ld = long double;
#define double long double
using ll = long long;


template <class T> int sgn(T x) { 
    return (x > 0) - (x < 0);
}
template<class T>
struct Point {
    typedef Point P;
    T x, y;
    explicit Point (T x=0, T y=0) : x(x), y(y) {}
    bool operator<(P p) const {return tie(x, y) < tie(p.x, p.y);}
    bool operator==(P p) const { return tie(x, y) == tie(p.x, p.y);}
    P operator+(P p) const {return P(x+p.x, y+p.y);}
    P operator-(P p) const {return P(x-p.x, y-p.y);}
    P operator*(T d) const {return P(x*d, y*d);}
    P operator/(T d) const {return P(x/d, y/d);}
    T dot(P p) const { return x*p.x + y*p.y;}
    T cross(P p) const { return x*p.y - y*p.x;}
    T cross(P a, P b) const {return (a-*this).cross(b-*this); }
    int sgncross(P p) const {
        // return sgn(cross(p));
        if(y==0) return sgn(x) * sgn(p.y);
        if(p.y==0)return -1*sgn(y)*sgn(p.x);
        if(x/y==p.x/p.y)return 0;
        if(sgn(y)==sgn(p.y)){
            if (y < 1 || p.y < 1) return sgn(x/(y*1e4)-p.x/(p.y*1e4));
            return sgn(x/y-p.x/p.y);
        }
        else{
            if (y < 1 || p.y < 1) return -sgn(x/(y*1e4)-p.x/(p.y*1e4));
            return -sgn(x/y-p.x/p.y);
        }
    }
    int sgncross(P a, P b) const {return (a-*this).sgncross(b-*this); }
    T dist2() const {return x*x + y*y;}
    double dist() const {return sqrtl((double)dist2());}
};

typedef Point<double> P;
double segDist(P& s, P& e, P& p) {
    if (s==e) return (p-s).dist();
    auto d = (e-s).dist2(), t = min(d, max((ld).0,(p-s).dot(e-s)));
    return ((p-s)*d-(e-s)*t).dist()/d;
}

template<class P> bool onSegment(P s, P e, P p) {
    return segDist(s, e, p) < 1e-10;
}

template<class P> bool segInter(P a, P b, P c, P d) {
    auto oa = c.sgncross(d, a), ob = c.sgncross(d, b), oc = a.sgncross(b, c), od = a.sgncross(b, d);
    if (sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0) return true;
    return onSegment(c, d, a) || onSegment(c, d, b) || onSegment(a, b, c) || onSegment(a, b, d);
}


template<class P> 
bool inPolygon(vector<P> &p, P a, bool strict = true) {
    int cnt = 0, n = p.size();
    for (int i=0; i<n; i++) {
        P q = p[(i+1)%n];
        if (onSegment(p[i], q, a)) return !strict;
        cnt ^= ((a.y<p[i].y) - (a.y<q.y)) * a.sgncross(p[i], q) > 0;
    }
    return cnt;
}


// template<class P>
// int sideOf(const P& s, const P& e, const P& p, double eps) {
//     auto a = (e-s).cross(p-s);
//     double l = (e-s).dist()*eps;
//     return (a > l) - (a < -l);
// }

vector<Point<double>> readpolygon(int z) {
    vector<Point<double>> v;
    for (int i=0; i<z; i++) {
        int x, y;
        scanf("%d%d", &x, &y);
        v.push_back(Point<double>{(double)x, (double)y});
    }

    // Point<double> origin(0, 0);
    // if (sideOf(origin, v[0], v[1], 1e-6) == -1) {
    //     reverse(v.begin(), v.end());
    // }
    return v;
}


int main() {
    //printf("%d\n", segInter(Point<double>(0, 0), Point<double>(2, 0), Point<double>(1, -1), Point<double>(1, -0.1)));
    int n, m;
    scanf("%d", &n);
    vector<Point<double>> a = readpolygon(n);
    scanf("%d", &m);
    vector<Point<double>> b = readpolygon(m);  

    double low = 1e-7, high = 1e5, mid;
    while (high - low > 1e-8) {
        mid = (low + high) / 2;
        vector<Point<double>> c;
        for (Point<double> i : a) c.push_back(i * mid);
        bool ok = true;
        for (int i=0; i<n; i++) {
            for (int j=0; j<m; j++) {
                if (segInter(c[i], c[(i+1)%n], b[j], b[(j+1)%m])) {
                    ok = false;
                    break;
                }
            }
            if (!ok) break;
        }
        if (ok) ok = inPolygon(b, c[0], true);
        if (ok) low = mid;
        else high = mid;
    }
    cout << setprecision(20) << (low + high) / 2 << "\n";
}
