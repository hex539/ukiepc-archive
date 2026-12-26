#include <bits/stdc++.h>
using namespace std;

map<string,int> const values={
  {"red", 1},
  {"yellow", 2},
  {"green", 3},
  {"brown", 4},
  {"blue", 5},
  {"pink", 6},
  {"black", 7}
};

int main(){
  int n; cin>>n;
  map<string,int> have;
  while (n--) {string x; cin>>x; ++have[x];}
  if (have.count("red") and have.size()==1)
    cout<<1<<endl;
  else
    cout<<
        accumulate(have.begin(),have.end(),0,[](int a,decltype(*have.begin()) b){return a+values.at(b.first)*b.second;})+
        accumulate(have.begin(),have.end(),0,[](int a,decltype(*have.begin()) b){return max(a,values.at(b.first));})*(have.size()>1)*(have["red"])<<
        endl;
}
