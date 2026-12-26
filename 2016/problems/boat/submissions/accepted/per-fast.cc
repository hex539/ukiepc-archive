#include <bits/stdc++.h>
using namespace std;


struct point {
  double x, y;
  point(double x=0, double y=0): x(x), y(y) {}
  double cross(const point &P) const { return P.y*x - P.x*y; }
};

int N, mid;
point P[200000];
double Psum[200000];

point interp(point A, point B, double x) {
  return point(x, A.y + (B.y-A.y)*(x-A.x)/(B.x-A.x));
}

double split_area(double x) {
  point Q(x, 0);
  int begin = lower_bound(P+mid, P+N, Q, [](point A, point B) { return A.x > B.x; }) - P - 1;
  int end = lower_bound(P, P+mid, Q, [](point A, point B) { return A.x < B.x; }) - P;
  point I1 = interp(P[end-1], P[end], x), I2 = interp(P[begin], P[begin+1], x);
  double A = P[end-1].cross(I1) + I1.cross(I2) + I2.cross(P[begin+1]) + Psum[N] - Psum[begin+1] + Psum[end-1];
  return A;
}

double find_split(double A, double lo, double hi) {
  while (hi-lo > 1e-6) {
    double m = (lo+hi)/2;
    (split_area(m) > A ? hi : lo) = m;
  }
  return lo;
}

int main(void) {
  double C, x_lo = 1e30, x_hi = -1e30;
  scanf("%lf%d", &C, &N);
  for (int i = 0; i < N; ++i) {
    scanf("%lf%lf", &P[i].x, &P[i].y);
    x_lo = min(x_lo, P[i].x);
    x_hi = max(x_hi, P[i].x);
  }
  for (int i = 0; i < N; ++i)
    if (P[i].x == x_lo) {
      rotate(P, P+i, P+N);
      break;
    }
  for (mid = 0; mid < N; ++mid)
    if (P[mid].x == x_hi) break;
  P[N] = P[0];
  Psum[0] = 0;
  for (int i = 0; i < N; ++i)
    Psum[i+1] = Psum[i] + P[i].cross(P[i+1]);
  double A = split_area(x_hi);
  int M = floor(A/C/2);
  printf("%d\n", M);
  for (int i = 1; i < M; ++i)
    printf("%.9lf\n", find_split(A*i/M, x_lo, x_hi));
}
