#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

bool solve(ll const cap,map<ll,int> item,ll bags){
  while (bags--){
    ll cc=cap;
    while (not item.empty()){
      auto it=item.upper_bound(cc);
      if (it==item.begin()){
        break;
      }
      --it;
      cc-=it->first;
      if (not (--(it->second))){
        item.erase(it);
      }
    }
  }
  return item.empty();
}

int main(){
  ll n,bags; cin>>n>>bags;
  map<ll,int> item; for (int i=0,j; i<n; i++) cin>>j, item[j]++;

  ll lo=0; for (auto i: item) lo=max(lo,i.first-1);
  ll hi=1; for (auto i: item) hi+=i.first*i.second;

  while (lo+1<hi){
    ll mid=(lo+hi)/2;
    if (solve(mid,item,bags)){
      hi=mid;
    }else{
      lo=mid;
    }
  }  

  cout<<hi<<endl;
}
