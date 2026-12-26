#include <bits/stdc++.h>
using namespace std;

int main(){
  int me,n,m; cin>>me>>n>>m; unordered_set<int> res={me-1}; while (n--){
    string tmp; cin>>tmp; if (tmp[me-1]=='1'){
      for (int i=m; i--;) if (tmp[i]=='1') res.insert(i);
    }
  }
  cout<<res.size()-1<<endl;
}
