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

  int n,k;
  if (not (data>>n) or not (data>>k)){
    cout<<"Unable to read n and k from input"<<endl;
    return JUDGE_ERROR;
  }

  // Original input.
  vector<string> orig(n);
  for (int i=0; i<n; i++){
    if (not (data>>orig[i])){
      cout<<"Unable to read word "<<i+1<<" of input"<<endl;
      return JUDGE_ERROR;
    }
  }
  set<char> orig_chars;
  for (auto const &i: orig)
    for (auto const &j: i)
      orig_chars.insert(j);

  // Jury answer.
  vector<string> jury_answer(n);
  int jury_error=0;
  for (int i=0; i<n; i++){
    if (not (jury>>jury_answer[i])){
      cout<<"Unable to read word "<<i+1<<" of jury answer"<<endl;
      return JUDGE_ERROR;
    }
    if (jury_answer[i].size()!=orig[i].size()){
      cout<<"Jury word "<<i+i<<" is the wrong length"<<endl;
      return JUDGE_ERROR;
    }
    for (int j=0; j<jury_answer[i].size(); j++){
      if (jury_answer[i][j]<'a' or 'z'<jury_answer[i][j]){
        cout<<"Jury answer has an invalid character '"<<jury_answer[i][j]<<"'"<<endl;
        return JUDGE_ERROR;
      }
      jury_error+=(jury_answer[i][j]!=orig[i][j]);
    }
  }
  set<char> jury_chars;
  for (auto const &i: jury_answer)
    for (auto const &j: i)
      jury_chars.insert(j);
  if (jury_chars.size()>k){
    cout<<"Jury used "<<jury_chars.size()<<" chars, more than "<<k<<endl;
    return JUDGE_ERROR;
  }

  // Team answer.
  vector<string> team_answer(n);
  int team_error=0;
  for (int i=0; i<n; i++){
    if (not (team>>team_answer[i])){
      cout<<"Unable to read word "<<i+1<<" of team answer"<<endl;
      return WRONG_ANSWER;
    }
    if (team_answer[i].size()!=orig[i].size()){
      cout<<"Team word "<<i+i<<" is the wrong length"<<endl;
      return WRONG_ANSWER;
    }
    for (int j=0; j<team_answer[i].size(); j++){
      if (team_answer[i][j]<'a' or 'z'<team_answer[i][j]){
        cout<<"Team answer has an invalid character '"<<team_answer[i][j]<<"'"<<endl;
        return WRONG_ANSWER;
      }
      team_error+=(team_answer[i][j]!=orig[i][j]);
    }
  }
  set<char> team_chars;
  for (auto const &i: team_answer)
    for (auto const &j: i)
      team_chars.insert(j);
  if (team_chars.size()>k){
    cout<<"Team used "<<team_chars.size()<<" chars, more than "<<k<<endl;
    return WRONG_ANSWER;
  }

  // Compare the results.
  if (team_error<jury_error){
    cout<<"Team answer error="<<team_error
        <<"  is better than jury error="<<jury_error<<endl;
    return JUDGE_ERROR;
  }
  else if (team_error>jury_error){
    cout<<"Team answer error="<<team_error
        <<"  is worse than jury error="<<jury_error<<endl;
    return WRONG_ANSWER;
  }
  else{
    return CORRECT;
  }
}
