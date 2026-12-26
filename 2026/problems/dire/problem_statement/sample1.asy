settings.outformat = "pdf";
settings.render = 0;

unitsize(1.1cm);
import graph;

// ==========================================
// 1. Color Palette & Pens
// ==========================================
pen landColor     = rgb(0.94, 0.91, 0.84);  // Sandy landmass
pen waterColor    = rgb(0.80, 0.90, 0.98);  // Navigable water channel
pen coastPen      = rgb(0.18, 0.38, 0.60) + 1.8bp;
pen pathPen       = rgb(0.85, 0.15, 0.15) + 2.0bp;
pen gridPen       = rgb(0.84, 0.82, 0.83) + 0.4bp;
pen landBorderPen = rgb(0.70, 0.65, 0.55) + 0.8bp;

// ==========================================
// 2. Geometry & Background Setup
// ==========================================
real xmin = -1.5, xmax = 13.5;
real ymin = -1.0, ymax = 7.0;

// Surrounding land canvas
// path landBBox = (xmin, ymin) -- (xmax, ymin) -- (xmax, ymax) -- (xmin, ymax) -- cycle;
// fill(landBBox, landColor);

// Strait polygon (water)
path strait = (0,0) -- (10,0) -- (10,2) -- (2,2) -- (2,4) -- (10,4) -- (10,6) -- (0,6) -- cycle;
fill(strait, waterColor);

// Faint coordinate grid within the strait
picture gridPic;
for (int x = 0; x <= 10; ++x) {
    draw(gridPic, (x, 0) -- (x, 6), gridPen);
}
for (int y = 0; y <= 6; ++y) {
    draw(gridPic, (0, y) -- (10, y), gridPen);
}
clip(gridPic, strait);
add(gridPic);

// Draw coastline boundary
draw(strait, coastPen);

// ==========================================
// 3. Impassable Landmass Annotation
// ==========================================
// fill((2,2) -- (10,2) -- (10,4) -- (2,4) -- cycle, rgb(0.90, 0.86, 0.78));
// draw((2,2) -- (10,2) -- (10,4) -- (2,4) -- cycle, landBorderPen);

// -- Text labels commented out to avoid giving away details --
// label("\textbf{Impassable Peninsula}", (6, 3.15), p=fontsize(9pt) + rgb(0.40, 0.35, 0.28));
// label("(Blocks Direct Line of Sight)", (6, 2.70), p=fontsize(7.5pt) + rgb(0.52, 0.46, 0.38));

// Channel Labels
// label("Lower Channel", (5.5, 0.65), p=fontsize(8pt) + rgb(0.32, 0.52, 0.72));
// label("Upper Channel", (7.0, 4.60), p=fontsize(8pt) + rgb(0.32, 0.52, 0.72));
// label("Strait", (1.0, 3.0), p=fontsize(8.5pt) + rgb(0.28, 0.48, 0.68));

// ==========================================
// 4. Vertices Definition
// ==========================================
pair v1 = (0,0), v2 = (10,0), v3 = (10,2), v4 = (2,2);
pair v5 = (2,4), v6 = (10,4), v7 = (10,6), v8 = (0,6);

// ==========================================
// 5. Shortest Path & Segments
// ==========================================
// Route segments with direction arrows
draw(v3 -- v4, pathPen, MidArrow(size=7));
draw(v4 -- v5, pathPen, MidArrow(size=7));
draw(v5 -- v7, pathPen, MidArrow(size=7));

// Distance callout labels
// label("$L_1 = 8$", (6.0, 1.70), S, p=fontsize(8.5pt) + rgb(0.75, 0.10, 0.10));
// label("$L_2 = 2$", (1.85, 3.0), W, p=fontsize(8.5pt) + rgb(0.75, 0.10, 0.10));
// label("$L_3 = \sqrt{68} \approx 8.246$", (6.0, 5.35), N, p=fontsize(8.5pt) + rgb(0.75, 0.10, 0.10));

// Path turning point markers
dot(v4, rgb(0.85, 0.15, 0.15) + 4.5bp);
dot(v5, rgb(0.85, 0.15, 0.15) + 4.5bp);
// label("$v_4\,(2,2)$", v4, NE, p=fontsize(8pt));
// label("$v_5\,(2,4)$", v5, SE, p=fontsize(8pt));

// ==========================================
// 6. Polygon Vertices & Boundary Labels
// ==========================================
dot(v1, rgb(0.20, 0.35, 0.55) + 4bp);
dot(v2, rgb(0.20, 0.35, 0.55) + 4bp);
dot(v6, rgb(0.20, 0.35, 0.55) + 4bp);
dot(v8, rgb(0.20, 0.35, 0.55) + 4bp);

// label("$v_1\,(0,0)$", v1, SW, p=fontsize(8pt));
// label("$v_2\,(10,0)$", v2, SE, p=fontsize(8pt));
// label("$v_6\,(10,4)$", v6, E,  p=fontsize(8pt));
// label("$v_8\,(0,6)$", v8, NW, p=fontsize(8pt));

// Start (Docked Flagship) and Finish (Egress)
dot(v3, rgb(0.85, 0.15, 0.15) + 6.5bp);
// label("\textbf{Start: Docked} ($a=3, [10,2]$)", v3, E, p=fontsize(8.5pt) + rgb(0.75, 0.10, 0.10));

dot(v7, rgb(0.10, 0.58, 0.20) + 6.5bp);
// label("\textbf{Egress Point} ($b=7, [10,6]$)", v7, E, p=fontsize(8.5pt) + rgb(0.10, 0.50, 0.20));

// ==========================================
// 7. Bonus: Flagship "Golden Comb" Illustration
// ==========================================
pair boatPos = (8.8, 1.65);

// Boat hull (facing west along escape route)
path hull = shift(boatPos) * ((-0.65, 0.05) -- (-0.40, -0.22) -- (0.40, -0.22) -- (0.55, 0.05) -- cycle);
fill(hull, rgb(0.38, 0.20, 0.10));
draw(hull, rgb(0.22, 0.10, 0.05) + 0.8bp);

// Gold trim line representing "Golden Comb"
draw(shift(boatPos) * ((-0.60, 0.00) -- (0.50, 0.00)), rgb(0.95, 0.78, 0.20) + 1.1bp);

// Mast
pair mastBottom = boatPos + (-0.05, 0.05);
pair mastTop    = boatPos + (-0.05, 0.95);
draw(mastBottom -- mastTop, gray(0.2) + 1.3bp);

// Mainsail (Aft / Right)
path mainSail = (boatPos + (-0.03, 0.12)) -- (boatPos + (-0.03, 0.88)) -- (boatPos + (0.45, 0.20)) -- cycle;
fill(mainSail, rgb(0.98, 0.97, 0.93));
draw(mainSail, gray(0.35) + 0.5bp);

// Jib / Foresail (Forward / Left)
path jibSail = (boatPos + (-0.07, 0.82)) -- (boatPos + (-0.55, 0.12)) -- (boatPos + (-0.07, 0.12)) -- cycle;
fill(jibSail, rgb(0.93, 0.95, 0.98));
draw(jibSail, gray(0.35) + 0.5bp);

// Golden Pennant Flag fluttering at masthead
path pennant = mastTop -- (boatPos + (0.20, 0.90)) -- (boatPos + (-0.05, 0.85)) -- cycle;
fill(pennant, rgb(0.96, 0.75, 0.12));
draw(pennant, rgb(0.70, 0.50, 0.05) + 0.5bp);

// Wake and water ripples
draw(shift(boatPos) * ((-0.75, -0.26) .. (-0.50, -0.29) .. (-0.20, -0.26)), rgb(0.35, 0.60, 0.80) + 0.8bp);
draw(shift(boatPos) * ((0.10, -0.26) .. (0.35, -0.29) .. (0.65, -0.26)), rgb(0.35, 0.60, 0.80) + 0.8bp);

// Ship nameplate label
// label("\textit{Golden Comb}", boatPos + (0, -0.46), p=fontsize(7.5pt) + rgb(0.15, 0.30, 0.50));

// ==========================================
// 8. Legend / Information Box
// ==========================================
// pair legPos = (xmin + 0.2, ymax - 0.2);
// label(
//     "$\mathbf{Sample\ 1:\ Path\ Length} = 8 + 2 + \sqrt{68} \approx \mathbf{18.246211251}$",
//     legPos,
//     SE,
//     p=fontsize(9pt) + rgb(0.10, 0.10, 0.10)
// );
