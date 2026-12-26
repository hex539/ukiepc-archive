#include <bits/stdc++.h>
using namespace std;

int main(){
  int n,k; cin>>n>>k;
  vector<string> s(n);
  for (auto &i: s) cin>>i;

  vector<pair<int,char>> have(26);
  for (int i=26; i--;) have[i].second='a'+i;
  for (auto const &i: s) for (auto const &j: i) have[j-'a'].first++;
  sort(have.rbegin(),have.rend());

  char to[26];
  for (int i=26; i--;) to[have[i].second-'a']=have[min(i,k-1)].second;

  for (int i=0; i<n; i++){
    for (auto &j: s[i]) j=to[j-'a'];
    cout<<s[i]<<(i+1==n?'\n':' ');
  }
}
