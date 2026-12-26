#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
typedef long long ll;

ll p[1000000];
ll x[1000000];

int main(){
    ios::sync_with_stdio(false);

    int m,n; cin>>m>>n;
    for (int i=0; i<m; i++) cin>>p[i];
    for (int i=0; i<n; i++) cin>>x[i];

    vector<ll> res;
    for (int i=0; i+m<=n; i++){
        bool ok=true;
        for (int j=2; j<m; j++){
            if ((x[i+j]-x[i+j-1])*(__int128)(p[1]-p[0]) != (x[i+1]-x[i])*(__int128)(p[j]-p[j-1])){
                ok=false;
                break;
            }
        }
        if (ok){
            res.push_back(x[i+1]-x[i]);
        }
    }

    int answer=!!res.size();
    sort(res.begin(),res.end());
    for (int i=1; i<res.size(); i++) answer+=(res[i]!=res[i-1]);
    cout<<answer<<endl;
    for (int i=0; i<res.size(); i++) if (i==0 or res[i]!=res[i-1]) cout<<res[i]<<(--answer?" ":"\n");
    if (not answer) cout<<"\n";
}
