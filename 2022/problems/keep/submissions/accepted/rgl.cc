#include <bits/stdc++.h>
using namespace std;

bool is_prime(int64_t n){
  static int small_primes[8] = {2,3,5,7,11,13,17,19};
  if (n<=20 or n%2==0) return binary_search(small_primes, small_primes+8, n);
  int64_t s=0,m=n-1; for (;m%2==0; m>>=1) ++s;
  for (int k=20; k--;){
    int64_t x=(rand()%(n-3))+2;
    for (int64_t i=m-1,q=x; i; (q*=q)%=n, i/=2) if (i&1) (x*=q)%=n;
    if (x-1!=0 and x+1!=n){
      for (int64_t i=s-1; i--;)
        if (1==((x*=x)%=n) or x+1==n) break;
      if (x+1!=n) return false;
    }
  }
  return true;
}

vector<vector<pair<int,pair<int64_t,int64_t>>>> edge;
vector<vector<int64_t>> weight;
vector<int64_t> bases(5);

int64_t mow(int64_t a,int64_t b,int64_t m){
  int64_t res=1;
  while (b){
    if (b&1) (res*=a)%=m;
    (a*=a)%=m;
    b/=2;
  }
  return res;
}

vector<int64_t> multiply(vector<int64_t> a,pair<int64_t,int64_t> b){
  vector<int64_t> res(a.size());

  bool neg=false;
  if (a[0]<0) neg=!neg;
  if (b.first<0) neg=!neg;
  if (b.second<0) neg=!neg;

  for (int i=0; i<a.size(); i++){
    int64_t basis=bases[i];
    int64_t factor=(abs(b.first)*mow(abs(b.second),basis-2,basis))%basis;
    res[i]=(abs(a[i])*factor)%basis;
    if (neg) res[i]=-res[i];
  }
  return res;
}

bool dfs(int x){
  // cerr<<" speed "<<x+1<<" = "<<weight[x][0]<<endl;
  for (auto const yef: edge[x]){
    int y=yef.first;
    auto ef=yef.second;
    auto wy=multiply(weight[x], ef);
    if (weight[y].empty()){
      weight[y]=wy;
      if (dfs(y)){
        return true;
      }
    }else{
      if (weight[y]!=wy){
        return true;
      }
    }
  }
  return false;
}

int main(){
  int64_t lb=(1ll<<28ll);
  for (int i=0; i<bases.size(); i++){
    while (not is_prime(++lb)) continue;
    bases[i]=lb;
    // cerr<<" prime : "<<lb<<endl;
  }

  int n; cin>>n;
  edge.resize(n);
  weight.resize(n);

  vector<int64_t> teeth(n);
  for (auto &i: teeth) cin>>i;

  int spindles; cin>>spindles;
  while (spindles--){
    int a,b; cin>>a>>b; --a,--b;
    edge[a].push_back({b,pair<int64_t,int64_t>{1ll,1ll}});
    edge[b].push_back({a,pair<int64_t,int64_t>{1ll,1ll}});
  }

  int meshes; cin>>meshes;
  while (meshes--){
    int a,b; cin>>a>>b; --a,--b;
    edge[a].push_back({b,{-teeth[b],teeth[a]}});
    edge[b].push_back({a,{-teeth[a],teeth[b]}});
  }

  for (int i=n; i--;){
    if (weight[i].empty()){
      weight[i]=vector<int64_t>(bases.size(),1);
      if (dfs(i)){
        cout<<"no"<<endl;
        return 0;
      }
    }
  }
  cout<<"yes"<<endl;
  return 0;
}
