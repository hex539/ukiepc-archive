#include <stdio.h>
#include <string.h>

char s[1000001];
char *sp = s;
int n,x,y;

int main(int argc, char **argv) {
  scanf("%s %d", &s, &n);
  y = strlen(s);

  while (n --> 0) {
    scanf("%d %d", &x, &y);
    sp += x;
  }

  sp[y] = 0;
  puts(sp);
}
