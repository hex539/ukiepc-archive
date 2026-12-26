#include <bits/stdc++.h>
using namespace std;

int main(){
  string s; cin>>s;
  int const n=(s.size()-2)/3;

  string x,y,z;
  for (int i=0; i<n; i++){
    x+=s[i];
    y+=s[i+1*n+1];
    z+=s[i+2*n+2];
  }

  // Try all of the possibilities for assigning {a,b,c,d,e}.
  // Simulate them in the inner loop.
  for (int a=10; a--;)
    for (int b=10; b--;) if (b!=a)
      for (int c=10; c--;) if (c!=b and c!=a)
        for (int d=10; d--;) if (d!=c and d!=b and d!=a)
          for (int e=10; e--;) if (e!=d and e!=c and e!=b and e!=a){
            int carry=0;
            for (int k=n; k--;){
              int dig=
                  (x[k]=='a'?a:x[k]=='b'?b:x[k]=='c'?c:x[k]=='d'?d:e)+
                  (y[k]=='a'?a:y[k]=='b'?b:y[k]=='c'?c:y[k]=='d'?d:e)+
                  carry;
              int ned=
                  (z[k]=='a'?a:z[k]=='b'?b:z[k]=='c'?c:z[k]=='d'?d:e);
              carry=dig/10;
              if ((dig%10)!=ned){
                carry=1;
                break;
              }
            }
            if (carry==0){
              cout<<a<<b<<c<<d<<e<<endl;
              return 0;
            }
          }

  cout<<"impossible"<<endl;
  return 0;
}
