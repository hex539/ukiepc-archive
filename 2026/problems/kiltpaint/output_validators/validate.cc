#include <bits/stdc++.h>
using namespace std;

enum validation:int{
  CORRECT = 42,
  WRONG_ANSWER = 43,
  JUDGE_ERROR = 1,
};

enum answer:int{
  INVALID = -1,
  IMPOSSIBLE = -2,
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

  int n,m;
  if (not (data>>n>>m)){
    cout<<"Unable to read input"<<endl;
    return JUDGE_ERROR;
  }
  vector<string> expected(n);
  for (auto &i: expected){
    if (not (data>>i) or i.size()!=m){
      cout<<"Unable to read lines of input"<<endl;
      return JUDGE_ERROR;
    }
  }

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

  // Now check the team's numeric answer.
  int team_score;
  istringstream tss(team_answer);
  if (not (tss>>team_score)){
    cout<<"Unable to read team answer as integer"<<endl;
    return WRONG_ANSWER;
  }
  int jury_score;
  istringstream jss(jury_answer);
  if (not (jss>>jury_score)){
    if (jury_answer!="impossible"){
      cout<<"Unable to read jury answer as integer"<<endl;
      return JUDGE_ERROR;
    }
    jury_score=INT_MAX;
  }
  if (team_score>jury_score){
    cout<<"Team score is worse than jury score"<<endl;
    return WRONG_ANSWER;
  }

  // Team must generate the same set of letters as the input.
  // Record the last time and colour rows and columns were painted.
  map<string,pair<int,char>> strokes;
  for (int i=0; i<team_score; i++){
    string stroke;
    string colour;
    if (not (team>>stroke>>colour)
        or (stroke[0]!='x' and stroke[0]!='y')
        or (colour.size()!=1 or colour[0]<'a' or colour[0]>'z')){
      cout<<"Team answer line "<<(i+1)<<" invalid"<<endl;
      return WRONG_ANSWER;
    }
    strokes[stroke]={i,colour[0]};
  }

  // Verify the expected result from the team's final strokes.
  for (int i=0; i<n; i++){
    for (int j=0; j<m; j++){
      stringstream rst; rst<<"y="<<(i+1);
      stringstream cst; cst<<"x="<<(j+1);
      pair<int,char> best=max(strokes[rst.str()],strokes[cst.str()]);
      if (best.second=='\0'){
        cout<<"Team answer did not paint (r="<<i+1<<",c="<<j+1<<")"<<endl;
        return WRONG_ANSWER;
      }
      else if (best.second!=expected[i][j]){
        cout<<"Team painted (r="<<i+1<<",c="<<j+1<<") with '"<<best.second<<"'"<<endl;
        return WRONG_ANSWER;
      }
    }
  }

  // Verified team answer was valid. But was it optimal?
  if (team_score<jury_score){
    cout<<"Team answer is valid and jury answer was worse"<<endl;
    return JUDGE_ERROR;
  }
  else if (team_score>jury_score){
    cout<<"Team answer is valid but jury answer was better"<<endl;
    if (team_score>strokes.size()){
      cout<<"Team over-painted "<<team_score-strokes.size()<<" times"<<endl;
    }
    return WRONG_ANSWER;
  }
  else{
    return CORRECT;
  }
}
