#include <bits/stdc++.h>
using namespace std;

struct Stripe{
  char direction;
  int value;
  char colour;
};

/**
 * Version of greedy.cc that attempts to pass cases like sample 1 by
 * selecting the least-commonly-used letter first when there's a choice.
 */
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

  vector<pair<int,char>> todo;
  for (int i=n; i--;) if (rows[i].size()==1) todo.emplace_back(i,rows[i].begin()->first);
  for (int j=m; j--;) if (cols[j].size()==1) todo.emplace_back(n+j,cols[j].begin()->first);

  int remain[256]={};
  for (int i=n; i--;)
    for (int j=m; j--;)
      remain[v[i][j]]++;

  vector<Stripe> res;
  vector<vector<int>> painted(n,vector<int>(m));
  vector<int> covered(n+m);
  while (not todo.empty()){
    for (int i=todo.size()-1; i-->0;){
      if (remain[todo[i].second]<remain[todo.back().second]){
        swap(todo[i],todo.back());
      }
    }
    int z=todo.back().first; char c=todo.back().second; todo.pop_back();

    if (z<n){
      if (covered[z]==m) continue;
      int i=z;
      res.push_back({'y',i,c});
      for (int j=m; j--;){
        ++painted[i][j], ++covered[i], ++covered[n+j];
        if (1==painted[i][j]){
          if (0==--cols[j][v[i][j]]){
            cols[j].erase(v[i][j]);
            if (cols[j].size()==1) todo.emplace_back(n+j,cols[j].begin()->first);
          }
          --remain[v[i][j]];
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
            if (rows[i].size()==1) todo.emplace_back(i,rows[i].begin()->first);
          }
          --remain[v[i][j]];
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
