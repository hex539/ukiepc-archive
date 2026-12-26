#include <iostream>
#include <string>
using namespace std;

int main(){
  string s; cin>>s;
  int n; cin>>n; while (n-->0){
    int a,b; cin>>a>>b;
    s=s.substr(a,b);
  }
  cout<<s<<endl;
}
