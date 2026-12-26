#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int i, j, k, n;
    n = strlen(argv[1]);
    fputs(argv[1], stdout);
    fputs("\n", stdout);
    k = 2;
    for (i = n; i > 0; --i) {
        for (j = 0; j < i; ++j) {
            if (j) fputs(" ", stdout);
            fputs(argv[k++], stdout);
        }
        fputs("\n", stdout);
    }
    return 0;
}
