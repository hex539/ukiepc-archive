#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef long double ld;

struct vec2{
  ll x,y;

  vec2 operator-(vec2 const &a)const{return {x-a.x,y-a.y};}
  ll operator*(vec2 const &a)const{return {y*a.x-x*a.y};}
  ld dist()const{return hypotl(x,y);}
};

struct tri{
  int a,b,c;

  int &operator[](int i){return i==0?a:i==1?b:c;}
  int const &operator[](int i)const{return i==0?a:i==1?b:c;}
};

/**
 * This is the same as rgl-monotone.cc except it skips doing
 * triangulation by itself and strips out all logging.
 *
 * This is more like what a team would actually write in
 * contest conditions.
 */
int main(){
  int n,a,b; cin>>n>>a>>b; --a,--b;
  vector<vec2> s(n); for (auto &i: s) cin>>i.x>>i.y;
  vector<tri> t(n-2);
  for (int i=0; i<n-2; i++){
    assert(cin>>t[i].a>>t[i].b>>t[i].c);
    --t[i].a,--t[i].b,--t[i].c;
  }

  map<pair<int,int>,int> shed;
  for (int i=t.size(); i--;){
    shed[{t[i].a,t[i].b}]=i;
    shed[{t[i].b,t[i].c}]=i;
    shed[{t[i].c,t[i].a}]=i;
  }

  vector<int> p(t.size(),-1);
  vector<int> todo;
  vector<int> path;

  // find path from a to b in the form of a triangle strip
  // extracted from the triangle tree
  for (int i=t.size(); i--;)
    if (t[i].a==a or t[i].b==a or t[i].c==a)
      {p[i]=i; todo.push_back(i);}
  for (int ii=0; ii<todo.size(); ii++){
    int i=todo[ii];
    if (t[i].a==b or t[i].b==b or t[i].c==b){
      path.push_back(i);
      while (i!=p[i]) path.push_back(p[i]), i=p[i];
      reverse(path.begin(),path.end());
      break;
    }
    for (map<pair<int,int>,int>::iterator j: {
        shed.find({t[i].b,t[i].a}),
        shed.find({t[i].c,t[i].b}),
        shed.find({t[i].a,t[i].c})}){
      if (j!=shed.end() and p[j->second]==-1){
        todo.push_back(j->second);
        p[j->second]=i;
      }
    }
  }
  assert(not path.empty());

/*
  Algorithm:
    - start with a point and a triangle
      - add the two other points of the triangle to convex chains
    - repeatedly try to add the next triangle, which consists of:
      - one shared edge
      - one exterior (sleeve) edge
      - one internal (portal) edge
    - add an end of the portal to each convex chain
      - reduce the convex chains
      - if the convex chains cross over, it means one of the chains collapsed
        - pivot on the reflex vertex from the other chain
        - start again from the triangle after the portal.
*/
  vector<pair<int,int>> portals={{a,a}};
  for (int i=1; i<path.size(); i++){
    tri const &tin=t[path[i]];
    tri const &tip=t[path[i-1]];
    for (int j=2,k=0; k<3; j=k++)
      for (int u=2,v=0; v<3; u=v++)
        if (tin[u]==tip[k] and tin[v]==tip[j])
          portals.emplace_back(tip[j],tip[k]);
  }
  portals.push_back({b,b});

  ld dist=0.L;
  vector<int> route={a};

  int c=a;
  vector<int> hl={a},hr={a};
  for (int i=1; i<portals.size(); i++){
    int u=portals[i].first,v=portals[i].second;
    int nx=-1;

    // update right reflex chain
    if (u!=hr.back()){
      while (hr.size()>=2
          and (s[u]-s[hr[hr.size()-1]]) * (s[hr[hr.size()-1]]-s[hr[hr.size()-2]]) >= 0)
            hr.pop_back();
      hr.push_back(u);

      if (hl.size()>1 and hr.size()>1
          and (s[hl[1]]-s[hr.back()])*(s[hr.back()]-s[c])<=0){
        nx=hl[1];
      }
    }

    // update left reflex chain
    if (v!=hl.back() and nx==-1){
      while (hl.size()>=2
          and (s[v]-s[hl[hl.size()-1]]) * (s[hl[hl.size()-1]]-s[hl[hl.size()-2]]) <= 0)
            hl.pop_back();
      hl.push_back(v);
      if (hl.size()>1 and hr.size()>1
          and (s[hr[1]]-s[hl.back()])*(s[hl.back()]-s[c])>=0){
        nx=hr[1];
      }
    }
    // check for overlapping chains
    if (nx!=-1){
      dist+=(s[nx]-s[c]).dist();
      route.push_back(nx);
      c=nx;
      hl={c};
      hr={c};
      while (i>0 and portals[i].first!=c and portals[i].second!=c) --i;
      while (i+1<portals.size() and (portals[i+1].first==c or portals[i+1].second==c)) ++i;
      --i;
    }
  }

  cout.precision(20);
  cout<<dist<<endl;
}
