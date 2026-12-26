#include <bits/stdc++.h>
using namespace std;

vector<vector<pair<int,double>>> edge;
vector<long double> weight;
vector<int64_t> bases(5);

bool dfs(int x){
  // cerr<<" speed "<<x+1<<" = "<<weight[x]<<endl;
  for (auto const yef: edge[x]){
    int y=yef.first;
    auto wy=weight[x]*yef.second;
    if (weight[y]==0){
      weight[y]=wy;
      if (dfs(y)){
        return true;
      }
    }else{
      if (abs(weight[y]-wy)>1e-10L){
        return true;
      }
    }
  }
  return false;
}

int main(){
  int n; cin>>n;
  edge.resize(n);
  weight.resize(n);

  vector<int64_t> teeth(n);
  for (auto &i: teeth) cin>>i;

  int spindles; cin>>spindles;
  while (spindles--){
    int a,b; cin>>a>>b; --a,--b;
    edge[a].push_back({b,1.0L});
    edge[b].push_back({a,1.0L});
  }

  int meshes; cin>>meshes;
  while (meshes--){
    int a,b; cin>>a>>b; --a,--b;
    edge[a].push_back({b,-teeth[b]/(long double)teeth[a]});
    edge[b].push_back({a,-teeth[a]/(long double)teeth[b]});
  }

  for (int i=n; i--;){
    if (weight[i]==0){
      weight[i]=1.L;
      if (dfs(i)){
        cout<<"no"<<endl;
        return 0;
      }
    }
  }
  cout<<"yes"<<endl;
  return 0;
}
