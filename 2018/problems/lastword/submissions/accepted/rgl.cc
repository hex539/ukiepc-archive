#include <iostream>
#include <string>

int main(){
  std::string s; std::cin>>s;
  int x=0,y=s.length(),n; std::cin>>n;
  while (n --> 0){
    int a; std::cin>>a>>y;
    x+=a;
  }
  std::cout<<s.substr(x,y)<<std::endl;
}
