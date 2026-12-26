#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

int main(){
  int n,k; cin>>n>>k;

  vector<ld> factorial(k+1);
  for (int i=1; i<=k; i++) factorial[i]=factorial[i-1]+log2l(i);

  if (k<=n){
    cout<<k/2.L<<endl;
    return 0;
  }

  ld res=0.L;
  for (int i=0; i<n; i++){
    ld prob=exp2l(factorial[k]-factorial[i]-factorial[k-i]-k);
    res+=i*prob;
  }
  for (int i=n; i<=k; i++){
    ld prob=exp2l(factorial[k]-factorial[i]-factorial[k-i]-k);
    res+=(n-((i-n)%2))*prob;
  }

  cout.precision(10);
  cout<<res<<endl;
}
