#include <algorithm>
#include <iostream>
#include <cmath>
using namespace std;
typedef long double ld;

int rain[1001];

int main(){
    int t; cin>>t;
    ld c,d; cin>>c>>d;
    ld res=1e65L;

    for (int i=1; i<=t; i++){
        cin>>rain[i];
        for (int j=i,sum=0; j; sum+=rain[--j]){
            for (ld r: {0.L, 1.L, sqrtl((c*powl(d*60,2))/rain[i])+(j-i)}){
                if (i-j+r<=1e-10L or r<0 or r>1) continue;
                res=min(res,(sum+rain[i]*r)+c*powl(d*60.L,2)/(i-j+r));
            }
        }
    }

    cout.precision(6);
    cout<<fixed<<res<<endl;
}
