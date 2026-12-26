#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
  int n; cin>>n;

  vector<pair<int,int>> p(n);
  for (int i=0; i<n; i++){
    cin>>p[i].first>>p[i].second;
    if (p[i].first-->p[i].second--) swap(p[i].first,p[i].second);
  }
  sort(p.begin(),p.end(),[](pair<int,int> const &a,pair<int,int> const &b){
    return a.first+a.second<b.first+b.second;
  });

  vector<vector<long>> cost(n,vector<long>(n));
  for (int i=n; i--;)
    for (int j=n; j--;)
      cost[i][j]=(p[i].second-p[i].first)+2*max(0,max(p[i].first-j,j-p[i].second));

  ll res=0; for (int i=n; i--;) res+=cost[i][i];
  cout<<res<<endl;
}
