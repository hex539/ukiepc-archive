#include <bits/stdc++.h>
using namespace std;

struct Swimmer{
  int id;
  int velocity;
  int gap;
  int position;
  int group;
};

int main(){
  cout.precision(10);

  int n,k; cin>>n>>k;
  vector<Swimmer> s(n);

  // Rank by speed
  for (int i=0; i<n; i++) cin>>s[i].velocity, s[i].id=i;
  sort(s.begin(),s.end(),[](Swimmer a,Swimmer b){return a.velocity<b.velocity;});

  // Rank by the "opportunity cost" of trailing vs. leading a group
  // (ignoring that the opportunity cost is affected by who leads the group)
  for (int i=0; i<n; i++) s[i].position=i;
  for (int i=1; i<n; i++) s[i].gap=s[i].velocity-s[i-1].velocity;
  sort(s.begin(),s.end(),[](Swimmer a,Swimmer b){return a.gap<b.gap or a.gap==b.gap and a.id>b.id;});

  // Let the K-1 most-afflicted swimmers lead groups.
  for (int i=0; i<n; i++) s[i].group=(i+k>n);

  // Assign group numbers.
  sort(s.begin(),s.end(),[](Swimmer a,Swimmer b){return a.position<b.position;});
  for (int i=1; i<n; i++) s[i].group+=s[i-1].group;

  // Calculate the group-limited velocity of each swimmer.
  int64_t total_speed=0;
  for (int i=1; i<n; i++) if (s[i].group==s[i-1].group) s[i].velocity=s[i-1].velocity;
  for (int i=0; i<n; i++) total_speed+=s[i].velocity;
  cout<<((double)total_speed)/n<<endl;

  // Reorder the swimmers back to input order for printing.
  sort(s.begin(),s.end(),[](Swimmer a,Swimmer b){return a.id<b.id;});
  for (int i=0; i<n; i++) cout<<s[i].group+1<<(i+1==n?'\n':' ');
}
