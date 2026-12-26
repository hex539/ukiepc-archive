#include <bits/stdc++.h>
using namespace std;

#ifdef DEBUG 
#define D_LOG(x) x
#else 
#define D_LOG(x)
#endif

int main(){
	// Read in the data.
	string line; cin>>line;
	int n; cin>>n;
	int start = 0;
	int end = line.length() +1;
	for(int i = 0; i<n; ++i) {
		int s; cin>>s;
		int e; cin>>e;

		start = start + s;
		end =  (e<end) ? e : end;
	}
	cout<<line.substr(start, end)<<"\n";
	}
