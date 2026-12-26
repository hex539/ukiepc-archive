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

// vec2 but with sheared y-coordinate to remove horizontal edges
struct wac2 {
  ll x, y;
  __int128 ys;
  int id;
};

ld get_x(int e, ld Y, const vector<wac2> &pts, int n) {
  int u = e;
  int v = (e + 1) % n;
  ld frac = (ld)(pts[u].ys - Y) / (ld)(pts[u].ys - pts[v].ys);
  return (ld)pts[u].x + (ld)(pts[v].x - pts[u].x) * frac;
}

struct EdgeCmp {
  using is_transparent = void;
  const vector<wac2>* pts;
  int n;
  ld* pY;

  bool operator()(int a, int b) const {
    if (a == b) return false;
    ld xa = get_x(a, *pY, *pts, n);
    ld xb = get_x(b, *pY, *pts, n);
    if (xa != xb) return xa < xb;
    return a < b;
  }
  bool operator()(int a, ld xb) const {
    return get_x(a, *pY, *pts, n) < xb;
  }
  bool operator()(ld xa, int b) const {
    return xa < get_x(b, *pY, *pts, n);
  }
};

struct PairHash {
  size_t operator()(pair<int,int> const &pr) const {
    return ((size_t)pr.first << 32) ^ (size_t)pr.second;
  }
};

// linearithmic simple polygon triangulator (monotone chain algorithm)
vector<tri> triangulate_overkill(vector<vec2> const &p){
  int n = p.size();
  vector<tri> res;
  if (n < 3) return res;

  // ensures CCW
  auto add_tri = [&](int a, int b, int c) {
    if ((p[c] - p[a]) * (p[b] - p[a]) < 0) swap(b, c);
    res.push_back(tri{a, b, c});
  };

  if (n == 3) {
    add_tri(0, 1, 2);
    return res;
  }

  // shear coordinates to avoid two vertices sharing sweep coordinates.
  vector<wac2> pts(n);
  for (int i = 0; i < n; i++) {
    pts[i].x = p[i].x;
    pts[i].y = p[i].y;
    pts[i].ys = (__int128)p[i].y * 4000000000000LL + p[i].x;
    pts[i].id = i;
  }

  // classify vertices into Start, End, Split, Merge, and Regular
  enum VertexType { START, END, SPLIT, MERGE, REGULAR_LEFT, REGULAR_RIGHT };
  vector<VertexType> types(n);

  for (int i = 0; i < n; i++) {
    int prev = (i - 1 + n) % n;
    int next = (i + 1) % n;
    bool prev_below = pts[prev].ys < pts[i].ys;
    bool next_below = pts[next].ys < pts[i].ys;

    vec2 u = p[i] - p[prev];
    vec2 v = p[next] - p[i];
    ll cp = u.x * v.y - u.y * v.x;

    if (prev_below && next_below) {
      types[i] = (cp > 0) ? START : SPLIT;
    } else if (!prev_below && !next_below) {
      types[i] = (cp > 0) ? END : MERGE;
    } else {
      types[i] = prev_below ? REGULAR_LEFT : REGULAR_RIGHT;
    }
  }

  vector<int> order(n);
  iota(order.begin(), order.end(), 0);
  sort(order.begin(), order.end(), [&](int a, int b) {
    return pts[a].ys > pts[b].ys;
  });

  vector<bool> is_merge(n, false);
  for (int i = 0; i < n; i++) {
    if (types[i] == MERGE) is_merge[i] = true;
  }

  ld cur_Y = 0;
  EdgeCmp cmp{&pts, n, &cur_Y};
  set<int, EdgeCmp> T(cmp);
  vector<set<int, EdgeCmp>::iterator> edge_it(n);
  vector<int> helper(n, -1);
  set<pair<int,int>> diagonals;

  auto add_diag = [&](int u, int v) {
    if (u != v && u != (v + 1) % n && v != (u - 1 + n) % n) {
      if (u > v) swap(u, v);
      diagonals.insert({u, v});
    }
  };

  auto find_left = [&](int v) {
    ld target_x = pts[v].x;
    auto it = T.lower_bound(target_x);
    assert(it != T.begin());
    --it;
    return *it;
  };

  // sweep to add diagonals decomposing into monotone pieces
  for (int i : order) {
    cur_Y = (ld)pts[i].ys;
    int prev = (i - 1 + n) % n;
    int next = (i + 1) % n;
    bool prev_below = pts[prev].ys < pts[i].ys;
    bool next_below = pts[next].ys < pts[i].ys;

    if (!prev_below) {
      if (is_merge[helper[prev]]) {
        add_diag(i, helper[prev]);
      }
      T.erase(edge_it[prev]);
    }

    if (types[i] == SPLIT) {
      int ej = find_left(i);
      add_diag(i, helper[ej]);
      helper[ej] = i;
    } else if (types[i] == MERGE || types[i] == REGULAR_LEFT) {
      int ej = find_left(i);
      if (is_merge[helper[ej]]) {
        add_diag(i, helper[ej]);
      }
      helper[ej] = i;
    }

    if (next_below) {
      edge_it[i] = T.insert(i).first;
      helper[i] = i;
    }
  }

  // construct planar subdivision and extract faces
  struct HalfEdge {
    int to;
    int rev;
    ld angle;
    bool used;
  };
  vector<vector<HalfEdge>> adj(n);

  set<pair<int,int>> all_edges;
  for (int i = 0; i < n; i++) {
    int u = i, v = (i + 1) % n;
    if (u > v) swap(u, v);
    all_edges.insert({u, v});
  }
  for (auto const &d : diagonals) {
    all_edges.insert(d);
  }

  for (auto const &e : all_edges) {
    int u = e.first, v = e.second;
    ld a_uv = atan2l((ld)(p[v].y - p[u].y), (ld)(p[v].x - p[u].x));
    ld a_vu = atan2l((ld)(p[u].y - p[v].y), (ld)(p[u].x - p[v].x));
    adj[u].push_back({v, -1, a_uv, false});
    adj[v].push_back({u, -1, a_vu, false});
  }

  for (int i = 0; i < n; i++) {
    sort(adj[i].begin(), adj[i].end(), [](HalfEdge const &a, HalfEdge const &b) {
      return a.angle < b.angle;
    });
  }

  unordered_map<pair<int,int>, int, PairHash> edge_pos;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < (int)adj[i].size(); j++) {
      edge_pos[{i, adj[i][j].to}] = j;
    }
  }
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < (int)adj[i].size(); j++) {
      adj[i][j].rev = edge_pos[{adj[i][j].to, i}];
    }
  }

  // triangulate each y-monotone polygon using the monotone reflex chain
  auto triangulate_monotone = [&](vector<int> const &face) {
    int m = face.size();
    if (m < 3) return;
    if (m == 3) {
      add_tri(face[0], face[1], face[2]);
      return;
    }

    int top_idx = 0, bot_idx = 0;
    for (int i = 1; i < m; i++) {
      if (pts[face[i]].ys > pts[face[top_idx]].ys) top_idx = i;
      if (pts[face[i]].ys < pts[face[bot_idx]].ys) bot_idx = i;
    }

    vector<int> chain(m, -1);
    for (int i = (top_idx + 1) % m; i != bot_idx; i = (i + 1) % m) {
      chain[i] = 0; // left chain
    }
    for (int i = (bot_idx + 1) % m; i != top_idx; i = (i + 1) % m) {
      chain[i] = 1; // right chain
    }

    vector<int> U(m);
    iota(U.begin(), U.end(), 0);
    sort(U.begin(), U.end(), [&](int a, int b) {
      return pts[face[a]].ys > pts[face[b]].ys;
    });

    auto vert = [&](int k) { return face[U[k]]; };

    vector<int> st;
    st.push_back(0);
    st.push_back(1);

    for (int j = 2; j < m - 1; j++) {
      int curr_face_idx = U[j];
      int top_face_idx = U[st.back()];

      if (chain[curr_face_idx] != chain[top_face_idx]) {
        for (int k = 0; k < (int)st.size() - 1; k++) {
          add_tri(vert(j), vert(st[k]), vert(st[k + 1]));
        }
        int last = st.back();
        st.clear();
        st.push_back(last);
        st.push_back(j);
      } else {
        int last = st.back();
        st.pop_back();
        while (!st.empty()) {
          int prev = st.back();
          vec2 v1 = p[vert(last)] - p[vert(prev)];
          vec2 v2 = p[vert(j)] - p[vert(last)];
          ll cp = v1.x * v2.y - v1.y * v2.x;

          bool ok = (chain[curr_face_idx] == 0) ? (cp > 0) : (cp < 0);
          if (ok) {
            add_tri(vert(j), vert(last), vert(prev));
            last = prev;
            st.pop_back();
          } else {
            break;
          }
        }
        st.push_back(last);
        st.push_back(j);
      }
    }

    for (int k = 0; k < (int)st.size() - 1; k++) {
      add_tri(vert(m - 1), vert(st[k]), vert(st[k + 1]));
    }
  };

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < (int)adj[i].size(); j++) {
      if (!adj[i][j].used) {
        vector<int> face;
        int cur_u = i, cur_e = j;
        while (!adj[cur_u][cur_e].used) {
          adj[cur_u][cur_e].used = true;
          face.push_back(cur_u);
          int nxt_u = adj[cur_u][cur_e].to;
          int rev_e = adj[cur_u][cur_e].rev;
          int deg = adj[nxt_u].size();
          int nxt_e = (rev_e - 1 + deg) % deg;
          cur_u = nxt_u;
          cur_e = nxt_e;
        }

        ld area = 0;
        int m = face.size();
        for (int k = 0; k < m; k++) {
          int l = (k + 1) % m;
          area += (ld)p[face[k]].x * p[face[l]].y - (ld)p[face[k]].y * p[face[l]].x;
        }
        if (area > 1e-7L) {
          triangulate_monotone(face);
        }
      }
    }
  }

  return res;
}

int main(int argc,const char **argv){
  ios::sync_with_stdio(false);
  cin.tie(0);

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

  vector<tri> t=triangulate_overkill(s);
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
