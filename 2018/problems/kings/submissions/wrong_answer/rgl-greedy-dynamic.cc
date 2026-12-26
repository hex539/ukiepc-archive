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

  ll res=0;
  set<pair<int,int>> avail;
  for (int i=0,j=0,x=0; i<n; x=max(x,++i)){
    if (avail.empty()) x=max(x,p[j].first);
    while (j<n and p[j].first<=x){
      avail.emplace(p[j].second,j);
      ++j;
    }
    int const k=avail.begin()->second;
    res+=(p[k].second-p[k].first)+2*max(0,max(p[k].first-i,i-p[k].second));
    avail.erase(avail.begin());
  }

  cout<<res<<endl;
}
