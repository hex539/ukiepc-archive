#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int i;
    if (strcmp(argv[1], "NO") == 0) {
        fputs("NO\n", stdout);
    } else {
        fputs("YES\n", stdout);
        for (i = 2; i < 8; ++i) {
            if (i & 1) fputs(" ", stdout);
            fputs(argv[i], stdout);
            if (i & 1) fputs("\n", stdout);
        }
    }
    return 0;
}
