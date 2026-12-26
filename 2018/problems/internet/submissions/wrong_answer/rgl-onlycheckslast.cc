#include <bits/stdc++.h>
using namespace std;

struct Shop{
  int open,close,rate;
};

struct Edge{
  int time,stime,a,b;
  bool operator<(Edge const &a)const{
    return time<a.time or time==a.time and stime<a.stime;
  }
};

int main(){
  int data; cin>>data;

  int n; cin>>n;
  vector<Shop> coffee(n); for (auto &i: coffee) cin>>i.open>>i.close>>i.rate;

  vector<vector<int>> dist(n,vector<int>(n));
  vector<Edge> edges;
  for (int i=0; i<n; i++){
    for (int j=0; j<n; j++){
      cin>>dist[i][j];
      if (i==j){
        continue;
      }
      if (coffee[j].open-dist[i][j]>=coffee[i].open and coffee[j].open-dist[i][j]<=coffee[i].close){
        edges.push_back({coffee[j].open, coffee[j].open-dist[i][j], i, j});
      }
      if (coffee[i].close+dist[i][j]<=coffee[j].close){
        edges.push_back({max(coffee[i].close+dist[i][j], coffee[j].open), coffee[i].close, i, j});
      }
    }
  }

  vector<map<int,int>> best(n);
  for (int i=0; i<n; i++){
    best[i][coffee[i].open]=0-coffee[i].rate*coffee[i].open;
  }

  sort(edges.begin(),edges.end());
  for (auto e: edges){
    auto it=best[e.a].upper_bound(e.stime);
    if (it==best[e.a].begin()) continue; else --it;

    int data_at=it->second+e.stime*coffee[e.a].rate;
    int score=data_at-e.time*coffee[e.b].rate;
    if (score>best[e.b].rbegin()->second){
      best[e.b][e.time]=score;
    }
  }

  int res=(1<<29);
  for (int i=0; i<n; i++){
    int score=best[i].rbegin()->second;
    if (score+coffee[i].rate*best[i].rbegin()->first<=data and
        score+coffee[i].rate*coffee[i].close>=data){
      res=min(res,(data-score+coffee[i].rate-1)/coffee[i].rate);
    }
  }

  if (res==(1<<29)){
    cout<<"impossible"<<endl;
  }else{
    cout<<res<<endl;
  }
}
