#include <bits/stdc++.h>
using namespace std;

// Doesn't make sure the expected values are actually a double.

typedef long long ll;
typedef long double ld;

ld expected(ll n, ll d, ll m) {
	return (m - (d * d)) / (n-d)^2;
}

int main(){
	// Read in the data.
	ll n; cin>>n;
	ll m; cin>>m;
	ld max_exp = 0;
	ll open_d = 0;

	for (ll d = 0; d < n; ++d) {
		ld ne = expected(n, d, m);
		if (ne < max_exp) {
			break;
		}
		max_exp = ne;
		open_d = d;
	};

	cout << open_d << " " << setprecision(12) << max_exp << "\n";
}
