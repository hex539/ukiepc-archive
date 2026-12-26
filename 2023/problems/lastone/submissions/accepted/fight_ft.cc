#include <bits/stdc++.h>
using namespace std;

int timeToDestroy(int h, int d, int t) {
    if (h % d == 0) {
        return (h / d - 1) * t;
    } else {
       return (h / d) * t;
    }
}

int main() {
    int h1, d1, t1; 
    cin >> h1 >> d1 >> t1;

    int h2, d2, t2;
    cin >> h2 >> d2 >> t2;

    int td12 = timeToDestroy(h2, d1, t1);
    int td21 = timeToDestroy(h1, d2, t2);

    if (td12 == td21) {
        cout << "draw" << endl;
    } else if (td12 < td21) {
        cout << "player one" << endl;
    } else {
        cout << "player two" << endl;
    }
}
