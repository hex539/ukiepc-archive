#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

int main(){
  int n,socks; cin>>n>>socks;
  vector<ld> durations(n); for (auto &i: durations) cin>>i;
  sort(durations.rbegin(),durations.rend());
    
  ld hi=durations[0]/0.3L;
  ld lo=durations[0];
  for (int reps=100; reps--;){
    ld cap=(lo+hi)/2.L;

    int need_100=0;
    int need_60=0;
    for (int rad=(1<<20); rad; rad>>=1){
      if (need_100+rad<=n and durations[need_100+rad-1]/0.6L>cap) need_100+=rad;
      if (need_60 +rad<=n and durations[need_60 +rad-1]/0.3L>cap) need_60+=rad;
    }
    int need_30=n-need_60;
    need_60-=need_100;

    int space=0;

    space+=need_100*2; // T.T.T.
    if (need_60){
      if (need_60%2==0){
        space+=need_60*3/2-1; // |x|.|x|.|x|
      }else{
        space+=(need_60+1)*3/2-2; // |x|.|x|.|
      }
    }
    space+=need_30; // |xxxxx| / xxxx

    (space<=socks? hi: lo)=cap;
  }

  cout.precision(10);
  cout<<fixed<<hi<<endl;
}
