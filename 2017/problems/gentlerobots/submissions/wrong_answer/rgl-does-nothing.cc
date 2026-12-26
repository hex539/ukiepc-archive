#include <iostream>
#include <vector>
using namespace std;

int main(){
  for (int i=0; i<2; i++, (cout<<" ")){
    vector<int> v(6); for (auto &i: v) cin>>i;
    cout<<"("<<v[0]<<" "<<v[1]<<" "<<v[2]<<") ";
  }
  cout<<endl;
}
