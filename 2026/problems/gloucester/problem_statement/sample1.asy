// File: gloucester_double.asy
// Illustration for ICPC Problem G: Gloucester Double
// Compilation:
//   asy -f pdf gloucester_double.asy
//   asy -f png -render 4 gloucester_double.asy

settings.outformat = "pdf";
settings.render = 0;

import graph;

size(20cm, 0);

// -------------------------------------------------------------
// Styling & Color Palette (Double Gloucester Cheese theme)
// -------------------------------------------------------------
pen cheeseCol   = rgb(0.99, 0.73, 0.25);          // Golden-orange cheese fill
pen cheeseCrust = rgb(0.80, 0.40, 0.05) + 1.2bp;  // Cheese rind / border
pen holeCol     = rgb(0.90, 0.60, 0.16);          // Decorative cheese eye holes
pen ghostFill   = rgb(0.99, 0.85, 0.55) + opacity(0.32);
pen ghostCrust  = rgb(0.85, 0.55, 0.20) + opacity(0.55) + dashed + 0.8bp;

pen hullPen     = rgb(0.12, 0.47, 0.71) + dashed + 1.1bp; // Convex hull boundary
pen arcPen      = rgb(0.84, 0.18, 0.15) + dashed + 0.9bp; // Trajectory arcs
pen groundPen   = rgb(0.20, 0.20, 0.20) + 1.4bp;
pen hatchPen    = rgb(0.55, 0.55, 0.55) + 0.6bp;
pen dimPen      = rgb(0.35, 0.35, 0.35) + 0.7bp;
pen pivotPen    = rgb(0.80, 0.10, 0.10) + 2.0bp;

// Base polygon vertices (Sample 1)
pair v0 = (0, 0);
pair v1 = (0, 3);
pair v2 = (1, 1); // Reflex notch
pair v3 = (3, 0);

path cheeseShape = v0 -- v1 -- v2 -- v3 -- cycle;

// Helper to draw the cheese polygon and cheese holes
void drawCheese(transform t, pen fPen, pen bPen, bool drawHoles=true) {
  fill(t * cheeseShape, fPen);
  draw(t * cheeseShape, bPen);
  if (drawHoles) {
    pair[] holes = {(0.5, 1.55), (1.75, 0.35), (0.4, 0.6)};
    real[] rads  = {0.17, 0.13, 0.11};
    for (int i = 0; i < holes.length; ++i) {
      path h = circle(t * holes[i], rads[i]);
      fill(h, holeCol);
      draw(h, bPen + 0.3bp);
    }
  }
}
/*
// -------------------------------------------------------------
// PANEL 1 (TOP): Polygon Cross-Section & Convex Hull Analysis
// -------------------------------------------------------------
pair pA = (0, 6.0); // Coordinate origin for Panel 1

// Coordinate grid & axes for Panel 1
draw(shift(pA) * ((-0.8, 0) -- (4.2, 0)), groundPen, Arrow(HookHead, size=4));
draw(shift(pA) * ((0, -0.6) -- (0, 3.8)), groundPen, Arrow(HookHead, size=4));
label("$x$", shift(pA) * (4.2, 0), E);
label("$y$", shift(pA) * (0, 3.8), N);

for (int x = 1; x <= 3; ++x) {
  draw(shift(pA) * ((x, -0.1) -- (x, 0.1)), groundPen);
  label(string(x), shift(pA) * (x, -0.25), S, fontsize(8pt));
}
for (int y = 1; y <= 3; ++y) {
  draw(shift(pA) * ((-0.1, y) -- (0.1, y)), groundPen);
  label(string(y), shift(pA) * (-0.25, y), W, fontsize(8pt));
}

// Draw base cheese & convex hull bridge
drawCheese(shift(pA), cheeseCol, cheeseCrust, true);
draw(shift(pA) * (v1 -- v3), hullPen); // Convex hull edge skipping v2

// Vertex dots & labels
dot(shift(pA) * v0, black + 4.5bp);
label("$V_0(0,0)$", shift(pA) * v0, SW, fontsize(9pt));

dot(shift(pA) * v1, black + 4.5bp);
label("$V_1(0,3)$", shift(pA) * v1, NW, fontsize(9pt));

dot(shift(pA) * v2, rgb(0.8, 0.1, 0.1) + 5.0bp);
label("$V_2(1,1)$", shift(pA) * v2, NE, fontsize(9pt));

// Highlight initial pivot V3 (Lowest y, max x tie-breaker)
dot(shift(pA) * v3, pivotPen + 3.0bp);
draw(shift(pA) * circle(v3, 0.22), pivotPen);
label("$V_3(3,0)$", shift(pA) * v3, SE, fontsize(9pt));

// Edge length annotations on Panel 1
label("$\ell = 3$", shift(pA) * (-0.35, 1.5), fontsize(8.5pt));
label("$\ell = 3$", shift(pA) * (1.5, -0.4), fontsize(8.5pt));
label("$\ell = 3\sqrt{2} \approx 4.24$", shift(pA) * (1.8, 2.2), NE, rgb(0.12, 0.47, 0.71) + fontsize(8.5pt));

// Annotation callouts for Panel 1 (pen placed before Arrow)
draw(shift(pA) * ((2.3, 1.2) -- (v2 + (0.15, 0.05))), dimPen, Arrow(size=4));
//label("\textbf{Reflex Notch:} inside convex hull; never contacts ground.", 
//      shift(pA) * (2.4, 1.2), E, fontsize(8pt));

draw(shift(pA) * ((4.2, 0.8) -- (v3 + (0.2, 0.1))), dimPen, Arrow(size=4));
//label("\textbf{Initial Pivot:} lowest $y=0$, max $x=3$ (tie-break).", 
//      shift(pA) * (4.3, 0.8), E, fontsize(8pt));

//label("\textbf{Input Polygon \& Convex Hull Bridge}", shift(pA) * (0, 4.2), E, fontsize(11pt));
*/
// -------------------------------------------------------------
// PANEL 2 (BOTTOM): Rolling Timeline & Trajectory along Track
// -------------------------------------------------------------
real xMin = -1.2;
real xMax = 12.0;

// Ground line & diagonal hatching
draw((xMin, 0) -- (xMax, 0), groundPen);
for (real x = xMin; x <= xMax; x += 0.35) {
  draw((x, 0) -- (x - 0.22, -0.32), hatchPen);
}

// 1. Initial Resting Position (State 0)
transform t0 = identity;
drawCheese(t0, cheeseCol, cheeseCrust, true);
dot(v3, pivotPen + 3bp);
draw(circle(v3, 0.2), pivotPen);
//label("Pivot $P_1$", v3, S, fontsize(8.5pt));

// Trajectory Arc of V1 around P1: radius 3*sqrt(2), angle 135 -> 0 deg
real R1 = 3 * sqrt(2);
path arcV1 = reverse(arc(v3, R1, 0, 135));
draw(arcV1, arcPen, Arrow(HookHead, size=5.5));
//label("Arc of $V_1$ ($135^\circ$ rot)", arcV1, NE, fontsize(8pt));

// Mid-air Ghost Cheese during Tumble 1
transform tGhost1 = rotate(-65, v3);
drawCheese(tGhost1, ghostFill, ghostCrust, false);

// 2. Landing of V1 (State 1)
transform tLand1 = rotate(-135, v3);
drawCheese(tLand1, cheeseCol, cheeseCrust, true);
pair p1_v1 = tLand1 * v1; // landing point: (3 + 3*sqrt(2), 0) ≈ (7.2426, 0)
dot(p1_v1, pivotPen + 3bp);
draw(circle(p1_v1, 0.2), pivotPen);
//label("Pivot $P_2$", p1_v1, S, fontsize(8.5pt));

// Trajectory Arc of V0 around P2: radius 3, angle 135 -> 0 deg
path arcV0 = reverse(arc(p1_v1, 3, 0, 135));
draw(arcV0, arcPen, Arrow(HookHead, size=5.5));
//label("Arc of $V_0$ ($135^\circ$ rot)", arcV0, NE, fontsize(8pt));

// Mid-air Ghost Cheese during Tumble 2
transform tGhost2 = rotate(-65, p1_v1) * tLand1;
drawCheese(tGhost2, ghostFill, ghostCrust, false);

// 3. Landing of V0 (Full Revolution Point)
transform tLand2 = rotate(-135, p1_v1) * tLand1;
drawCheese(tLand2, ghostFill, ghostCrust, false);
pair p2_v0 = tLand2 * v0; // (6 + 3*sqrt(2), 0) ≈ (10.2426, 0)
dot(p2_v0, black + 4bp);

// -------------------------------------------------------------
// Surface Markers, Dimension Bars & Final Finish Line
// -------------------------------------------------------------
// Stop point m = 10m
real mStop = 10.0;
draw((mStop, -0.6) -- (mStop, 3.6), rgb(0.85, 0.1, 0.1) + 1.2bp + dashed);
//label("\textbf{Finish: } $m = 10\text{ m}$", (mStop, 3.8), N, rgb(0.85, 0.1, 0.1) + fontsize(9pt));

// Dimension lines along the surface
real barY = -0.75;
draw((0, barY) -- (3, barY), dimPen, Arrows(size=3.5));
//label("$3\text{ m}$", (1.5, barY - 0.22), fontsize(8pt));

draw((3, barY) -- (p1_v1.x, barY), dimPen, Arrows(size=3.5));
//label("$3\sqrt{2}\approx 4.24\text{ m}$", ((3 + p1_v1.x)/2, barY - 0.22), fontsize(8pt));

draw((p1_v1.x, barY) -- (p2_v0.x, barY), dimPen, Arrows(size=3.5));
//label("$3\text{ m}$", ((p1_v1.x + p2_v0.x)/2, barY - 0.22), fontsize(8pt));

// Full perimeter & revolutions formula box
//real fullY = -1.5;
//draw((0, fullY) -- (p2_v0.x, fullY), rgb(0.12, 0.47, 0.71) + 1bp, Arrows(size=4));
//label("\textbf{Full Revolution Distance } $P = 6 + 3\sqrt{2} \approx 10.2426\text{ m}$",
//      (p2_v0.x / 2, fullY - 0.3), rgb(0.12, 0.47, 0.71) + fontsize(9pt));

//label(box("\parbox{7.2cm}{\centering \textbf{Calculation Summary}\\[2pt]
//      $\text{Hull Perimeter } P = 3 + 3\sqrt{2} + 3 = 10.2426407\text{ m}$\\[2pt]
//      $\text{Revolutions} = \frac{m}{P} = \frac{10}{6 + 3\sqrt{2}} \approx \mathbf{0.9763107}$}"),
//      (6.0, 4.3), fontsize(9pt));
