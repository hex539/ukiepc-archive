settings.outformat = "pdf";
size(10cm);

int n = 4;
string[][] lawn = {
    {"r", "r", "r", "d"},
    {"l", "l", "l", "l"},
    {"r", "r", "r", "u"},
    {"u", "l", "l", "l"}
};

// 4 distinct grass roller direction colours
pen grassColor(string d) {
    if (d == "r") return rgb(0.44, 0.78, 0.28); // Right: Spring / Lime Green
    if (d == "l") return rgb(0.14, 0.54, 0.20); // Left:  Deep Forest Green
    if (d == "u") return rgb(0.82, 0.86, 0.35); // Up:    Sunlit Chartreuse
    if (d == "d") return rgb(0.18, 0.60, 0.54); // Down:  Cool Emerald Teal
    return white;
}

// Draw grass grid coloured by roller direction
pen gridPen = rgb(0.15, 0.30, 0.15) + 0.8bp;

for (int r = 0; r < n; ++r) {
    for (int c = 0; c < n; ++c) {
        pair p = (c, n - 1 - r);
        filldraw(box(p, p + (1, 1)), grassColor(lawn[r][c]), gridPen);
    }
}

// Outer border
draw(box((0, 0), (n, n)), rgb(0.10, 0.25, 0.10) + 2bp);

// Trajectory path (Sample 1 sequence)
// Offset slightly on the overlapping segment in row 1 for clean visibility
pair p0 = (3.5, 3.65);        // Start: (r=1, c=4)
pair p1 = (0.5, 3.65);        // 3 left (slight upper offset)
pair p2 = (0.5, 3.35);        // (between offsets)
pair p3 = (3.65, 3.35);        // 3 right (slight lower offset)
pair p4 = (3.65, 0.5);         // 3 down
pair p5 = (0.5, 0.5);         // 3 left
pair p6 = (0.5, 1.5);         // 1 up
pair p7 = (3.35, 1.5);        // 3 right
pair p8 = (3.35, 2.5);        // 1 up
pair p9 = (0.5, 2.5);         // 3 left (End)

guide traj = p0 -- p1 -- p2 -- p3 -- p4 -- p5 -- p6 -- p7 -- p8 -- p9;
pen trajPen = rgb(0.95, 0.25, 0.05) + 0.8bp + dashed;
draw(traj, trajPen);

// Start and End position markers
// Subroutine to draw a left-facing wedge-shaped lawnmower
void drawLawnmower(pair pos=(0,0), real scale=1.0, pen fillpen=red, pen wheelpen=lightgrey, pen handlepen=white, pen linepen=black+1.5pt) {
    // Transform to allow scaling and positioning of the lawnmower
    transform T = shift(pos) * scale(scale) * shift(-1.5, -0.6);

    // 1. Handle Loop (white fill with outline)
    path handle_loop = (2.1, 1.2) -- (3.15, 2.25) .. (3.0, 2.35) .. (2.85, 2.3) -- (1.95, 1.3) -- cycle;
    filldraw(T * handle_loop, handlepen, linepen);

    // 2. Main Wedge-Shaped Chassis
    path chassis = (0.8, 0.45) -- (0.8, 0.9) -- (0.9, 0.9) -- (0.9, 1.25)
                -- (1.3, 1.25) -- (1.3, 0.95) -- (2.0, 1.25) -- (2.5, 0.55)
                -- (2.3, 0.45) -- cycle;
    filldraw(T * chassis, fillpen, linepen);

    // 3. Engine Cap (rounded rectangle on top of the front block)
    path engine_cap = (0.8, 1.25) -- (1.4, 1.25) .. (1.45, 1.3) -- (1.45, 1.45) .. (1.4, 1.5) -- (0.8, 1.5) .. (0.75, 1.45) -- (0.75, 1.3) .. cycle;
    filldraw(T * engine_cap, fillpen, linepen);

    // 4. Handle Joint Circle (covers the handle's bottom attachment point)
    path joint = circle((2.0, 1.25), 0.15);
    filldraw(T * joint, wheelpen, linepen);

    // 5. Wheels
    pen rollerpen = black;
    path front_wheel = circle((0.8, 0.45), 0.35);
    path rear_wheel = circle((2.2, 0.45), 0.35);
    filldraw(T * front_wheel, wheelpen, linepen);
    filldraw(T * rear_wheel, rollerpen, linepen);
}

// --- Example Usage ---
size(200);

drawLawnmower(pos=p0, scale=0.25);
// filldraw(circle(p0, 0.15), rgb(0.15, 0.40, 0.95), white + 1.2bp);
filldraw(circle(p9, 0.15), rgb(0.95, 0.25, 0.05), white + 1.2bp);

// Direction Legend below the grid
real legX = 4.7;
real legY = 3.15;
real boxW = 0.6, boxH = 0.35;
string[] dirs = {"r", "l", "u", "d"};
string[] dirNames = {"Right", "Left", "Up", "Down"};

for (int i = 0; i < 4; ++i) {
    real lx = legX;
    real ly = legY - i * 1.0 + 0.15;
    filldraw(box((lx, ly), (lx + boxW, ly + boxH)), grassColor(dirs[i]), rgb(0.2, 0.2, 0.2) + 0.5bp);
    label(dirNames[i], (lx + boxW / 2, ly - 0.2), fontsize(7.5pt));
}
