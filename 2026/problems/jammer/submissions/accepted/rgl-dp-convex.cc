#include <bits/stdc++.h>
using namespace std;

struct Swimmer{
  int id;
  int velocity;
  int group;
};

int main(){
  cout.precision(16);

  int n,l; cin>>n>>l;
  vector<Swimmer> s(n);
  l=min(l,n);

  // Rank by speed
  for (int i=0; i<n; i++) cin>>s[i].velocity, s[i].id=i;
  sort(s.begin(),s.end(),[](Swimmer a,Swimmer b){return a.velocity<b.velocity;});

  // Prefix sums of s[0...i-1].velocity
  vector<int64_t> suv(n+1);
  for (int i=0; i<n; i++) suv[i+1]=suv[i]+s[i].velocity;

  // Solve for where to place "lane dividers"
  vector<vector<pair<int64_t,int>>> dp(l+1,vector<pair<int64_t,int>>(n+1,{INT64_MAX,n}));
  dp[0][n]={0,n};
  for (int i=1; i<=l; i++){
    vector<tuple<int64_t,int64_t,int>> lines;
    int lid=0;
    for (int k=n-1; k>=0; k--){
      if (dp[i-1][k+1].first!=INT64_MAX){
        lines.emplace_back(dp[i-1][k+1].first+suv[k+1],-(k+1),k+1);
      }

      // Eliminate dominated lines
      while (lid+2<lines.size()){
        auto &a=lines[lines.size()-3];
        auto &b=lines[lines.size()-2];
        auto &c=lines[lines.size()-1];
        if ((get<0>(c)-get<0>(b))*(get<1>(a)-get<1>(b)) >= (get<0>(b)-get<0>(a))*(get<1>(b)-get<1>(c))){
          b=c; lines.pop_back();
        }
        else break;
      }

      // Advance through to better lines
      while (lid+1<lines.size()
          and (get<0>(lines[lid  ])+get<1>(lines[lid  ])*s[k].velocity)
           >= (get<0>(lines[lid+1])+get<1>(lines[lid+1])*s[k].velocity)){
        ++lid;
      }

      // Evaluate current best line
      if (lid<lines.size()){
        int const j=k;
        int64_t cost=(get<1>(lines[lid])+j)*s[j].velocity + get<0>(lines[lid]) - suv[j];
        dp[i][j]=min(dp[i][j],{cost,get<2>(lines[lid])});
      }
    }
  }

  // Print answer
  int64_t potential=0;
  for (auto const &i: s) potential+=i.velocity;
  cout<<((long double)(potential-dp[l][0].first))/n<<endl;

  // Reconstruct solution
  for (int i=l,j=0; i>0 and j<n; --i){
    s[j].group=1;
    j=dp[i][j].second;
  }
  for (int i=1; i<n; i++){
    s[i].group+=s[i-1].group;
  }

  // Reorder the swimmers back to input order for printing.
  sort(s.begin(),s.end(),[](Swimmer a,Swimmer b){return a.id<b.id;});
  for (int i=0; i<n; i++) cout<<s[i].group<<(i+1==n?'\n':' ');
}
