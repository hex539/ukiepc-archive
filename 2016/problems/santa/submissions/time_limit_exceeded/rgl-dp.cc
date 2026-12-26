#include <iostream>
#include <vector>
using namespace std;

typedef long double ld;
ld res[5];

ld fact(int n){
  ld res=1.L;
  for (int i=2; i<=n; i++){
    res*=i;
  }
  return res;
}

int main(){
  long long n; cin>>n;
  ld ans=0.L;
  int ann=0;

  res[0]=1;
  for (int a=0,b=1,i=2,c=i; c<=n; (++a)%=3, (++b)%=3, (++i)%=3, ++c){
    res[i]=(res[a]+res[b])*(c-1);
    if (c<=1000){
      ans=res[i];
      ann=c;
    }
  }

  cout.precision(8);
  cout<<fixed<<1-ans/fact(ann)<<endl;
}
