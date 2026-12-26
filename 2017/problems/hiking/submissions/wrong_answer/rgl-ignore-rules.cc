#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Person{
  int min_dist;
  int max_dist;
  int pos;
};

// Optimistic solution for the best case: just move everybody to the end
// and assume all the rules are just pesky red tape we can ignore.

int main(){
  ll max_distance; cin>>max_distance;

  int m; cin>>m;
  vector<ll> v(m); for (auto &i: v) cin>>i;

  int n; cin>>n;
  vector<Person> p(n); for (auto &i: p) cin>>i.min_dist>>i.pos, --i.pos, i.max_dist=max_distance;

  int printed=0;
  for (int i=n; i--;){
    for (int j=m; j-->p[i].pos;){
      if (printed++) cout<<" ";
      cout<<i+1;
    }
  }
  cout<<endl;
}
