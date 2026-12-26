#include <bits/stdc++.h>
using namespace std;

struct vec2{
  int x,y;

  bool operator<(vec2 const &a)const{return x!=a.x? x<a.x: y<a.y;}

  long double length(){return hypotl(x,y);}

  vec2 operator -(vec2 const &a)const{return {x-a.x,y-a.y};}
  long long operator *(vec2 const &a)const{return {y*(long long)a.x-x*(long long)a.y};}
};

int main(){
  int n; cin>>n;
  long long m; cin>>m;

  vector<vec2> v(n);
  for (auto &i: v) cin>>i.x>>i.y;
  sort(v.begin(),v.end());
  for (int i=n; i--;) if (v[i].y==0) {m-=v[i].x;break;}

  vector<vec2> a,b;
  for (int i=0; i<v.size(); i++){
    while (a.size()>=2 and (a[a.size()-1]-a[a.size()-2])*(v[i]-a[a.size()-1])<=0) a.pop_back();
    a.push_back(v[i]);
  }
  for (int i=v.size(); i--;){
    while (b.size()>=2 and (b[b.size()-1]-b[b.size()-2])*(v[i]-b[b.size()-1])<=0) b.pop_back();
    b.push_back(v[i]);
  }

  long double length=0;
  for (int i=1; i<a.size(); i++) length+=(a[i]-a[i-1]).length();
  for (int i=1; i<b.size(); i++) length+=(b[i]-b[i-1]).length();

  cout.precision(7);
  cout<<(long long)(floor(m/length+1e-16L)+0.5L)<<endl;
}
