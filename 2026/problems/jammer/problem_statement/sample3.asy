settings.outformat = "pdf";
size(25cm, 0);
defaultpen(fontsize(10pt));

// --- Color Palette ---
pen deckColor     = rgb(0.93, 0.94, 0.96);
pen waterColor    = rgb(0.80, 0.92, 0.97);
pen poolBorderPen = rgb(0.35, 0.62, 0.82) + 2pt;
pen floorLinePen  = rgb(0.62, 0.82, 0.91) + 2.5pt;
pen circuitPen    = rgb(0.66, 0.84, 0.92) + 1.2pt;

// --- 1. Pool Structure & Deck ---
path poolBorder = (0.2, 0.1) -- (33.8, 0.1) {right}.. (34.0, 0.3) -- (34.0, 10.7)
                  {up}.. (33.8, 10.9) -- (0.2, 10.9) {left}.. (0.0, 10.7)
                  -- (0.0, 0.3) {down}.. cycle;
// fill(poolBorder, deckColor);

// Basin water & walls
fill((1.0, 0.5) -- (33.0, 0.5) -- (33.0, 10.4) -- (1.0, 10.4) -- cycle, waterColor);
draw((1.0, 0.5) -- (33.0, 0.5) -- (33.0, 10.4) -- (1.0, 10.4) -- cycle, poolBorderPen);

// --- 2. Directional Floor Markers (Anticlockwise Circuit) ---
void drawChevron(pair pos, real angle, pen p) {
    path chv = (-0.26, 0.18) -- (0.04, 0) -- (-0.26, -0.18);
    draw(shift(pos) * rotate(angle) * chv, p + 1.4pt);
}

real[] laneCenters = {8.75, 5.45, 2.15};

for (real yc : laneCenters) {
    // Center divider on pool floor
    draw((2.5, yc) -- (31.5, yc), floorLinePen + dashed);

    // Wall touchpads (left) & Starting blocks (right)
    filldraw((0.96, yc - 1.0) -- (1.04, yc - 1.0) -- (1.04, yc + 1.0) -- (0.96, yc + 1.0) -- cycle,
             rgb(0.98, 0.82, 0.25), gray(0.3) + 0.5pt);
    filldraw((33.15, yc - 0.45) -- (33.75, yc - 0.45) -- (33.75, yc + 0.45) -- (33.15, yc + 0.45) -- cycle,
             rgb(0.25, 0.50, 0.75), gray(0.2) + 0.6pt);
    fill((33.20, yc - 0.38) -- (33.65, yc - 0.38) -- (33.65, yc + 0.38) -- (33.20, yc + 0.38) -- cycle,
         rgb(0.88, 0.92, 0.96));

    /*
    // Anticlockwise loop track (hug right: top goes left, bottom goes right)
    real yt = yc + 0.75;
    real yb = yc - 0.75;
    path circuit = (3.5, yb) -- (30.5, yb) {right}.. (31.7, yc) ..{left} (30.5, yt)
                   -- (3.5, yt) {left}.. (2.3, yc) ..{right} cycle;
    draw(circuit, circuitPen + dashed);

    // Subtle directional chevrons along the loop
    drawChevron((6.0, yt),  180, circuitPen);
    drawChevron((18.0, yt), 180, circuitPen);
    drawChevron((28.0, yt), 180, circuitPen);
    drawChevron((2.3, yc),  -90, circuitPen); // turnaround left

    drawChevron((6.0, yb),    0, circuitPen);
    drawChevron((18.0, yb),   0, circuitPen);
    drawChevron((28.0, yb),   0, circuitPen);
    drawChevron((31.7, yc),  90, circuitPen); // turnaround right
    */
}

// --- 3. Lane Dividers (Buoy Ropes) ---
void drawLaneRope(real y, real xStart, real xEnd) {
    draw((xStart, y) -- (xEnd, y), gray(0.4) + 1.2pt);
    real step = 0.42;
    int count = floor((xEnd - xStart) / step);
    for (int i = 0; i <= count; ++i) {
        real cx = xStart + (i + 0.5) * step;
        if (cx > xEnd - 0.15) break;
        pen floatColor = (cx < xStart + 2.2 || cx > xEnd - 2.2) ?
                         rgb(0.92, 0.28, 0.28) :
                         ((i % 2 == 0) ? white : rgb(0.22, 0.55, 0.85));
        filldraw(shift(cx, y) * scale(0.16, 0.08) * unitcircle, floatColor, gray(0.2) + 0.4pt);
    }
}

drawLaneRope(7.10, 1.05, 32.95);
drawLaneRope(3.80, 1.05, 32.95);

// --- 4. Swimmer Function (Supports Left & Right Directions) ---
// dir = -1: swimming LEFT (facing -x)
// dir = +1: swimming RIGHT (facing +x)
void drawSwimmer(pair pos, real dir, string speedStr, pen suitColor, pen capColor) {
    pen skinColor  = rgb(0.98, 0.82, 0.72);
    pen outlinePen = gray(0.2) + 0.6pt;

    // Wake ripples behind feet
    real wx = pos.x - 0.90 * dir;
    draw(arc((wx, pos.y), 0.35, dir < 0 ? -45 : 135, dir < 0 ? 45 : 225), white + 1.3pt);
    fill(circle((pos.x - 1.30 * dir, pos.y + 0.18), 0.05), white);
    fill(circle((pos.x - 1.45 * dir, pos.y - 0.12), 0.04), white);

    // Kicking feet
    filldraw(shift(pos.x - 0.72 * dir, pos.y + 0.14) * scale(0.18, 0.10) * unitcircle, skinColor, outlinePen);
    filldraw(shift(pos.x - 0.75 * dir, pos.y - 0.12) * scale(0.18, 0.10) * unitcircle, skinColor, outlinePen);

    // Arms reaching forward
    filldraw((pos.x + 0.15 * dir, pos.y + 0.26) -- (pos.x + 0.75 * dir, pos.y + 0.32)
             .. (pos.x + 0.88 * dir, pos.y + 0.26) .. (pos.x + 0.75 * dir, pos.y + 0.18)
             -- (pos.x + 0.15 * dir, pos.y + 0.12) -- cycle, skinColor, outlinePen);
    filldraw((pos.x + 0.15 * dir, pos.y - 0.12) -- (pos.x + 0.65 * dir, pos.y - 0.24)
             .. (pos.x + 0.76 * dir, pos.y - 0.30) .. (pos.x + 0.65 * dir, pos.y - 0.36)
             -- (pos.x + 0.15 * dir, pos.y - 0.24) -- cycle, skinColor, outlinePen);

    // Torso / Swimsuit
    path torso = (pos.x - 0.25 * dir, pos.y - 0.35) -- (pos.x + 0.25 * dir, pos.y - 0.35)
                 .. (pos.x + 0.55 * dir, pos.y) .. (pos.x + 0.25 * dir, pos.y + 0.35)
                 -- (pos.x - 0.25 * dir, pos.y + 0.35)
                 .. (pos.x - 0.55 * dir, pos.y) .. cycle;
    filldraw(torso, suitColor, outlinePen);

    // Head with swim cap
    pair headPos = (pos.x + 0.56 * dir, pos.y);
    filldraw(circle(headPos, 0.28), capColor, outlinePen);

    // Goggles
    pair goggleL = headPos + (0.16 * dir, 0.09);
    pair goggleR = headPos + (0.16 * dir, -0.09);
    filldraw(shift(goggleL) * scale(0.08, 0.06) * unitcircle, rgb(0.12, 0.18, 0.25), black + 0.5pt);
    filldraw(shift(goggleR) * scale(0.08, 0.06) * unitcircle, rgb(0.12, 0.18, 0.25), black + 0.5pt);
    fill(circle(goggleL + (0.02 * dir, 0.02), 0.02), white);
    fill(circle(goggleR + (0.02 * dir, 0.02), 0.02), white);
    draw((goggleL.x - 0.02 * dir, goggleL.y) -- (headPos.x - 0.15 * dir, headPos.y + 0.22), black + 0.7pt);
    draw((goggleR.x - 0.02 * dir, goggleR.y) -- (headPos.x - 0.15 * dir, headPos.y - 0.22), black + 0.7pt);
    draw((goggleL.x, goggleL.y - 0.04) -- (goggleR.x, goggleR.y + 0.04), black + 0.7pt);

    // Bow wave in front of head
    if (dir < 0) {
        draw(arc(headPos, 0.38, 130, 230), white + 1.2pt);
    } else {
        draw(arc(headPos, 0.38, -50, 50), white + 1.2pt);
    }

    // Speed badge on back
    path badge = (pos.x - 0.18, pos.y - 0.18) -- (pos.x + 0.18, pos.y - 0.18)
                 .. (pos.x + 0.34, pos.y) .. (pos.x + 0.18, pos.y + 0.18)
                 -- (pos.x - 0.18, pos.y + 0.18)
                 .. (pos.x - 0.34, pos.y) .. cycle;
    filldraw(badge, white, gray(0.5) + 0.5pt);
    label("{\tiny " + speedStr + "}", pos, black);
}

// --- 5. Bunched-Up Swimmers (Traffic Jam Behind Slowest) ---

// Lane 1 (Coral): Speeds {30, 34, 44}
// Track: Top half (y = 8.75 + 0.75 = 9.50), swimming LEFT (dir = -1)
// Slowest (30) leads at x = 9.0; 34 and 44 are tightly stacked behind
pen suit1 = rgb(0.92, 0.42, 0.35);
pen cap1  = rgb(0.98, 0.58, 0.42);
drawSwimmer((9.00,  laneCenters[0] + 0.75), -1, "30", suit1, cap1); // Slowest leader
drawSwimmer((11.05, laneCenters[0] + 0.75), -1, "34", suit1, cap1);
drawSwimmer((13.10, laneCenters[0] + 0.75), -1, "44", suit1, cap1);

// Lane 2 (Teal): Speeds {123, 127, 150}
// Track: Bottom half (y = 5.45 - 0.75 = 4.70), swimming RIGHT (dir = +1)
// Slowest (123) leads at x = 24.5; 127 and 150 are tightly stacked behind
pen suit2 = rgb(0.18, 0.65, 0.55);
pen cap2  = rgb(0.32, 0.78, 0.65);
drawSwimmer((24.50, laneCenters[1] - 0.75), +1, "123", suit2, cap2); // Slowest leader
drawSwimmer((22.45, laneCenters[1] - 0.75), +1, "127", suit2, cap2);
drawSwimmer((20.40, laneCenters[1] - 0.75), +1, "150", suit2, cap2);

// Lane 3 (Royal Blue): Speeds {161, 168, 183, 193}
// Track: Top half (y = 2.15 + 0.75 = 2.90), swimming LEFT (dir = -1)
// Slowest (161) leads at x = 14.0; 168, 183, and 193 form a 4-person jam
pen suit3 = rgb(0.24, 0.38, 0.82);
pen cap3  = rgb(0.42, 0.58, 0.95);
drawSwimmer((14.00, laneCenters[2] + 0.75), -1, "161", suit3, cap3); // Slowest leader
drawSwimmer((16.05, laneCenters[2] + 0.75), -1, "168", suit3, cap3);
drawSwimmer((18.10, laneCenters[2] + 0.75), -1, "183", suit3, cap3);
drawSwimmer((20.15, laneCenters[2] + 0.75), -1, "193", suit3, cap3);

