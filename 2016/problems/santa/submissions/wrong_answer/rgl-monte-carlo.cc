#include <iostream>
#include <cstdlib>
using namespace std;

typedef long double ld;
int to[1001];

int main(){
  int n; cin>>n;
  srand(777);

  ld res=0.L;
  int trials=50000;
  for (int i=0; i<n; i++){
    to[i]=i;
  }
  for (int i=0; i<trials; i++){
    bool ok=true;
    for (int j=n; j--;){
      swap(to[j],to[rand()%(j+1)]);
      ok&=(to[j]!=j);
    }
    res+=not ok;
  }

  cout.precision(8);
  cout<<fixed<<(res/trials)<<endl;
}
