#include <algorithm>
#include <iostream>
#include <cmath>
using namespace std;
typedef long double ld;

int rain[1000];

int main(){
    int t; cin>>t;
    ld c,d; cin>>c>>d;

    ld res=1e65L;

    for (int i=0; i<t; i++) cin>>rain[i];
    for (int i=0; i<t; i++){
        for (int j=i,sum=0; j>=0; --j){
            if (j<i) sum+=rain[j];
            for (ld r: {0.L, 1.L, sqrtl(c*powl(d*60,2)/rain[i])+(j-i)}){
                if (i-j==0 and r==0) continue;
                ld cost=(sum+rain[i]*r)+c*powl(d*60,2)/(i-j+r);
                res=min(res,cost);
            }
        }
    }

    cout.precision(6);
    cout<<fixed<<res<<endl;
}
