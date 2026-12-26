#include <bits/stdc++.h>
using namespace std;
typedef long double ld;

enum validation:int{
  CORRECT = 42,
  WRONG_ANSWER = 43,
  JUDGE_ERROR = 1,
};

int main(int argc, char** argv) {
	ifstream data(argv[1]);
	ifstream jury(argv[2]);
  istream &team=cin;
  cout.precision(8);

  if (argc==4){
    freopen((string(argv[3]) + "/feedback.txt").c_str(), "w", stdout);
  } else if (argc!=3){
    cerr<<"usage: "<<argv[0]<<" data.in jury.ans (./feedback) < team.ans"<<endl;
    return 1;
  }

  int n,lanes;
  if (not (data>>n>>lanes)){
    cout<<"Unable to read input"<<endl;
    return JUDGE_ERROR;
  }
  vector<ld> orig_speeds(n);
  for (auto &i: orig_speeds){
    if (not (data>>i)){
      cout<<"Unable to read all speeds from input"<<endl;
      return JUDGE_ERROR;
    }
  }

  ld jury_speed;
  if (not (jury>>jury_speed)){
    cout<<"Unable to read jury answer"<<endl;
    return JUDGE_ERROR;
  }
  
  ld team_speed;
  if (not (team>>team_speed)){
    cout<<"Unable to read team answer"<<endl;
    return WRONG_ANSWER;
  }

  // Check team cost is at least equal or better than the jury cost.
  if (team_speed < min(jury_speed*(1-1e-6L), jury_speed-1e-6L)){
    cout<<"Team speed is lower than jury speed"<<endl;
    return WRONG_ANSWER;
  }

  // Validate that the team's answer matches the claim.
  vector<int> team_assignments(n);
  vector<ld> lane_speeds(lanes,1e90L);
  for (int i=0; i<n; i++){
    if (not (team>>team_assignments[i])){
      cout<<"Team did not output enough numbers"<<endl;
      return WRONG_ANSWER;
    }
    if (team_assignments[i]<1 or team_assignments[i]>lanes){
      cout<<"Team output invalid lane: "<<team_assignments[i]<<endl;
      return WRONG_ANSWER;
    }
    team_assignments[i]--;
    lane_speeds[team_assignments[i]]=min(lane_speeds[team_assignments[i]],orig_speeds[i]);
  }
  ld team_actual_speed=0.L;
  for (int i=0; i<n; i++){
    team_actual_speed+=lane_speeds[team_assignments[i]];
  }
  team_actual_speed/=n;

  // Check team actual cost is at least equal or better than the jury cost.
  if (team_actual_speed < min(jury_speed*(1-1e-6L), jury_speed-1e-6L)){
    cout<<"Team computed speed ("<<team_actual_speed<<") is lower than jury speed"<<endl;
    return WRONG_ANSWER;
  }
  else if (team_actual_speed > max(jury_speed*(1+1e-6L), jury_speed+1e-6L)){
    cout<<"Team computed speed ("<<team_actual_speed<<") is higher than jury speed ("<<jury_speed<<")"<<endl;
    return JUDGE_ERROR;
  }else{
    return CORRECT;
  }
}
