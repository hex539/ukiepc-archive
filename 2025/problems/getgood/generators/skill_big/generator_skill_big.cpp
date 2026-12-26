#include "testlib.h"
#include <iostream>

using namespace std;

int t=10000;

int main(int argc, char *argv[]) {
    registerGen(argc, argv, 1);
    cout << t << endl;
    for (int i = 0; i < t; i++) {
        int n=rnd.next(1,100000000);
        int a=rnd.next(1,100000000);
        int b=rnd.next(1,a);
        int x=rnd.next(1,100000000);
        int y=rnd.next(1,100000000);
        cout << n << " " << a << " " << b << " " << x << " " << y << endl;
    }
}
