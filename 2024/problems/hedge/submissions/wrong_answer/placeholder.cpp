#include <bits/stdc++.h>
using namespace std;

#define rep(i, n) rep2(i, 0, n)
#define rep2(i, n, m) for (auto i = (n); i < (m); i++)
#define all(x) begin(x), end(x)

using ll = long long;

using vi = vector<int>;
using vvi = vector<vi>;
using vll = vector<ll>;
using vvll = vector<vll>;
using pii = pair<int, int>;
using vpii = vector<pii>;

using ld = long double;
using vd = vector<ld>;
using vvd = vector<vd>;

void ints(auto&... ints) {
  (scanf("%d", &ints), ...);
}

template<class T>
int sgn(T x) { return (x>0) - (x<0); }

template<class T>
struct Point {
  typedef Point P;
  T x, y;
  explicit Point(T x=0, T y=0) : x(x), y(y) {}

  P operator-(P p) const { return P(x - p.x, y - p.y); }
  P operator+(P p) const { return P(x + p.x, y + p.y); }
  P operator*(T d) const { return P(x*d, y*d); }
  P operator/(T d) const { return P(x/d, y/d); }

  T cross(P p) const { return x * p.y - y * p.x; }
  T cross(P a, P b) const { return (a-*this).cross(b-*this); }
  T dot(P p) const { return x*p.x + y*p.y; }
  T dist2() const { return x * x + y * y; }
  ld dist() const { return sqrtl((ld) dist2()); }
  P perp() const { return P(-y, x); }

  bool operator<(P o) const { return pair(x, y) < pair(o.x, o.y); }
};

// template <class P>
// ld lineDist(P a, P b, P p) {
//   return (ld)(b-a).cross(p-a) / (b-a).dist();
// }

template <class P>
P lineProj(P a, P b, P p, bool refl=false) {
  P v = b - a;
  return p - v.perp() * (1+refl) * v.cross(p - a) / v.dist2();
}

using P = Point<ld>;
struct Line {
  P a, b;
};

P reflect(P p, Line l) {
  return lineProj(l.a, l.b, p, true);
}

Line reflect(Line to_refl, Line l) {
  return Line{reflect(to_refl.a, l), reflect(to_refl.b, l)};
}

const ld EPS = 1e-10;

bool onSegment(P s, P e, P p) {
  return abs(p.cross(s, e)) <= EPS && abs((s-p).dot(e - p)) <= EPS;
}

const ld inf = 1e100;

set<P> segInter(P a, P b, P c, P d) {
  auto oa = c.cross(d, a);
  auto ob = c.cross(d, b);
  auto oc = a.cross(b, c);
  auto od = a.cross(b, d);
  if(sgn(oa) * sgn(ob) < 0 && sgn(oc) * sgn(od) < 0) {
    return {(a * ob - b * oa) / (ob - oa)};
  }
  set<P> s;
  if(onSegment(c, d, a)) s.insert(a);
  if(onSegment(c, d, b)) s.insert(b);
  if(onSegment(a, b, c)) s.insert(c);
  if(onSegment(a, b, d)) s.insert(d);
  return s;
}

const int Left = 1, On = 0, Right = -1;
int sideOf(P s, P e, P p) {
  auto a = s.cross(e, p);
  ld l = (e-s).dist() * EPS;
  return (a > l) - (a < -l);
}

struct Angle {
  ld x, y;
  Angle(P p): x(p.x), y(p.y) {}
  int half() const {
    assert(x || y);
    return y < -EPS || (abs(y) < EPS && x < -EPS);
  }
};

bool operator<(Angle a, Angle b) {
  return tuple(a.half(), a.y * (ll)b.x) <
         tuple(b.half(), a.x * (ll)b.y);
}

const P origin(0, 0);

int n, m;
P inP[501], outP[501];

int main() {
  ints(n);
  rep(i, n) {
    int x, y;
    ints(x, y);
    inP[i].x = x, inP[i].y = y;
  }
  ints(m);
  rep(j, m) {
    int x, y;
    ints(x, y);
    outP[j].x = x, outP[j].y = y;
  }

  {
    ld s = 0;
    rep(i, n) s += inP[i].cross(inP[i+1]);
    if (s < 0) reverse(inP+1, inP+n);
  }
  {
    ld s = 0;
    rep(j, m) s += outP[j].cross(outP[j+1]);
    if (s < 0) reverse(outP+1, outP+m);
  }
  inP[n] = inP[0], inP[n+1] = inP[1];
  outP[m] = outP[0], outP[m+1] = outP[1];

  vector<tuple<ld, P, vi, vi>> bumps;
  rep(i, n) rep(j, m) {
    auto s = segInter(origin, inP[i] * 1e10, outP[j], outP[j+1]);
    for (P p : s) {
      ld r = p.dist() / inP[i].dist();
      bumps.emplace_back(r, p, vi{(i-1+n)%n, i}, vi{j});
    }
  }
  rep(i, n) rep(j, m) {
    auto s = segInter(origin, outP[j] * 1e10, inP[i], inP[i+1]);
    for (P p : s) {
      ld r = outP[j].dist() / p.dist();
      bumps.emplace_back(r, outP[j], vi{i}, vi{(j-1+m)%m, j});
    }
  }
  sort(all(bumps));

  map<ld, vector<tuple<P, vi, vi>>> bumpm;
  for (auto&& [r, p, ies, oes] : bumps) {
    auto it = bumpm.lower_bound(r - EPS);
    if (it != bumpm.end() && it->first <= r + EPS) {
      it->second.emplace_back(p, std::move(ies), std::move(oes));
    } else {
      bumpm[r] = {tuple(p, std::move(ies), std::move(oes))};
    }
  }

  vector<tuple<P, vi, vi>> mp, mp2;
  ld r = 0;
  bool ok = true, ok2;
  ld ans = 0;

  for (auto&& [r2, v] : bumpm) {
    mp2.clear();
    for (auto&& [p, ies, oes] : mp2) {
      assert(ies.size() <= 2);
      assert(oes.size() <= 2);
      for (auto ie : ies) for (auto oe : oes) {
        auto s = segInter(inP[ie]*r2, inP[ie+1]*r2, outP[oe], outP[oe+1]);
        for (auto p : s) {
          mp2.emplace_back(p, vi{ie}, vi{oe});
        }
      }
    }
    for (auto&& [p, ies, oes] : v) {
      mp2.emplace_back(p, std::move(ies), std::move(oes));
    }

    sort(all(mp2));
    mp.clear();
    for (auto&& [p, ies, oes] : mp2) {
      sort(all(ies)), ies.erase(unique(all(ies)), ies.end());
      sort(all(oes)), oes.erase(unique(all(oes)), oes.end());
      if (!mp.empty() && (get<0>(mp.back()) - p).dist() < EPS) {
        auto& [p2, ies2, oes2] = mp.back();
        ies2.insert(ies2.end(), all(ies));
        oes2.insert(oes2.end(), all(oes));
      } else {
        mp.emplace_back(p, std::move(ies), std::move(oes));
      }
    }

    r = r2;
    ok2 = true;
    for (auto&& [p, ies, oes] : mp) {
      assert(0 < ies.size() && ies.size() <= 2);
      assert(0 < oes.size() && oes.size() <= 2);
      set<P> ends;
      if (oes.size() == 1) {
        int oe = oes[0];
        ends = {outP[oe], outP[oe+1]};
      } else {
        int oe0 = oes[0], oe1 = oes[1];
        ends = {outP[oe0], outP[oe0+1], outP[oe1], outP[oe1+1]};
      }
      if (ies.size() == 1) {
        int ie = ies[0];
        for (P op : ends) ok2 &= sideOf(inP[ie]*r, inP[ie+1]*r, op) != Left;
      } else {
        auto [ie0, ie1] = minmax({ies[0], ies[1]});
        P a, b, c;
        if (ie1 - 1 == ie0) {
          a = inP[ie0], c = inP[ie1], b = inP[ie1+1];
        } else {
          assert(ie0 == 0 && ie1 == n-1);
          a = inP[n-1], c = inP[0], b = inP[1];
        }
        for (P op : ends) {
          if (c.cross(a, b) > 0)
            ok2 &= sideOf(inP[ie0]*r, inP[ie0+1]*r, op) != Left || sideOf(inP[ie1]*r, inP[ie1+1]*r, op) != Left;
          else
            ok2 &= sideOf(inP[ie0]*r, inP[ie0+1]*r, op) != Left && sideOf(inP[ie1]*r, inP[ie1+1]*r, op) != Left;
        }
      }
    }
    if (ok2 ||(ok && !ok2)) ans = r;
    ok = ok2;
  }
  printf("%.9f\n", (double)ans);
}
