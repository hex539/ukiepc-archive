#include <stdio.h>

int main(int argc, char *argv[]) {
    int i;
    for (i = 1; i < argc; ++i) {
        if (i % 3 != 1) fputs(" ", stdout);
        fputs(argv[i], stdout);
        if (i % 3 == 0) fputs("\n", stdout);
    }
    return 0;
}
