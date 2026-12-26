size(1000);
defaultpen(1);
bbox(white, Fill);

int n = stdin;
int h = stdin;

int minX = 0;
int maxX = 0;

for (int i = 0; i < n; ++i) {
//  string l = stdin;
//  string[] ll = l.split();
//  int x = ll[0];
//  int y = ll[1];
//  string colour = ll[2];
//  int value = ll[3];
  int x = stdin;
  int y = stdin;
  string colour = stdin;

  if (i == 0) {
    minX = x;
    maxX = x;
  }
  minX = min(minX, x);
  maxX = max(maxX, x);

  pen cg = lightgreen;
  if (find(colour, 'red') != -1) {
    cg = red;
  }
  if (find(colour, 'green') != -1) {
    cg = green;
  }
  fill(circle((x, y), 5), cg);
  label("(" + string(x) + ", " + string(y) + ") " + colour, (x + 10, y + 8));
}

draw((minX,100)--(maxX,100),p=defaultpen+0.5);

shipout(bbox(xmargin=10, white, Fill));
