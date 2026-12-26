defaultpen(1.8);
bbox(white, Fill);

int mex = stdin;
int mey = stdin;
int yux = stdin;
int yuy = stdin;

filldraw(shift(mex, mey) * scale(2) * unitcircle, fillpen=green);
filldraw(shift(yux, yuy) * scale(2) * unitcircle, fillpen=palered);

int n = stdin;
for (int i = 0; i < n; ++i) {
  int v = stdin;
  int h = stdin;
  path a;
  for (int j = 0; j < v; ++j) {
    int px = stdin;
    int py = stdin;
    a = a -- (px, py);
  }
  draw(a -- cycle, gray);
}

shipout(bbox(xmargin=2, white, Fill));
