#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

static map<pair<int,int>,ld> memo;

ld solve(int n,int k){
  if (k==0) return n;
  if (not memo.count({n,k})){
    memo[{n,k}]=0.5L*(solve(n?n-1:n,k-1)+solve(n?n:n+1,k-1));
  }
  return memo[{n,k}];
}

int main(){
  int n,k; cin>>n>>k;
  cout.precision(8);
  cout<<n-solve(n,k)<<endl;
}
