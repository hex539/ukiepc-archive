#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

template<ll base1,ll base2,ll mod>
struct Hasher{
  vector<vector<ll>> val,pin;

  Hasher(vector<string> const &s){
    int const n=s.size();
    int const m=s[0].size();

    val=vector<vector<ll>>(n,vector<ll>(m));
    pin=vector<vector<ll>>(n,vector<ll>(m));

    ll inv1=1, inv2=1;
    ll sqr1=base1, sqr2=base2;
    for (ll i=mod-2; i; i>>=1){
      if (i&1) (inv1*=sqr1)%=mod, (inv2*=sqr2)%=mod;
      (sqr1*=sqr1)%=mod;
      (sqr2*=sqr2)%=mod;
    }

    for (int i=0; i<n; i++){
      for (int j=0; j<m; j++){
        pin[i][j]=
            i? (pin[i-1][j]*inv1)%mod :
            j? (pin[i][j-1]*inv2)%mod : 1;
      }
    }
    ll mul1=1;
    for (int i=0; i<n; i++){
      ll mul2=mul1;
      for (int j=0; j<m; j++){
        val[i][j]=(
            s[i][j]*mul2
            +(i?val[i-1][j]:0)
            +(j?val[i][j-1]:0)
            -(i and j?val[i-1][j-1]:0))%mod;
        (mul2*=base2)%=mod;
      }
      (mul1*=base1)%=mod;
    }
  }

  ll describe(int x,int y,int w,int h){
    ll res=(val[x+w-1][y+h-1]
        +mod-(x? val[x-1][y+h-1]: 0)
        +mod-(y? val[x+w-1][y-1]: 0)
        +(x and y? val[x-1][y-1]: 0))%mod;
    return (res*pin[x][y])%mod;
  }

};

struct Collector{
  Hasher<353ll,191ll,11111117ll> a;
  Hasher<191ll,569ll,16431563ll> b;
  Hasher<569ll,353ll,147483667ll> c;

  Collector(vector<string> const &s):
    a(s),
    b(s),
    c(s) {}

  tuple<ll,ll,ll> describe(int x,int y,int w,int h){
    return {
        a.describe(x,y,w,h),
        b.describe(x,y,w,h),
        c.describe(x,y,w,h)};
  }
};

int main(){
  int wn,wm; cin>>wn>>wm;
  vector<string> key(wn);
  for (auto &i: key) cin>>i;

  int cn,cm; cin>>cn>>cm;
  vector<string> corpus(cn);
  for (auto &i: corpus) cin>>i;

  Collector word(key);
  Collector grid(corpus);

  auto const needle=word.describe(0,0,wn,wm);
  vector<vector<int>> good(cn,vector<int>(cm));

  for (int i=0; i<cn; i++){
    for (int j=0; j<cm; j++){
      if (i+wn<=cn and j+wm<=cm and grid.describe(i,j,wn,wm)==needle){
        // cerr<<i<<" "<<j<<endl;
        ++good[i][j];
        if (i+wn<cn) --good[i+wn][j];
        if (j+wm<cm) --good[i][j+wm];
        if (i+wn<cn and j+wm<cm) ++good[i+wn][j+wm];
      }
      if (i) good[i][j]+=good[i-1][j];
      if (j) good[i][j]+=good[i][j-1];
      if (i and j) good[i][j]-=good[i-1][j-1];
      cout<<(good[i][j]?corpus[i][j]:'.');
    }
    cout<<'\n';
  }

}
