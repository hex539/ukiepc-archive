#include <bits/stdc++.h>
using namespace std;

int main(){
  string s; cin>>s; s="("+s+")";
  int const n=s.size();

  vector<int> capacity(n);
  vector<int> edge(n);

  stack<int> up;
  for (int i=0; i<s.size(); i++)
    if (s[i]=='('){
      up.push(i);
    }
    else if (s[i]==')'){
      int x=up.top();
      edge[x]=i+1;
      up.pop();
      if (not up.empty()){
        capacity[up.top()]+=capacity[x];
      }
    }
    else{
      capacity[up.top()]++;
    }
  assert(capacity[0]>0);

  // Input must be divisible by three.
  if (capacity[0]%3==0){
    vector<pair<string::iterator,string::iterator>> minions,maxions;
    for (int i=0; i<n; i++){
      if (capacity[i]==capacity[0]*1/3){
        minions.emplace_back(s.begin()+i,s.begin()+edge[i]);
      }else if (capacity[i]==capacity[0]*2/3){
        maxions.emplace_back(s.begin()+i,s.begin()+edge[i]);
      }
    }

    // for (auto i: maxions) cerr<<" max: "<<string(i.first,i.second)<<endl;
    // for (auto i: minions) cerr<<" min: "<<string(i.first,i.second)<<endl;

    if (minions.size()>=2 and minions[0].second<=minions.back().first){
      cout<<string(s.begin()+1,minions[0].first)
          <<"[1]"
          <<string(minions[0].second,minions.back().first)
          <<"[2]"
          <<string(minions.back().second,s.end()-1)
          <<endl;
      cout<<"[1] "<<string(minions[0].first+1,minions[0].second-1)<<endl;
      cout<<"[2] "<<string(minions.back().first+1,minions.back().second-1)<<endl;
      return 0;
    }
    for (int i=0,j=0; i<maxions.size(); i++){
      while (j<minions.size() and minions[j].first<=maxions[i].first) ++j;
      if (j<minions.size() and minions[j].second<=maxions[i].second){
        cout<<string(s.begin()+1,maxions[i].first)
            <<"[1]"
            <<string(maxions[i].second+1,s.end()-1)
            <<endl;
        cout<<"[1] "<<string(maxions[i].first+1,minions[j].first)
            <<"[2]"
            <<string(minions[j].second+1,maxions[i].second)
            <<endl;
        cout<<"[2] "<<string(minions[j].first+1,minions[j].second-1)<<endl;
        return 0;
      }
    }
  }
  cout<<"impossible"<<endl;
  return 0;
}
