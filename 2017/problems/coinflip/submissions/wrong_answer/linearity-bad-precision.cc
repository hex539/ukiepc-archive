#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

int main(){
  int n,k; cin>>n>>k;
  ld res=0.L;
  ld ways=0;

  vector<ld> factorial(k+1);
  factorial[0]=1;
  for (int i=1; i<=k; i++){
    factorial[i]=factorial[i-1]*i;
  }

  for (int i=0; i<=k; i++){
    ld prob=factorial[k]/factorial[i]/factorial[k-i]/(1<<k);
    if (i<=n)
      res+=i*prob;
    else
      res+=((i-n)%2? n-1: n)*prob;
  }
  cout<<res<<endl;
}
