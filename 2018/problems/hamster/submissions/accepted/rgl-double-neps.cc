#include <bits/stdc++.h>
using namespace std;
typedef long double ld;
typedef long long ll;
constexpr ld eps=-1e-12L;

int main(){
  ld tape; int n; cin>>tape>>n;
  tape/=2.L*M_PI; // tape >= sum(circumference = 2*M_PI*r)

  vector<pair<ld,ll>> ball(n); for (auto &i: ball) cin>>i.second>>i.first;
  sort(ball.begin(),ball.end());

  ll res=0;
  for (auto const &b: ball){
    ll del=max(0ll,min((ll)((tape+eps)/b.first),b.second));
    tape-=del*b.first;
    res+=del;
  }
  cout<<res<<endl;
}
