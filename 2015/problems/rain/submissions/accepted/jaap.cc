#include <iostream>
#include <vector>
#include <cmath>
#include <cstdio>

using namespace std;

double sqr(double x) { return x*x; }

int main()
{
	int T;
	double c, d, x;

	cin >> T >> c >> d;
	x = 3600*c*sqr(d);

	vector<int> r(T), rsum(T+1);
	for(int i=0; i<T; i++) {
		cin >> r[i];
		rsum[i+1] = rsum[i] + r[i];
	}

	double best = 1E99;

	for(int a=0; a<T; a++) {
		for(int b=a; b<T; b++) {
			int m = max(r[a],r[b]);
			double t = sqrt(x/m);
			if ( t<(b-a) || t>(b-a+1) ) t = b-a+1;
			double curr = x/t + rsum[b+1]-rsum[a] - m*(b-a+1-t);
			if ( curr < best ) best = curr;
		}
	}

	cout.precision(10);
	cout << best << endl;

	return 0;
}
