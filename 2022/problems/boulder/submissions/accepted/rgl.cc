#include <bits/stdc++.h>
using namespace std;

constexpr int max_dist=100;
int min_height=500;

struct vec2{
  int x,y;
  bool operator==(vec2 const &a)const{return x==a.x && y==a.y;}
  bool operator!=(vec2 const &a)const{return x!=a.x || y!=a.y;}
  bool operator<(vec2 const &a)const{return x!=a.x? x<a.x: y<a.y;}
  int dist(vec2 const &a)const{return (x-a.x)*(x-a.x)+(y-a.y)*(y-a.y);}
};

struct hold{
  vec2 pos;
  string colour;
  int value;
};

int solve2(vector<hold>::iterator s,vector<hold>::iterator t){
  vector<hold> h(s,t);

  // Sentinel node for "not started yet"
  h.push_back({{0,-200000},"none",0});

  // Sort along Y axis
  sort(h.begin(),h.end(),
      [](hold const &a,hold const &b){
        return a.pos.y!=b.pos.y? a.pos.y<b.pos.y: a.pos.x<b.pos.x;
      });

  int const n=h.size();

  int res=0;
  vector<vector<int>> dp(n,vector<int>(n,-1));
  for (int a=-1; a<n; a++){
    for (int b=0; b<a; b++){
      if (h[a].pos.y<=max_dist and h[b].pos.y<=max_dist){
        dp[a][b]=max(dp[a][b],h[a].value+h[b].value);
      }
      if (dp[a][b]==-1){
        continue;
      }
      // if (n==25) cerr<<" can ("<<h[a].pos.x<<" "<<h[a].pos.y<<") ("<<h[b].pos.x<<" "<<h[b].pos.y<<")"<<endl;
      // if (n==26) cerr<<" can ("<<h[a].value<<") ("<<h[b].value<<") = "<<dp[a][b]<<endl;
      if (h[a].pos.dist(h[b].pos)<=max_dist*max_dist and h[a].pos.y!=h[b].pos.y and (h[a].pos.y>=min_height or h[b].pos.y>=min_height)){
        res=max(res,dp[a][b]);
      }
      for (int c=max(a,b)+1; c<n; c++){
        if ((h[a].pos.dist(h[c].pos)<=max_dist*max_dist or a==0 and h[c].pos.y<=max_dist) and h[a].pos.y<h[c].pos.y){
          dp[c][b]=max(dp[c][b],dp[a][b]+h[c].value);
        }
        if ((h[b].pos.dist(h[c].pos)<=max_dist*max_dist or b==0 and h[c].pos.y<=max_dist) and h[b].pos.y<h[c].pos.y){
          dp[c][a]=max(dp[c][a],dp[a][b]+h[c].value);
        }
      }
    }
  }
  return res;
}

int solve(vector<hold>::iterator a,vector<hold>::iterator b){
  int const n=b-a;

  vector<int> dp1(n+1);
  for (int t=1; t<=n; t++){
    if (t==n or (a+t-1)->pos.x!=(a+t)->pos.x){
      bool met_down=false;
      bool met_up=false;
      for (int s=t; s--;){
        met_down|=((a+s)->pos.y<=max_dist);
        met_up|=((a+s)->pos.y>=min_height);
        if (met_down and met_up and (s==0 or (a+s)->pos.x!=(a+s-1)->pos.x)){
          dp1[t]=max(dp1[t],dp1[s]+solve2(a+s,a+t));
        }
      }
    }
    dp1[t]=max(dp1[t],dp1[t-1]);
  }

  return dp1[n];
}

int main(){
  int n; cin>>n>>min_height;
  vector<hold> holds(n); for (auto &i: holds) cin>>i.pos.x>>i.pos.y>>i.colour>>i.value;
  sort(
      holds.begin(),
      holds.end(),
      [](hold const &a,hold const &b){
        return
            a.colour!=b.colour? a.colour<b.colour:
            a.pos!=b.pos? a.pos<b.pos:
            a.value<b.value;
      });


  int res=0;
  for (int i=1,j=0; i<n; i++){
    if (i==n-1 or holds[i].colour!=holds[i+1].colour){
      auto old=res;
      res+=solve(holds.begin()+j,holds.begin()+(i+1));
      // cerr<<"solve = "<<res-old<<endl;
      j=i+1;
    }
  }
  cout<<res<<endl;
}
