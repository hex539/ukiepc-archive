#include <bits/stdc++.h>
using namespace std;

enum validation:int{
  CORRECT = 42,
  WRONG_ANSWER = 43,
  JUDGE_ERROR = 1,
};

string translate(string s,string crib){
  for (int i=s.size(); i--;){
    s[i]=crib[s[i]-'a'];
  }
  return s;
}

int main(int argc, char** argv) {
	ifstream data(argv[1]);
	ifstream jury(argv[2]);
  istream &team=cin;

  if (argc==4){
    freopen((string(argv[3]) + "/feedback.txt").c_str(), "w", stdout);
  } else if (argc!=3){
    cerr<<"usage: "<<argv[0]<<" data.in jury.ans (./feedback) < team.ans"<<endl;
    return 1;
  }

  string full_input;
  int n;
  if (not (data>>full_input)){
    cout<<"Unable to read input"<<endl;
    return JUDGE_ERROR;
  }
  n=(full_input.size()-2)/3;
  string x=full_input.substr(0,n);
  string y=full_input.substr(n+1,n);
  string z=full_input.substr(n*2+2,n);

  string jury_answer;
  if (not (jury>>jury_answer)){
    cout<<"Unable to read jury answer"<<endl;
    return JUDGE_ERROR;
  }
  
  string team_answer;
  if (not (team>>team_answer)){
    cout<<"Unable to read team answer"<<endl;
    return WRONG_ANSWER;
  }

  // First of all check the case in which team thinks the task is impossible
  if (team_answer=="impossible"){
    if (jury_answer=="impossible"){
      return CORRECT;
    }else{
      cout<<"Team says IMPOSSIBLE but jury has an answer"<<endl;
      return WRONG_ANSWER;
    }
  }

  // Team answer must be 5 distinct digits (not a multiset).
  {
    set<char> used;
    if (team_answer.size()!=5){
      cout<<"Team output wrong number of digits"<<endl;
      return WRONG_ANSWER;
    }
    for (auto i: team_answer){
      if (i<'0' or i>'9'){
        cout<<"Team output malformed answer"<<endl;
        return WRONG_ANSWER;
      }
      if (not used.insert(i).second){
        cout<<"Team output duplicate digits"<<endl;
        return WRONG_ANSWER;
      }
    }
  }

  x=translate(x,team_answer);
  y=translate(y,team_answer);
  z=translate(z,team_answer);
  cerr<<x<<" "<<y<<" "<<z<<endl;

  // Now check the team's answer.
  bool carry=false;
  string z2;
  for (int i=n; i--;){
    int val=(carry?1:0)+(x[i]-'0')+(y[i]-'0');
    z2+='0'+(val%10);
    carry=(val/10);
  }
  if (carry) z2+='1';
  reverse(z2.begin(),z2.end());
 
  if (z!=z2){
    cout<<"Team answer does not match input"<<endl
        <<"   expected z = "<<z<<endl
        <<" calculated z ="<<(carry?"":" ")<<z2<<endl
        <<"      given x = "<<x<<endl
        <<"        and y = "<<y<<endl;
    return WRONG_ANSWER;
  }
  else{
    return CORRECT;
  }
}
