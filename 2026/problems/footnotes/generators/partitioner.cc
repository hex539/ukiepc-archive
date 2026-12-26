#include <bits/stdc++.h>
using namespace std;

string ring(int n){
  string s;
  while (n--) s+=char('a'+(rand()%26));
  return s;
}

void go(int n,int on=-1){
  if (on==-1) on=n;
  bool brack=(rand()%2==0);
  if (brack) cout<<"(";
  if (n==1 or (rand()%n<=1)){
    cout<<ring(n);
  }else{
    while (n){
      int k=max((rand()%n)+1,(rand()%n)+1);
      if (n>=on*2/3 and (rand()%2)==0){
        k=on*2/3;
      }else if (n>=on/3 and (rand()%2)==0){
        k=on/3;
      }
      go(k,on);
      n-=k;
    }
  }
  if (brack) cout<<")";
}

int main(int argc,const char **argv){
  int n=10;
  for (int i=1; i<argc; i++)
    if (string(argv[i]).starts_with("--n="))
      n=atoi(argv[i]+4);
    else if (string(argv[i]).starts_with("--seed="))
      srand(atoi(argv[i]+7));
  go(n);
  cout<<endl;
}
