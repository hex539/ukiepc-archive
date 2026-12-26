#include <iostream>
#include <vector>
#include <tuple>
#include <utility>
#include <algorithm>
#include <random>
#include <set>
#include <map>
#include <numeric>
#include <queue>
#include <cmath>
#include <cassert>
using namespace std;

int main(int argc, char** argv){
    if(argc < 5){
        cerr << "Usage: " << argv[0] << " SEED K R CLOSE\n";
        return 1;
    }
    long long SEED = stoll(argv[1]);
    int K = stoi(argv[2]);
    int R = stoi(argv[3]);
    int CLOSE = stoi(argv[4]);
    if(CLOSE < 1) CLOSE = 1;

    mt19937_64 rng(SEED);
    auto rnd = [&](int lo,int hi){ uniform_int_distribution<int> d(lo,hi); return d(rng); };

    int TMAX = 12;
    int WMAX = 1000;

    cout << R << "\n";
    for(int i=1;i<=R;i++) cout << rnd(1, TMAX) << (i==R?'\n':' ');

    cout << K << "\n";
    for(int i=1;i<=K;i++) cout << CLOSE << (i==K?'\n':' ');

    vector<tuple<int,int,int>> E;
    set<pair<int,int>> used;
    auto add = [&](int a,int b,int w){
        if(a>b) swap(a,b);
        if(a==b) return;
        if(used.count({a,b})) return;
        used.insert({a,b});
        E.emplace_back(a,b,w);
    };

    for(int v=2; v<=K; ++v){
        int u = rnd(1, v-1);
        add(u, v, rnd(1, WMAX));
    }
    int extras = max(0, K/3);
    while(extras--){
        int a = rnd(1,K), b = rnd(1,K);
        if(a==b) continue;
        add(a,b, rnd(1, WMAX));
    }

    cout << E.size() << "\n";
    for(auto &e: E){
        int a,b,w; tie(a,b,w)=e;
        cout << a << " " << b << " " << w << "\n";
    }
    return 0;
}
