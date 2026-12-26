#include<bits/stdc++.h>

using namespace std;

#define rep(i,a,b) for(ll i=a;i<b;i++)
#define rrep(i,a,b) for(lli=b-1;i>=a;i--)
#define trav(x,a) for(auto &x:a)
#define sz(v) ll(v.size())
#define all(v) v.begin(),v.end()

typedef long double ld;
typedef long long ll;
typedef vector<ll> vi;
typedef pair<ll,ll> pii;
vector<ld> s,v;
ld f(ld t){
    ld mn = 1e18;
    ld mx = -1e18;
    rep(i,0,sz(s)){
        mn = min(mn,s[i]+v[i]*t);
        mx = max(mx,s[i]+v[i]*t);
    }
    return mx-mn;
}

ld gss(ld a, ld b){
    ld r = (sqrt(5)-1)/2,eps=1e-12;
    ld x1 = b-r*(b-a), x2 = a+r*(b-a);
    ld f1 = f(x1),f2 = f(x2);
    while(b-a>eps){
        if(f1<f2){
            b=x2;x2=x1;f2=f1;
            x1=b-r*(b-a);f1=f(x1);
        } else{
            a=x1;x1=x2;f1=f2;
            x2=a+r*(b-a);f2=f(x2);
        }
    }return a;
}

int main(){
    ll n;
    cin>>n;
    s.resize(n);
    rep(i,0,n) cin>>s[i];
    v.resize(n);
    rep(i,0,n) cin>>v[i];

    cout<<setprecision(18)<<fixed<<f(gss(0,1e18))<<endl;
}
