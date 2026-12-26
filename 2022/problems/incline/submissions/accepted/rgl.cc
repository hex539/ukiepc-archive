#include <bits/stdc++.h>
using namespace std;

int dx[4]={-1,0,+1,0};
int dy[4]={0,-1,0,+1};
int dist[3000][3000][4];
string row[3000];

int main(){
  int r,c; cin>>r>>c;

  pair<int,int> sp={-1,-1},tp={-1,-1};
  for (int i=0; i<r; i++){
    cin>>row[i];
    for (int j=0; j<c; j++){
      if (row[i][j]=='t'){
        tp={i,j};
      }else if (row[i][j]=='s'){
        sp={i,j};
      }
    }
  }
  assert(sp.first!=-1 and tp.first!=-1);

  priority_queue<tuple<int,int,int,int>> todo;
  for (int i=4; i--;){
    dist[sp.first][sp.second][i]=1;
    todo.push({-1,sp.first,sp.second,i});
  }

  while (not todo.empty()){
    int dis=-get<0>(todo.top());
    int x=get<1>(todo.top());
    int y=get<2>(todo.top());
    int d=get<3>(todo.top());
    todo.pop();

    if (x==tp.first and y==tp.second){
      cout<<dis<<endl;
      return 0;
    }

    int xd=x+dx[d];
    int yd=y+dy[d];
    if (row[xd][yd]=='x'){
      for (int z=4; z--;){
        if (dist[x][y][z]==0 or dis+1<dist[x][y][z]){
          dist[x][y][z]=dis+1;
          todo.push({-(dis+1),x,y,z});
        }
      }
    }else{
      if (dist[xd][yd][d]==0 or dis<dist[xd][yd][d]){
        dist[xd][yd][d]=dis;
        todo.push({-dis,xd,yd,d});
      }
    }
  }

  cout<<"impossible"<<endl;
}
