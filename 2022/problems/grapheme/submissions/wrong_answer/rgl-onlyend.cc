#include <bits/stdc++.h>
using namespace std;

int values[26];

template <int N> struct aho{
  aho *good[N]={}, *fail=nullptr;
  int hits=0;

  int64_t value;
  int64_t score;

  aho(int64_t value=0): value(value), score(value) {}

  ~aho(){
    for (int i=N; i--;) delete good[i];
  }

  struct corasick{
    aho *const root;

    corasick(vector<string> const &dict): root(new aho){
      root->fail=root;
      for (int i=dict.size(),j; j=0,i--;)
        for (aho *on=root; j!=dict[i].size() or (++on->hits,false); on=on->good[dict[i][j++]])
          if (not on->good[dict[i][j]]){
            on->good[dict[i][j]]=new aho(on->value+values[dict[i][j]]);
          }
      queue<aho*> bfs;
      queue<int> bft;
      for (bfs.push(root), bft.push(-1); not bfs.empty(); bfs.pop(),bft.pop()){
        auto x=bfs.front();
        auto t=bft.front();

        // Calculate failure node
        while (x->fail!=root   and not x->fail->good[t]) x->fail = x->fail->fail;
        if (x != x->fail and x->fail->good[t] and x->fail->good[t]!=x)
          x->fail = x->fail->good[t];
        x->hits+=x->fail->hits;

        // Put children on the queue
        for (int i=N; i--;)
          if (x->good[i] and not x->good[i]->fail)
            x->good[i]->fail=x->fail,
            bfs.push(x->good[i]),
            bft.push(i);

        // Calculate best game score
        if (x!=x->fail){
          // Move and keep going
          x->score=min(x->score, (x->value-x->fail->value) + x->fail->score);
          // Move and hand over
          x->score=min(x->score, (x->value-x->fail->value) + x->fail->value - x->fail->score);
        }
      }
    }

    ~corasick(){
      delete root;
    }

    aho *find(string const &hay) const{
      aho *x = root;
      for (auto i: hay)
        if (x)
          x=x->good[i];
      return x;
    }

    int count(string const &hay) const{
      int res=0;
      aho const *state=root;
      for (int i=0; i<hay.size(); i++){
        while (state!=root and not state->good[hay[i]]) state=state->fail;
        if (state->good[hay[i]]) state=state->good[hay[i]];
        res+=state->hits;
      }
      return res;
    }
  };
};

int main(){
  string baseword; cin>>baseword; for (auto &i: baseword) i-='a';
  for (auto &i: values) cin>>i;
  int dn; cin>>dn;
  vector<string> dict(dn);
  for (auto &i: dict){
    cin>>i;
    for (auto &j: i) j-='a';
  }
  dict.emplace_back(baseword);

  aho<26>::corasick ac(dict);
  cout<<ac.find(baseword)->score<<endl;
}
