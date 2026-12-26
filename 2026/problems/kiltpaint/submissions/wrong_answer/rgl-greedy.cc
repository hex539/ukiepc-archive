#include <bits/stdc++.h>
using namespace std;

struct Stripe{
  char direction;
  int value;
  char colour;
};

int main(){
  int n,m; cin>>n>>m;
  vector<string> v(n); for (auto &i: v) cin>>i;
  vector<string> w(m); for (int j=0; j<m; j++) for (auto &i: v) w[j]+=i[j];

  vector<map<char,int>> rows(n);
  vector<map<char,int>> cols(m);

  for (int i=n; i--;)
    for (int j=m; j--;)
      ++rows[i][v[i][j]],
      ++cols[j][v[i][j]];

  queue<pair<int,char>> todo;
  for (int i=n; i--;) if (rows[i].size()==1) todo.emplace(i,rows[i].begin()->first);
  for (int j=m; j--;) if (cols[j].size()==1) todo.emplace(n+j,cols[j].begin()->first);

  vector<Stripe> res;
  vector<vector<int>> painted(n,vector<int>(m));
  vector<int> covered(n+m);
  while (not todo.empty()){
    int z=todo.front().first; char c=todo.front().second; todo.pop();

    if (z<n){
      if (covered[z]==m) continue;
      int i=z;
      res.push_back({'y',i,c});
      for (int j=m; j--;){
        ++painted[i][j], ++covered[i], ++covered[n+j];
        if (1==painted[i][j]){
          if (0==--cols[j][v[i][j]]){
            cols[j].erase(v[i][j]);
            if (cols[j].size()==1) todo.emplace(n+j,cols[j].begin()->first);
          }
        }
      }
    }else{
      if (covered[z]==n) continue;
      int j=z-n;
      res.push_back({'x',j,c});
      for (int i=n; i--;){
        ++painted[i][j], ++covered[i], ++covered[n+j];
        if (1==painted[i][j]){
          if (0==--rows[i][v[i][j]]){
            rows[i].erase(v[i][j]);
            if (rows[i].size()==1) todo.emplace(i,rows[i].begin()->first);
          }
        }
      }
    }
  }

  for (int i=n; i--;)
    for (int j=m; j--;)
      if (not painted[i][j]){
        cout<<"no"<<endl;
        return 0;
      }

  reverse(res.begin(),res.end());
  cout<<res.size()<<endl;
  for (auto &i: res){
    cout<<i.direction<<'='<<i.value+1<<' '<<i.colour<<endl;
  }
}
