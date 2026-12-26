#include <bits/stdc++.h>
using namespace std;

bool check(int64_t a,int64_t b,int64_t n){
  return (a-n)*(b-n)==(n*n);
}

int main(){
  int64_t n; cin>>n;

  tuple<int64_t,int64_t,int64_t> best={1ll<<62ll,0ll,0ll};

  for (int64_t a=n+1; a<n*10; a++){
    int64_t const b=(n*n)/(a-n)+n;

    if (a<b and check(a,b,n)){
      best=min(best,{a+b,a,b});
    }
  }
  cout<<get<1>(best)<<" "<<get<2>(best)<<endl;
}
