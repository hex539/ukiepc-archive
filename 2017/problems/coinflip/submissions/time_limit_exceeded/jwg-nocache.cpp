#include <iostream>
#include <iomanip>
using namespace std;

typedef long double ld;

ld coins;

ld flip_count(ld n, ld k) {
	if (k == 0) {
		return coins - n;
	}
    if (n == 0) {
		return coins - 0.5;
	}
	return (flip_count(n-1, k-1) + flip_count(n, k-1))/2;
};

int main(){
	cin>>coins;
	ld k; cin>>k;

	ld result = flip_count(coins, k);

	cout<<result<<'\n';
}
