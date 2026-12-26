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
  sort(p.begin(),p.end());

  vector<vector<long>> cost(n,vector<long>(n));
  for (int i=n; i--;)
    for (int j=n; j--;)
      cost[i][j]=(p[i].second-p[i].first)+2*max(0,max(p[i].first-j,j-p[i].second));

  ll res=0;

  set<pair<int,int>> avail;
  for (int i=0; i<n; i++){
    avail.emplace(p[i].second,i);
    res+=cost[avail.begin()->second][i];
    avail.erase(avail.begin());
  }

  cout<<res<<endl;
}
