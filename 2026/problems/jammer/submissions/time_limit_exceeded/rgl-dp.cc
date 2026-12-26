#include <bits/stdc++.h>
using namespace std;

struct Swimmer{
  int id;
  int velocity;
  int group;
};

int main(){
  cout.precision(12);

  int n,l; cin>>n>>l;
  vector<Swimmer> s(n);
  l=min(l,n);

  // Rank by speed
  for (int i=0; i<n; i++) cin>>s[i].velocity, s[i].id=i;
  sort(s.begin(),s.end(),[](Swimmer a,Swimmer b){return a.velocity<b.velocity;});

  // Solve for where to place "lane dividers"
  vector<vector<pair<int64_t,int>>> dp(l+1,vector<pair<int64_t,int>>(n+1,{INT64_MAX,n}));
  dp[0][n]={0,n};
  for (int i=1; i<=l; i++){
    for (int j=n; j--;){
      int64_t cost=0;
      for (int k=j; k<n; k++){
        cost+=(s[k].velocity-s[j].velocity);
        if (dp[i-1][k+1].first!=INT64_MAX){
          dp[i][j]=min(dp[i][j],{dp[i-1][k+1].first+cost,k+1});
        }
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
