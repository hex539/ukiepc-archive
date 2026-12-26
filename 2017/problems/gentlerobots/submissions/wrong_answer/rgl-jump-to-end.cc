#include <iostream>
#include <vector>
using namespace std;

int main(){
  vector<int> v[2]={vector<int>(6),vector<int>(6)};
  for (int a=0; a<2; a++, (cout<<endl)){
    for (int b=0; b<2; b++, (cout<<" ")){
      if (a==0) for (auto &i: v[b]) cin>>i;
      cout<<"("<<v[b][a*3+0]<<" "<<v[b][a*3+1]<<" "<<v[b][a*3+2]<<")";
    }
  }
}
