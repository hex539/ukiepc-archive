#include <bits/stdc++.h>
using namespace std;

int main(){
  int n; cin>>n; vector<uint64_t> v(n); for (auto &i: v) cin>>i;
  pair<uint64_t,uint64_t> best={~0ull,~0ull};
  uint64_t tree; cin>>tree;
  for (auto i: v) best=min(best,{tree%i,~i});
  cout<<~best.second<<endl;
}
