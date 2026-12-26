#include <stdio.h>
#include <string.h>

char s[1000001];
char *sp = s;
int n;
size_t length;

int main(int argc, char **argv) {
  scanf("%s %d", &s, &n);
  length = strlen(s);

  while (n --> 0) {
    int x,y; scanf("%d %d", &x, &y);
    sp += x;
    length = y - x;
  }

  sp[length] = 0;
  puts(sp);
}
