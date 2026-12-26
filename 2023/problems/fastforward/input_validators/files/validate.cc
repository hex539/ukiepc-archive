#include <cstdint>
#include "testlib.h"

using namespace std;

int MAX_N = 1000000;
int MAX_C = 1000000000;
int MAX_D = 1000;

int main(int argc, char* argv[])
{
    registerValidation(argc, argv);

    int n = inf.readInt(1, MAX_N, "n");
    inf.readSpace();
    int C = inf.readInt(1, MAX_C, "C");
    inf.readEoln();

    for (int i = 0; i < n; i++) {
        if (i != 0) {
            inf.readSpace();
        }
        inf.readInt(1, MAX_D, "d_i");
    }

    inf.readEoln();
    inf.readEof();

    return 42;
}
