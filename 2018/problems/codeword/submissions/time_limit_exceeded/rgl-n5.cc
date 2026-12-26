#include <algorithm>
#include <iostream>
using namespace std;
typedef long long ll;

ll const lots=1000000007ll;
ll dp[201][101][101];

int main(){
  int r,c,l; cin>>r>>c>>l;

  for (int i=r; i--;)
    for (int j=c; j--;)
      dp[0][i][j]=1;

  for (int i=0; i<l; i++)
    for (int j=r; j--;)
      for (int k=c; k--;)
        for (int a=r; a--;)
          for (int b=c; b--;)
            if (abs(a-j)>1 or abs(b-k)>1)
              (dp[i+1][a][b]+=dp[i][j][k])%=lots;

  ll res=0;
  for (int i=r; i--;)
    for (int j=c; j--;)
      (res+=dp[l-1][i][j])%=lots;

  cout<<res<<endl;
}

