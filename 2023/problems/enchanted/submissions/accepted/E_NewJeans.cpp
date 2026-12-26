#include <iostream>
#include <vector>
#include <array>
#include <map>
#include <set>
#include <algorithm>
#include <numeric>
#include <cmath>
#include <queue>
#include <set>
#include <utility>

using namespace std;

using vi = vector<int>;
using vvi = vector<vector<int>>;

const int N = 30;
int a[N][N];

bool trial(double p) {
    return abs(rand()) % (1 << 16) < p * (1 << 16);
}
int n;
bool cur_cfg[N];
bool best_cfg[N];
int best_weight = 0;

void dbg() {
    for(int i = 0; i < n; i++){
        cerr << cur_cfg[i];
    }
    cerr << endl;
}

const int ITERS = 1'000'000;

void anneal() {
    int cur_weight = 0;
    for(int i = 0; i < n; i++){
        cur_cfg[i] = trial(0.5);
    }

    for(int i = 0; i < n; i++){
        for(int j = i; j < n; j++){
            if(cur_cfg[i] && cur_cfg[j]) cur_weight += a[i][j];
        }
    }

    double alpha = 0.6;
    for(int i = 0; i < ITERS; i++){
        int choice = abs(rand()) % n;

        int new_weight = cur_weight;
        if(cur_cfg[choice]) {
            for(int j = 0; j < n; j++){
                if(cur_cfg[j]) {
                    new_weight -= a[choice][j];
                }
            }
        } else {
            for(int j = 0; j < n; j++){
                if(cur_cfg[j]) {
                    new_weight += a[choice][j];
                }
            }
            new_weight += a[choice][choice];
        }

        if(new_weight >= cur_weight || trial(alpha)){
            cur_weight = new_weight;
            cur_cfg[choice] ^= 1;
        }

        if(cur_weight > best_weight) {
            best_weight = cur_weight;
            for(int j = 0; j < n; j++){
                best_cfg[j] = cur_cfg[j];
            }
        }

        if(i % 10'000 == 9'999) {
            alpha *= 0.96;
            // dbg();
        }
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    string s;
    cin >> s;

    n = s.size();

    for(int i = 0; i < n; i++){
        for(int j = i; j < n; j++){
            cin >> a[i][j];
            a[j][i] = a[i][j];
        }
    }

    for(int i = 0; i < 10; i++) anneal();

    // cerr << best_weight << endl;

    int num = 0;
    for(int i = 0; i < n; i++){
        if(best_cfg[i]) {
            num++;
        }
    }
    cout << num << endl;
    for(int i = 0; i < n; i++){
        if(best_cfg[i]) {
            cout << s[i];
        }
    }
    cout << endl;
}
