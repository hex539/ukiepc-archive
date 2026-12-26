import patterns;

add("hatch", crosshatch(1mm));

defaultpen(0.5);
bbox(white, Fill);
size(1024, 0);

path a;
int n = stdin;
for (int i = 0; i < n; ++i) {
  int px = stdin;
  int py = stdin;
  a = a -- (px, py);
}
a = a -- cycle;

path b;
int m = stdin;
for (int i = 0; i < m; ++i) {
  int px = stdin;
  int py = stdin;
  b = b -- (px, py);
}
b = b -- cycle;

real answer=stdin;

filldraw((-2,0) -- (2,0) -- (2,-60) -- (-2,-60) -- cycle, fillpen=brown);
filldraw(scale(10) * b, fillpen=pattern("hatch"));
filldraw(scale(10*answer) * a, fillpen=green);
fill(circle((0, 0), 2), black);

shipout(bbox(xmargin=2, white, Fill));
