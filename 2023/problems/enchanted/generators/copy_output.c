#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int n = strlen(argv[1]);
    printf("%d\n%s\n", n, argv[1]);
    return 0;
}
