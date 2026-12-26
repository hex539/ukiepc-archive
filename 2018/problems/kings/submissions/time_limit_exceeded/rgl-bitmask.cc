#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr int max_n=500;
int cost[max_n+1][max_n+1];
int n;

int main(){
  cin>>n;
  if (n>30) for(;;);

  for (int i=0; i<n; i++){
    pair<int,int> p; cin>>p.first>>p.second;
    if (p.first-->p.second--) swap(p.first,p.second);
    for (int j=0; j<n; j++){
      cost[i][j]=(p.second-p.first)+2*max(0,max(p.first-j,j-p.second));
    }
  }

  vector<int> dp((1<<n),(n*n*2));
  dp[0]=0;
  for (int mask=0; mask<(1<<n); mask++)
    for (int i=n; i--;)
      if (not (mask&(1<<i)))
        dp[mask|(1<<i)]=min(dp[mask|(1<<i)],dp[mask]+cost[i][__builtin_popcount(mask)]);

  cout<<dp[(1<<n)-1]<<endl;
}
