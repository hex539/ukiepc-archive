#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

bool good[2048][2048];

int main(){
  int wn,wm; cin>>wn>>wm;
  vector<string> key(wn);
  for (auto &i: key) cin>>i;

  int cn,cm; cin>>cn>>cm;
  vector<string> corpus(cn);
  for (auto &i: corpus) cin>>i;

  for (int i=0; i+wn<=cn; i++){
    for (int j=0; j+wm<=cm; j++){
      bool matched=true;
      for (int k=0; k<wn; k++){
        if (strncmp(key[k].c_str(),corpus[i+k].c_str()+j,wm)){
          matched=false;
          break;
        }
      }
      if (matched){
        for (int k=0; k<wn; k++){
          memset(good[i+k]+j,1,wm);
        }
      }
    }
  }

  for (int i=0; i<cn; i++){
    for (int j=0; j<cm; j++){
      cout<<(good[i][j]?corpus[i][j]:'.');
    }
    cout<<'\n';
  }
}
