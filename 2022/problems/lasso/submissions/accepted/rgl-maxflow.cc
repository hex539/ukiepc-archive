#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll const lots=1ll<<50ll;

struct Graph{
  int s,t;
  vector<map<int,ll>> edge;
  vector<ll> level;

  bool bfs(){
    level=vector<ll>(edge.size(),-1);
    queue<int> todo;
    level[s]=0;

    for (todo.push(s); not todo.empty(); todo.pop()){
      for (auto i: edge[todo.front()]){
        if (i.second<=0 or ~level[i.first]) continue;
        level[i.first]=level[todo.front()]+1;
        todo.push(i.first);
      }
    }
    return ~level[t];
  }

  ll dfs(int x, ll m=lots){
    if (x==t or not m) return m;
    ll res=0,k;

    for (auto &i: edge[x]){
      if (level[i.first]==level[x]+1 and (k=dfs(i.first,min(m-res,i.second)))){
        res+=k;
        i.second-=k;
        edge[i.first][x]+=k;
      }
    }

    if (not res) level[x]=-1;
    return res;
  }

  ll min_cut(){
    ll res=0;
    while (bfs()) res+=dfs(s);
    return res;
  }
};

constexpr ll BIG_ONE=1'000'000'000'000ll;
constexpr ll BIG_SQRT2=BIG_ONE*sqrtl(2);

int main(){
  int rows,cols; cin>>rows>>cols;
  vector<string> cell(rows); for (auto &i: cell) cin>>i;

  int const src=rows*cols*4;
  int const snk=rows*cols*4+1;
  Graph g={src,snk};
  g.edge.resize(rows*cols*4+2);

  for (int i=0; i<rows; i++){
    for (int j=0; j<cols; j++){
      int const idx=(i*cols+j)*4;

      // Uncovered areas
      if (cell[i][j]=='x'){
        for (int k=0; k<4; k++) g.edge[idx+k][snk]=BIG_ONE*1000;
      }

      // Axis lines
      g.edge[i==0?      src: idx-4*cols +2][idx+0]=BIG_ONE;
      g.edge[i==rows-1? src: idx+4*cols +0][idx+2]=BIG_ONE;
      g.edge[j==0?      src: idx-4      +1][idx+3]=BIG_ONE;
      g.edge[j==cols-1? src: idx+4      +3][idx+1]=BIG_ONE;

      // Diagonals
      g.edge[idx+0][idx+1] = g.edge[idx+1][idx+0]=BIG_SQRT2/2;
      g.edge[idx+1][idx+2] = g.edge[idx+2][idx+1]=BIG_SQRT2/2;
      g.edge[idx+2][idx+3] = g.edge[idx+3][idx+2]=BIG_SQRT2/2;
      g.edge[idx+3][idx+0] = g.edge[idx+0][idx+3]=BIG_SQRT2/2;
    }
  }

  cout.precision(11);
  cout<<fixed<<g.min_cut()/1e12L<<endl;
}
