#include <algorithm>
#include <iostream>
using namespace std;
typedef long long ll;

ll const lots=1000000007ll;
ll dp[201][101][101];
ll bp[201];

int main(){
  int r,c,l; cin>>r>>c>>l;

  bp[0]=1;
  for (int i=0; i<l; i++)
    for (int j=r; j--;)
      for (int k=c; k--;){
        (dp[i][j][k]+=bp[i])%=lots;
        (bp[i+1]+=dp[i][j][k])%=lots;
        for (int a=max(0,j-1); a<min(r,j+2); a++)
          for (int b=max(0,k-1); b<min(c,k+2); b++)
            (dp[i+1][a][b]-=dp[i][j][k])%=lots;
      }

  ll res=0;
  for (int i=r; i--;)
    for (int j=c; j--;)
      (res+=dp[l-1][i][j])%=lots;

  cout<<res<<endl;
}

