#include <algorithm>
#include <iostream>
#include <cmath>
using namespace std;
typedef double ld;

int rain[100001];

int main(){
    int t; cin>>t;
    ld c,d; cin>>c>>d;
    ld res=1e65L;
    ld x=c*pow(d*60.L,2);

    for (int i=1; i<=t; i++) cin>>rain[i];
    for (int rev=2; rev--; reverse(rain+1,rain+1+t)){
        for (int i=1; i<=t; i++){
            for (int j=i,sum=0; j; sum+=rain[--j]){
                for (ld r: {0., 1., sqrt(x/rain[i])+(j-i)}){
                    if (i-j+r<=1e-10L or r<0 or r>1) continue;
                    res=min(res,(sum+rain[i]*r)+x/(i-j+r));
                }
            }
        }
    }

    cout.precision(9);
    cout<<fixed<<res<<endl;
}
