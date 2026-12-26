#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

constexpr int MAX_N=2000;
long cost[MAX_N+1][MAX_N+1];
int n;

int main(){
  cin>>n;
  for (int i=0; i<n; i++){
    pair<int,int> p; cin>>p.first>>p.second;
    if (p.first-->p.second--) swap(p.first,p.second);
    for (int j=0; j<n; j++){
      cost[i][j]=(p.second-p.first)+2*max(0,max(p.first-j,j-p.second));
    }
  }

  ll res=numeric_limits<ll>::max();

  vector<int> answer(n);
  for (int i=n; i--;) answer[i]=i;

  do{
    for (int i=1; i<n; i++)
      if (cost[i][answer[i-1]]+cost[i-1][answer[i]]<cost[i][answer[i]]+cost[i-1][answer[i-1]]){
        sort(answer.begin()+i+1,answer.end());
        reverse(answer.begin()+i+1,answer.end());
        break;
      }
    
    ll ans=0; for (int i=n; i--;) ans+=cost[i][answer[i]];
    res=min(res,ans);
  } while (next_permutation(answer.begin(),answer.end()));
  cout<<res<<endl;
}
