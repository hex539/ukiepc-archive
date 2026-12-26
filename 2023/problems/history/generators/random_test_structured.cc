#include <iostream>
#include <random>
#include <algorithm>
#include <set>
#include <vector>

using namespace std;

const int MAX_UDI = 100000000;

int main(int argc, char* argv[]) {
    int n = atoi(argv[1]);
    int m = atoi(argv[2]);
    int seed = atoi(argv[3]);

    std::mt19937 rng(seed);

    std::uniform_int_distribution<int> udi(-MAX_UDI, MAX_UDI);
    std::uniform_int_distribution<int> indices(1, n);

    set<int> local_mins_set;
    vector<int> local_mins;
    for (int i = 0; i < n / 2; ++i) {
        int candidate = udi(rng);
        while (local_mins_set.find(candidate) != local_mins_set.end()) {
            candidate = udi(rng);
        }
        local_mins.push_back(candidate);
        local_mins_set.insert(candidate);
    }    
    sort(local_mins.begin(), local_mins.end());

    vector<int> e;
    for (int i = 0; i < n / 2; ++i) {
        e.push_back(local_mins[i]);
        if (i < n / 2 - 1) {
            e.push_back(MAX_UDI);       
        }
    }
    while (e.size() < n) {
        e.push_back(MAX_UDI);
    }

 
 
    cout << n << endl;
    for (int i = 0; i < n; ++i) {
        cout << e[i];
        if (i < n - 1) {
            cout << " ";
        }
    }
    cout << endl;

    m = 6 * (m / 6);
    cout << m << endl;
    for (int i = 0; i < m / 6; ++i) {
        int s = indices(rng);
        while (s == 1 || s == n) {
            s = indices(rng);
        }
        int f = indices(rng);
        while (f == n || f == 1) {
            f = indices(rng);
        }
        if (s > f) {
            int t = s;
            s = f;
            f = t;
        }
        int d = udi(rng);
        cout << "update " << s << " " << f << " " << d << endl;
        cout << "check " << 1 << " " << s - 1 << endl;
        cout << "check " << f + 1 << " " << n << endl;
        cout << "check " << s << " " << f << endl;
        cout << "check " << 1 << " " << n << endl;
        cout << "update " << s << " " << f << " " << -d << endl;
    }

    return 0;
}

