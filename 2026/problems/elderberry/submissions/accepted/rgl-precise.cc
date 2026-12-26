#include <bits/stdc++.h>
using namespace std;

int main(){
  long double a,b,c; cin>>a>>b>>c;
  long double v=max(a*10, max(b*10, c*3));
 
  cout.precision(10);
  cout<<fixed<<(v-a*10)/30.L<<" "<<(v-b*10)/30.L<<" "<<(v-c*3)/30.L<<endl;
}
