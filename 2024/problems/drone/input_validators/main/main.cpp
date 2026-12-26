#include "testlib.h"

int main(int argc, char *argv[]) {
    setName("Validator for 'Single Copter'");
    registerValidation(argc, argv);

    int n = inf.readInt(1, 10000, "N");
    inf.readEoln();

    for (int i = 0; i < n; ++i) {
        inf.readDouble(-1.0, +1.0, "p");
        inf.readSpace();
        inf.readDouble(-1.0, +1.0, "r");
        inf.readSpace();
        inf.readDouble(-1.0, +1.0, "y");
        inf.readEoln();
    }

    inf.readEof();
    return 42;
}
