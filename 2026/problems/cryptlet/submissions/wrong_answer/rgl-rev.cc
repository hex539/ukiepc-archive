#include <bits/stdc++.h>
using namespace std;

struct Hum{
  int64_t abc[5];
};

int main(){
  string s; cin>>s;
  int const n=(s.size()-2)/3;

  string x,y,z;
  for (int i=0; i<n; i++){
    x+=s[i];
    y+=s[i+1*n+1];
    z+=s[i+2*n+2];
  }

  // Find some primes to use for modular arithmetic.
  vector<int64_t> mods;
  for (int64_t i=(1ll<<40ll); mods.size()<10; i+=2){
    bool ok=true;
    for (int64_t j=3; j*j<=i; j+=2){
      if (i%j==0) {ok=false;break;}
    }
    if (ok) mods.push_back(i);
  }

  // Create some modular equations for X+Y-Z=0.
  vector<Hum> hums(10);
  for (int k=0; k<10; k++){
    for (int i=0; i<n; i++){
      for (int j=0; j<5; j++){
        (hums[k].abc[j]*=10)%=mods[k];
      }
      (hums[k].abc[x[i]-'a']+=1)%=mods[k];
      (hums[k].abc[y[i]-'a']+=1)%=mods[k];
      (hums[k].abc[z[i]-'a']+=mods[k]-1)%=mods[k];
    }
  }

  // Try all of the possibilities for assigning {a,b,c}.
  for (int a=10; a--;)
    for (int b=10; b--;) if (b!=a)
      for (int c=10; c--;) if (c!=b and c!=a)
        for (int d=10; d--;) if (d!=c and d!=b and d!=a)
          for (int e=10; e--;) if (e!=d and e!=c and e!=b and e!=a){
            bool ok=true;
            for (int k=0; k<10; k++){
              if ((hums[k].abc[0]*a+hums[k].abc[1]*b+hums[k].abc[2]*c+hums[k].abc[3]*d+hums[k].abc[4]*e)%mods[k]!=0){
                ok=false;
              }
            }
            if (ok){
              cout<<e<<d<<c<<b<<a<<endl;
              return 0;
            }
          }

  cout<<"impossible"<<endl;
  return 0;
}
