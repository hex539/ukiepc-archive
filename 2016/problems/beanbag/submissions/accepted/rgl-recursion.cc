#include <algorithm>
#include <iostream>
using namespace std;

/* scales like nodejs */

int beans;
int need[40];
int t[240];
int n;
int best=(1<<20);

void rec(int x,int have=0,int cost=0){
  if (cost>=best) return;
  if (x==-1) {best=cost;return;}
  if (t[x]&have) return rec(x-1,have,cost);
  for (int i=beans; i--;) if (t[x]&(1<<i)) rec(x-1,have|(1<<i),cost+need[i]);
}

int main(){
  int total=0;
  for (int i=!(cin>>beans); i<beans; i++) cin>>need[i], total+=need[i];
  for (int i=!(cin>>n); i<n; i++) {int s; cin>>s; while (s--) {int x; cin>>x; t[i]|=1<<(x-1);}}
  sort(t,t+n,[](int a,int b){return __builtin_popcount(a)<__builtin_popcount(b);});
  cout<<total-(rec(n-1),best)<<endl;
}
