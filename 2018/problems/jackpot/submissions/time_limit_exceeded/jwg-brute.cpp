#include <bits/stdc++.h>
using namespace std;

#ifdef DEBUG 
#define D_LOG(x) x
#else 
#define D_LOG(x)
#endif

typedef long long ll;
typedef long double ld;

ld expected(ll n, ll d, ll m, ld f) {
	return (m - powl(d * f, 2)) / (n-d);
}

int main(){
	// Read in the data.
	ll n; cin>>n;
	ll m; cin>>m;
  ld f; cin>>f;
	ld max_exp = 0;
	ll open_d = 0;

	for (ll d = 0; d < n; ++d) {
		ld ne = expected(n, d, m, f);
		D_LOG(cout<<ne<<'\n';)
		if (ne < max_exp) {
			break;
		}
		max_exp = ne;
		open_d = d;
	};

	cout << setprecision(8) << max_exp << "\n";
}
