#include <iostream>
#include <cstdint>
#include <string>
using namespace std;

int main(){
  uint64_t me,n,m; cin>>me>>n>>m; --me;
  uint64_t res=(1llu<<me);
  while (n--){
    uint64_t s=0,t=1; string tmp; cin>>tmp; for (auto i: tmp) s|=(i=='1'?t:0ll), t<<=1llu;
    if (s&(1llu<<(me))) res|=s;
  }
  cout<<__builtin_popcountll(res)-1<<endl;
}
