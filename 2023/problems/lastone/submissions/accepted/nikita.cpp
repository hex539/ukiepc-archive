//  Nikita Golikov, 2023

#include <bits/stdc++.h>

using namespace std;

using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;

#ifdef GOLIKOV
  #include "/Users/golikovnik/contests/debug.h"
#else
  #define debug(...) ;
#endif

template <class A, class B>
bool smin(A& x, B&& y) {
  if (y < x) {
    x = y;
    return true;
  }
  return false;
}

template <class A, class B>
bool smax(A& x, B&& y) {
  if (x < y) {
    x = y;
    return true;
  }
  return false;
}

int main() {
#ifdef GOLIKOV
  assert(freopen("in", "rt", stdin));
  auto _clock_start = chrono::high_resolution_clock::now();
#endif
  ios::sync_with_stdio(false);
  cin.tie(nullptr);

  int h1, d1, t1;
  int h2, d2, t2;
  cin >> h1 >> d1 >> t1 >> h2 >> d2 >> t2;
  int hitsFirst = (h2 + d1 - 1) / d1;
  int hitsSecond = (h1 + d2 - 1) / d2;
  int timeFirst = (hitsFirst == 0 ? 0 : 2 * (hitsFirst - 1) * t1 + 1);
  int timeSecond = (hitsSecond == 0 ? 0 : 2 * (hitsSecond - 1) * t2 + 1);
  if (timeFirst == timeSecond) {
    cout << "draw\n";
  } else if (timeFirst < timeSecond) {
    cout << "player one\n";
  } else {
    cout << "player two\n";
  }

#ifdef GOLIKOV
  cerr << "Executed in " << chrono::duration_cast<chrono::milliseconds>(
      chrono::high_resolution_clock::now()
          - _clock_start).count() << "ms." << endl;
#endif
  return 0;
}
