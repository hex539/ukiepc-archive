#include <bits/stdc++.h>
using namespace std;

enum validation:int{
  CORRECT = 42,
  WRONG_ANSWER = 43,
  JUDGE_ERROR = 1,
};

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

  map<string,int> found_jury;
  map<string,int> found_team;

  int n; data>>n;
  for (int i=0; i<n; i++){
    if (team.eof()){
      cout<<"Team reached EOF too early"<<endl;
      return WRONG_ANSWER;
    }
    if (jury.eof()){
      cout<<"Jury reached EOF too early"<<endl;
      return JUDGE_ERROR;
    }

    string from_team; team>>from_team; transform(from_team.begin(),from_team.end(),from_team.begin(),::tolower);
    string from_jury; jury>>from_jury; transform(from_jury.begin(),from_jury.end(),from_jury.begin(),::tolower);

    if (not found_team.count(from_team)) found_team[from_team]=i;
    if (not found_jury.count(from_jury)) found_jury[from_jury]=i;

    if (found_team[from_team]!=found_jury[from_jury]){
      cout<<"Team and jury lines "<<i+1<<" do not agree:"<<endl;//<<from_team<<" "<<from_jury<<endl;
      if (found_jury[from_jury]==i){
        cout<<"Team lines "<<found_team[from_team]+1<<" and "<<i+1<<" match but jury made a new name"<<endl;
      } else if (found_team[from_team]==i){
        cout<<"Team made a new name but jury lines "<<found_jury[from_jury]+1<<" and "<<i+1<<" match"<<endl;
      } else{
        cout<<"Team lines "<<found_team[from_team]+1<<" and "<<i+1<<" match but jury lines "<<found_jury[from_jury]+1<<" and "<<i+1<<" match"<<endl;
      }
      return WRONG_ANSWER;
    }
  }

  return CORRECT;
}
