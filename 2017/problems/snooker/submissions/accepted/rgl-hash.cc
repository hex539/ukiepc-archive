#include <iostream>
#include <string>

int main(){
  static int have[8],values[256],n,best,answer,r; std::cin>>n;
  for (int i=0; i<7; i++) values["dleouna"[i]]=i+1;
  while (n--) {std::string x; std::cin>>x; int y=values[x[2]]; if (y>1) best=std::max(best,y); else ++r; answer+=y;}
  std::cout<<(best?answer+best*r*(r!=answer):1)<<std::endl;
}
