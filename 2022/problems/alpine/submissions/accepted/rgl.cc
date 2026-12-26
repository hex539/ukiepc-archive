#include <bits/stdc++.h>
typedef long double ll; using namespace std;
typedef long double ld;

struct vec2{
  ld x,y;
  
  vec2 operator-(vec2 const &a)const{return {x-a.x,y-a.y};}
  vec2 operator+(vec2 const &a)const{return {x+a.x,y+a.y};}
  vec2 operator*(ld const a)const{return {x*a,y*a};}
  vec2 operator/(ld const a)const{return {x/a,y/a};}
  ld cross_z(vec2 const &a) const{return y*a.x - x*a.y;}
  ld dot(vec2 const &a) const{return x*a.x+y*a.y;}
  ld length() const{return hypotl(x,y);}

  bool within_polygon(vector<vec2> const &v) const{
    bool res=false;

    for (int i=0,j=v.size()-1; i<v.size(); j=i++){
      if ( ((v[i].y<y and v[j].y>=y)
        || (v[j].y<y and v[i].y>=y))
        && (v[i].x<=x || v[j].x<=x)){
        if (v[i].x+(y-v[i].y)/(v[j].y-v[i].y)*(v[j].x-v[i].x)<x){
          res=not res;
        }
      }
    }
    return res;
  }
};

ld area(vector<vec2> const &v){
  ld res=0.L;
  for (int i=0,j=v.size()-1; i<v.size(); j=i++){
    res+=v[i].cross_z(v[j]);
  }
  return abs(res/2.L);
}

int main(){
  vec2 me,you; cin>>me.x>>me.y>>you.x>>you.y;
  int worst=0;
  pair<ld,int> closest_me{1e70L,0};
  pair<ld,int> closest_you{1e70L,0};

  int n; cin>>n; while (n--){
    int m,h; cin>>m>>h;
    vector<vec2> l(m); for (auto &i: l) cin>>i.x>>i.y;
    bool me_in=me.within_polygon(l);
    bool you_in=you.within_polygon(l);
    if (me_in!=you_in){
      worst=max(worst,h);
    }
    if (me_in){
      closest_me=min(closest_me,{area(l),h});
    }
    if (you_in){
      closest_you=min(closest_you,{area(l),h});
    }
  }
  worst=max(worst,closest_me.second);
  worst=max(worst,closest_you.second);
  cout<<worst<<endl;
}
