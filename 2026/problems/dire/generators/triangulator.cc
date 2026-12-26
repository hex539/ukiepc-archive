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
  int n,a,b; cin>>n>>a>>b; --a,--b;
  vector<vec2> s(n); for (auto &i: s) cin>>i.x>>i.y;
 
  int canary; if ((cin>>canary)){
    cerr<<"file already has a trianglation. Aborting."<<endl;
    return 1;
  }

  vector<tri> t=triangulate(s);
  assert(t.size()==n-2);

  // Print triangles, shuffled.
  srand(n+15);
  random_shuffle(t.begin(),t.end());
  for (int i=0; i<t.size(); i++){
    assert((s[t[i].c]-s[t[i].b])*(s[t[i].b]-s[t[i].a])>0);
    cout<<t[i].a+1<<" "<<t[i].b+1<<" "<<t[i].c+1<<endl;
  }
}
