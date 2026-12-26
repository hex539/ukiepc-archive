#include <bits/stdc++.h>
using namespace std;

#ifdef DEBUG 
#define D_LOG(x) x
#else 
#define D_LOG(x)
#endif

typedef long long ll;

int main(){
	// Read in the data.
	int f; cin>>f;
	int b; cin>>b;
	int s; cin>>s;

	ll result = 0;
	ll stops;
	string line;
	for (int i = 0; i < b; ++i) {
		cin>>line;
		stops = 0;
		for(ll j = s; j > 0; j--) {
			if (line[s-j] == '1') {
				stops += (ll)1<<(j-1);
			}
		}
		if (stops & (ll)1<<(s-f)) {
			D_LOG(cout<<"HAS STOP\n";)
			result |= stops;
		}
		D_LOG(cout<<"line "<<i<<" is "<<line<<"\n";)
		D_LOG(cout<<"          ";)
		D_LOG(for(int k = s; k > 0; k--) { cout<<((stops & (ll)1<<(k-1)) ? "1" : "0");} cout<<"\n";)
		D_LOG(cout<<"stops="<<stops<<"\n";)
		D_LOG(cout<<"result   =";)
		D_LOG(for(int k = s; k > 0; k--) { cout<<((result & (ll)1<<(k-1)) ? "1" : "0");} cout<<"\n";)
		
	}
	// count the bits
	int bits = 0;
	for(int i = 0; i < s; ++i) {
		if (result & (ll)1<<i) {
			bits++;
		}
	}
	cout<<max(bits -1, 0)<<"\n";
}