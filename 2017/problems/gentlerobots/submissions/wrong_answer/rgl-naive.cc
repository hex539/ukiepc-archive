#include <bits/stdc++.h>
using namespace std;

struct vec3{
  int x,y,z;

  bool operator==(vec3 const &a)const{return x==a.x and y==a.y and z==a.z;}
  bool operator!=(vec3 const &a)const{return x!=a.x or y!=a.y or z!=a.z;}
  vec3 operator-(vec3 const &a)const{return {x-a.x,y-a.y,z-a.z};}
  int man()const{return abs(x)+abs(y)+abs(z);}

  void move_towards(vec3 const &a){
    if (a.x!=x) x+=(a.x>x?1:-1); else
    if (a.y!=y) y+=(a.y>y?1:-1); else
    if (a.z!=z) z+=(a.z>z?1:-1);
  }

  friend ostream& operator<<(ostream& s, vec3 const &v){
    return s<<"("<<v.x<<" "<<v.y<<" "<<v.z<<")";
  }
};

int main(){
  vec3 a,b,a2,b2;
  cin>>a.x>>a.y>>a.z>>a2.x>>a2.y>>a2.z;
  cin>>b.x>>b.y>>b.z>>b2.x>>b2.y>>b2.z;

  cout<<a<<" "<<b<<endl;
  while (a!=a2 or b!=b2){
    if ((a-b).man()>2){
      a.move_towards(a2);
      b.move_towards(b2);
    }else{
      a.move_towards(a2);
      b.move_towards(b2);
    }

    cout<<a<<" "<<b<<endl;
  }
}
