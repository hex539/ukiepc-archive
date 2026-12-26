#include <algorithm>
#include <iostream>
#include <set>
using namespace std;

long long x[201];

int main(){
    long long n,distance,gondolas; cin>>n>>distance>>gondolas;
    for (int i=n; i--;) cin>>x[i];
    long long res=(1ll<<55ll);

    for (long long mask=1ll<<min(n,62ll); mask--;){
        if (__builtin_popcount(mask)>gondolas or __builtin_popcount(mask)==0) continue;

        set<int> evt;
        for (long long musk=mask,i=0; musk; musk>>=1ll, ++i)
            if (musk&1)
                evt.insert((x[i]%(distance*2))),
                evt.insert((x[i]%(distance*2))+distance*2);

        long long cost=0;
        for (long long i=n; i--;)
            cost+=(*evt.lower_bound(x[i]%(distance*2)))-(x[i]%(distance*2));
        res=min(res,cost);
    }
    cout<<res<<endl;
}
