#include <bits/stdc++.h>
using namespace std;

struct Stripe{
  char direction=0;
  int value=0;
  char colour=0;
};

// Assumption (WLOG): every row was painted, and we know the colours.
vector<Stripe> solve(vector<string> const &s,vector<char> colours){
  int const n=s.size(), m=s[0].size();

  // Find columns with evidence of paint.
  vector<char> paint(m);
  for (int i=0; i<n; i++)
    for (int j=0; j<m; j++)
      if (s[i][j]!=colours[i]){
        if (paint[j] and paint[j]!=s[i][j]){
          // Tartan paint scenario.
          return {}; 
        }
        paint[j]=s[i][j];
      }

  // Find and resolve dependencies.
  vector<vector<int>> edge(n+m);
  vector<int> deps(n+m);

  for (int i=0; i<n; i++)
    for (int j=0; j<m; j++)
      if (paint[j] and paint[j]!=colours[i]){
        // Resolve the conflict.
        if (s[i][j]==paint[j]){
          // row < col
          edge[i].push_back(n+j);
          ++deps[n+j];
        }
        else if (s[i][j]==colours[i]){
          // col < row
          edge[n+j].push_back(i);
          ++deps[i];
        }
        else{
          // aliens
          return {};
        }
      }

  queue<int> todo;
  for (int i=0; i<n+m; i++)
    if (not deps[i])
      todo.push(i);

  vector<Stripe> res;
  while (not todo.empty()){
    int i=todo.front(); todo.pop();
    if (i<n){
      res.push_back({'y',i,colours[i]});
    }else if (paint[i-n]){
      res.push_back({'x',i-n,paint[i-n]});
    }

    for (int j: edge[i]){
      if (not --deps[j]){
        todo.push(j);
      }
    }
  }

  for (int i=n+m; i--;)
    if (deps[i])
      return {};

  return res;
}

// Assumption (WLOG): every row was painted.
// Corollary: Not every column was painted.
vector<Stripe> solve(vector<string> const &s){
  int const n=s.size(), m=s[0].size();
  vector<Stripe> res;

  set<string> visited;

  for (int j=0; j<m; j++){
    // Try column j as our "pure" sample.
    vector<char> colours(n);
    for (int i=0; i<n; i++){
      colours[i]=s[i][j];
    }

    if (visited.insert(string(colours.begin(),colours.end())).second){
      auto candidate=solve(s,colours);
      if (res.empty() or not candidate.empty() and candidate.size()<res.size()){
        res=move(candidate);
      }
    }
  }
  return res;
}

int main(){
  int n,m; cin>>n>>m;
  vector<string> v(n); for (auto &i: v) cin>>i;
  vector<string> w(m); for (int j=0; j<m; j++) for (auto &i: v) w[j]+=i[j];

  vector<Stripe> sol1=solve(v);
  vector<Stripe> sol2=solve(w);

  if (sol1.empty() and sol2.empty()){
    cout<<"impossible"<<endl;
    return 0;
  }
  if (sol1.empty() or (not sol2.empty() and sol2.size()<sol1.size())){
    sol1=move(sol2);
    for (auto &i: sol1) i.direction=('x'^'y'^i.direction); // highly optimized
  }
  cout<<sol1.size()<<endl;
  for (auto &i: sol1){
    cout<<i.direction<<'='<<i.value+1<<' '<<i.colour<<endl;
  }
}
