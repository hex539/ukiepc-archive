#include <bits/stdc++.h>
using namespace std;

static int p[1000000];

int main(){
  int n; assert(cin>>n);
  int reds=0,blacks=0;

  for (int i=0,j; i<n; i++){
    assert(cin>>j>>p[i]); --p[i];
    assert(0<=j and j<=1);
    assert(0<=p[i] and p[i]<n);
    (j? reds: blacks)++;
  }

  assert(reds==blacks);

  for (int i=0; i<n; i++){
    int x=i;
    set<int> visited;
    while (p[x]!=x){
      int y=p[x]; p[x]=x; x=y;
      assert(not visited.count(y));
    }
  }

  exit(42);
}
