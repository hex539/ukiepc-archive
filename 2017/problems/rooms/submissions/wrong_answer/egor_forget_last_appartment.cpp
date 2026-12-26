//Greedy: takes the cheapest building and assings it to the department with the maximal number of students, which can fit into it.
//
//running time O(m*log(n))

//PROBLEM: this solution simulates forgetting last building

#include <bits/stdc++.h>
using namespace std;

typedef pair<size_t, size_t> Student;//number of students, index
typedef tuple<size_t, size_t, size_t> Building;//cost, capacity, index


size_t MAX_M=5000;


int main(){
  size_t n,m; cin>>n>>m;
  

  set<Student> students;
  for (size_t i=0; i<n; i++){
     size_t cnt; cin >> cnt;
     students.insert(make_pair(cnt,i)); 
  }

  vector<Building> buildings(m);
  for (size_t i=0; i<m; i++) 
        get<2>(buildings[i])=i;
  for (auto &b: buildings) cin>>get<1>(b);
  for (auto &b: buildings) cin>>get<0>(b);
  
  if(buildings.size()==MAX_M)  //HERE WE GO
    buildings.pop_back();
    
  sort(buildings.begin(),buildings.end());


  vector<size_t> res(n);
  for (auto &b: buildings){
    if (students.empty())
        break;
    auto it=students.upper_bound(make_pair(get<1>(b),n));//actually (b[1],n-1) would be enough as indices are 0..n-1
    if(it==students.begin())
        continue;
    --it;//take the one before...
    res[it->second]=get<2>(b);
    students.erase(it);
  }
  
  if (students.empty()){
    for (size_t i=0;i<n;i++){
       if(i!=0) 
        cout << " ";
       cout << (res[i]+1);
    }
  }
  else 
    cout<<"impossible"<<endl;
  
  cout<<"\n";
}


