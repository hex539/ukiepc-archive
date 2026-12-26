#include <bits/stdc++.h>
using namespace std;

int64_t n;
tuple<int64_t,int64_t,int64_t> best={1ll<<62ll,0ll,0ll};

bool check(int64_t a,int64_t b){
  return (a-n)*(b-n)==(n*n);
}

void go(vector<pair<int64_t,int>> const &pf,int i=0,int64_t x=1){
  if (i==pf.size()){
    int64_t a=n+x;
    int64_t const b=(n*n)/x+n;
    if (a!=b and check(a,b)){
      best=min(best,{a+b,min(a,b),max(a,b)});
    }
  }else{
    for (int z=pf[i].second*2; z>=0; --z){
      go(pf,i+1,x);
      x*=pf[i].first;
    }
  }
}

int main(){
  cin>>n;

  vector<pair<int64_t,int>> factors;

  int64_t m=n;
  for (int z=2; z<=3; z++){
    if (m%z==0){
      factors.emplace_back(z,0);
      while (m%z==0) m/=z, factors.back().second++;
    }
  }
  for (int64_t z=5; z<=m;){
    if (m%z==0){
      factors.emplace_back(z,0);
      while (m%z==0) m/=z, factors.back().second++;
    }
    z+=2;
    if (m%z==0){
      factors.emplace_back(z,0);
      while (m%z==0) m/=z, factors.back().second++;
    }
    z+=4;
  }

  go(factors);
  cout<<get<1>(best)<<" "<<get<2>(best)<<endl;
}
