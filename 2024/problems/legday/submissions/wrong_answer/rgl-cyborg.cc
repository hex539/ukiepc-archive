#include <bits/stdc++.h>
using namespace std;

constexpr int MONTH=31;
constexpr int WEEK=7;

constexpr const char *REST[2]={u8"\U0001f916", "😎"};
constexpr const char *LEG[2]={u8"\U0001f9Bf", "🦵"};
constexpr const char *ARM[2]={u8"\U0001f9Be", "💪"};

int main(){
  int n; cin>>n;
  vector<bool> rest(n),leg(n);

  for (int i=0; i<n; i++){
    string s; cin>>s;
    if (s.find("rest")!=string::npos){
      rest[i]=true;
    }
    if (s.find("leg")!=string::npos){
      leg[i]=true;
    }
  }

  for (int i=0; i<31; i++){
    if (i%WEEK==0){
      cout<<i/WEEK+1<<' ';
    }
    cout<<(rest[i%n]?REST:leg[i%n]?LEG:ARM)[i%2];
    if (i%WEEK==WEEK-1){
      cout<<endl;
    }
  }
  if (MONTH%WEEK!=WEEK){
    cout<<endl;
  }
}
