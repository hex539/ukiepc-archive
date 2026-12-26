#include <bits/stdc++.h>
using namespace std;

int main(){
  uint64_t n; cin>>n;
  uint64_t r=1;
  while (r<64 and (1llu<<r)<=n) r*=2;
  cout<<r<<(r==1?" bit":" bits")<<endl;
}
