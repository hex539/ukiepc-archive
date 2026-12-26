#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;

bool asy=false;
bool png=false;
bool debug=false;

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

bool pitt(vec2 p,vec2 a,vec2 b,vec2 c){
  ll d1=(b-a)*(p-a);
  ll d2=(c-b)*(p-b);
  ll d3=(a-c)*(p-a);

  return d1<=0 and d2<=0 and d3<=0
      or d1>=0 and d2>=0 and d3>=0;
}

vector<tri> triangulate(vector<vec2> const &p){
  vector<tri> res;

  // circular linked list of remaining vertices
  vector<int> nex(p.size()),prv(p.size());
  for (int i=0; i<p.size(); i++){
    nex[i]=(i+1)%p.size();
    prv[nex[i]]=i;
  }

  auto concave=[&p](int a,int b,int c){
    return (p[c]-p[b])*(p[b]-p[a])>0;
  };

  unordered_set<int> todo;
  for (int i=0; i<p.size(); i++)
    if (concave(prv[i],i,nex[i]))
      todo.insert(i);

  for (int i=p.size(); i>=3; i--){
    bool ok=false;
    while (not todo.empty()){
      int b=*todo.begin(); todo.erase(b);
      int a=prv[b];
      int c=nex[b];
      ok=true;
      for (int j=nex[nex[b]]; j!=a; j=nex[j])
        if (pitt(p[j],p[b],p[a],p[c])){
          ok=false;
          break;
        }
      if (ok){
        res.push_back(tri{a,b,c});
        nex[a]=c;
        prv[c]=a;
        if (concave(prv[a],a,nex[a])) todo.insert(a); else todo.erase(a);
        if (concave(prv[c],c,nex[c])) todo.insert(c); else todo.erase(c);
        break;
      }
    }
    assert(ok);
  }

  return res;
}

int main(int argc,const char **argv){
  for (int i=1; i<argc; i++)
    asy|=(string("--explain")==argv[i]),
    png|=(string("--png")==argv[i]);

  if (asy){
    cerr<<"settings.outformat=\""<<(png?"png":"pdf")<<"\";"<<endl;
    cerr<<"size(60cm,60cm);"<<endl<<endl;
  }

  int n,a,b; cin>>n>>a>>b; --a,--b;
  vector<vec2> s(n); for (auto &i: s) cin>>i.x>>i.y;

  if (asy){
    cerr<<"path[] poly = ";
    for (int i=0; i<n; i++){
      cerr<<"("<<s[i].x<<","<<s[i].y<<") -- ";
    }
    cerr<<"cycle;"<<endl;
  }

  vector<tri> t=triangulate(s);
  cerr<<"// done triangulating"<<endl;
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
  if (path.empty()){
    cout<<"impossible"<<endl;
    return 0;
  }

  if (asy){
    cerr<<"path[] tris = {"<<endl;
    for (int i=0; i<path.size(); i++){
      int u=t[path[i]].a, v=t[path[i]].b, w=t[path[i]].c;
      cerr<<"  ("<<s[u].x<<","<<s[u].y<<") -- ("<<s[v].x<<","<<s[v].y<<") -- ("<<s[w].x<<","<<s[w].y<<") -- cycle,"<<endl;
    }
    cerr<<"};"<<endl;
  }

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
    bool found=false;
    for (int j=2,k=0; k<3; j=k++)
      for (int u=2,v=0; v<3; u=v++)
        if (tin[u]==tip[k] and tin[v]==tip[j]){
          assert(not found);
          found=true;
          portals.emplace_back(tip[j],tip[k]);
        }
    assert(found);
  }
  portals.push_back({b,b});

  ld dist=0.L;
  vector<int> route={a};

  if (asy){
    cerr<<"path[] portals = {"<<endl;
    for (int i=1; i+1<portals.size(); i++){
      int u=portals[i].first,v=portals[i].second;
      cerr<<"  ("<<s[u].x<<","<<s[u].y<<") -- ("<<s[v].x<<","<<s[v].y<<"),"<<endl;
    }
    cerr<<"};"<<endl;
  }

  int c=a;
  vector<int> hl={a},hr={a};
  for (int i=1; i<portals.size(); i++){
    int u=portals[i].first,v=portals[i].second;
    if (debug){
      cerr<<"// portal ("<<s[u].x<<","<<s[u].y<<") -- ("<<s[v].x<<","<<s[v].y<<")"<<endl;
    }
    int nx=-1;

    // update right reflex chain
    if (u!=hr.back()){
      while (hr.size()>=2
          and (s[u]-s[hr[hr.size()-1]]) * (s[hr[hr.size()-1]]-s[hr[hr.size()-2]]) >= 0)
            hr.pop_back();
      hr.push_back(u);

      if (hl.size()>1 and hr.size()>1
          and (s[hl[1]]-s[hr.back()])*(s[hr.back()]-s[c])<=0){
        if (debug) cerr<<"// -> collapse right, pivot left"<<endl;
        nx=hl[1];
      }
    }

    if (debug){
      cerr<<"//   chain_r";
      for (auto j: hr) cerr<<" "<<j<<"("<<s[j].x<<","<<s[j].y<<")";
      cerr<<endl;
    }
    // update left reflex chain
    if (v!=hl.back() and nx==-1){
      while (hl.size()>=2
          and (s[v]-s[hl[hl.size()-1]]) * (s[hl[hl.size()-1]]-s[hl[hl.size()-2]]) <= 0)
            hl.pop_back();
      hl.push_back(v);
      if (hl.size()>1 and hr.size()>1
          and (s[hr[1]]-s[hl.back()])*(s[hl.back()]-s[c])>=0){
        if (debug) cerr<<"// -> collapse left, pivot right"<<endl;
        nx=hr[1];
      }
    }
    if (debug){
      cerr<<"//   chain_l";
      for (auto j: hl) cerr<<" "<<j<<"("<<s[j].x<<","<<s[j].y<<")";
      cerr<<endl;
    }
    // check for overlapping chains
    if (nx!=-1){
      if (debug) {
        cerr<<"// pivot @ ("<<s[nx].x<<","<<s[nx].y<<") = "<<c<<" -> "<<nx<<endl;
      }
      dist+=(s[nx]-s[c]).dist();
      route.push_back(nx);
      c=nx;
      hl={c};
      hr={c};
      while (i>0 and portals[i].first!=c and portals[i].second!=c) --i;
      while (i+1<portals.size() and (portals[i+1].first==c or portals[i+1].second==c)) ++i;
      if (debug) cerr<<"// go to portal "<<i<<endl;
      --i;
    }
  }

  if (asy){
    cerr<<"path route = ";
    for (int i=0; i<route.size(); i++){
      cerr<<"("<<s[route[i]].x<<","<<s[route[i]].y<<")"<<(i+1==route.size()?";\n":" -- ");
    }
    cerr<<"for (int i = 0; i < tris.length; ++i) {filldraw(tris[i], green + opacity(0.2), blue);}"<<endl;
    cerr<<"// for (int i = 0; i < portals.length; ++i) {draw(portals[i], black + linewidth(12bp));}"<<endl;
    cerr<<"draw(poly);"<<endl;
    cerr<<"draw(route, red + linewidth(14bp));"<<endl;
    if (png) cerr<<"shipout(bbox(0.5cm, Fill(white)));"<<endl;
  }

  cout.precision(20);
  cout<<dist<<endl;
}
