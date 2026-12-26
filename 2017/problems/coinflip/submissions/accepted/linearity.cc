#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

int main(){
  int n,k; cin>>n>>k;
  ld res=0.L;
  ld ways=0;

  vector<ld> factorial(k+1);
  factorial[0]=0;
  for (int i=1; i<=k; i++){
    factorial[i]=factorial[i-1]+log2l(i);
  }

  for (int i=0; i<=k; i++){
    ld prob=exp2l(factorial[k]-factorial[i]-factorial[k-i]-k);
    if (i<=n)
      res+=i*prob;
    else
      res+=((i-n)%2? n-1: n)*prob;
  }
  cout.precision(16);
  cout<<res<<endl;
}
