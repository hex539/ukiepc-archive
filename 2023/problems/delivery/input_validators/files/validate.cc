#include <cstdint>
#include "testlib.h"
 
using namespace std;
 
int MAX_N = 1000000;
int MAX = 1000000;
 
int main(int argc, char* argv[])
{
    registerValidation(argc, argv);
    int n = inf.readInt(1, MAX_N, "n");
    ensure(n % 3 == 0);
    inf.readEoln();
 
    for (int i = 0; i < n; i++) {
        if (i != 0) {
            inf.readSpace();
        }
        int a = inf.readInt(1, MAX, "a_i");
    }
 
    inf.readEoln();
    inf.readEof();

    return 42;
}
