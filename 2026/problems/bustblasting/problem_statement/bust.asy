settings.outformat = "pdf";

unitsize(1cm);

// Dimensions of the whole canvas
real width = 30;
real height = 18.5;

// Define colors and pens
pen outlinePen = black + linewidth(1.5);
pen gridPen = gray(0.8) + linewidth(0.4);
pen subGridPen = gray(0.9) + linewidth(0.2);
pen arrowPen = black + linewidth(1);

// Draw the grid background for all three panels
void drawGrid(real xmin, real xmax, real ymin, real ymax) {
    for(real x=xmin; x<=xmax; x+=0.5) {
        draw((x, ymin)--(x, ymax), subGridPen);
    }
    for(real y=ymin; y<=ymax; y+=0.5) {
        draw((xmin, y)--(xmax, y), subGridPen);
    }
    for(real x=xmin; x<=xmax; x+=1) {
        draw((x, ymin)--(x, ymax), gridPen);
    }
    for(real y=ymin; y<=ymax; y+=1) {
        draw((xmin, y)--(xmax, y), gridPen);
    }
}

pair panel1 = (0, 0);
pair panel2 = (15, 0);
pair panel3 = (30, 0);

drawGrid(panel1.x, panel1.x+10, 0, 18); // Panel 1 (Front View) Grid
drawGrid(panel2.x, panel2.x+10, 0, 18); // Panel 2 (Side View) Grid
drawGrid(panel3.x, panel3.x+10, 0, 18); // Panel 3 (Top View) Grid

// Draw Panel borders
draw(shift(panel1) * ((0,0)--(10,0)--(10,18)--(0,18)--cycle), black+1.5);
draw(shift(panel2) * ((0,0)--(10,0)--(10,18)--(0,18)--cycle), black+1.5);
draw(shift(panel3) * ((0,0)--(10,0)--(10,18)--(0,18)--cycle), black+1.5);

// FRONT VIEW OUTLINE
path frontOutline = (3, 2)
    -- (3, 1) -- (7, 1) -- (7, 2)
    -- (6.5, 2) -- (6.5, 2.5) -- (6, 2.5) -- (6, 3.5) -- (6.5, 3.5) -- (6.5, 4)
    -- (8, 4) -- (8, 4.5) -- (8.5, 4.5) -- (8.5, 5) -- (9, 5) -- (9, 7)
    -- (8.5, 7) -- (8.5, 8) -- (8, 8) -- (8, 9) -- (7, 9) -- (7, 9.5)
    -- (6.5, 9.5) -- (6.5, 11) -- (7, 11) -- (7, 11.5) -- (7.5, 11.5) -- (7.5, 13)
    -- (8, 13) -- (8, 15) -- (7.5, 15) -- (7.5, 16) -- (7, 16) -- (7, 16.5)
    -- (6, 16.5) -- (6, 17) -- (4, 17) -- (4, 16.5) -- (3, 16.5) -- (3, 16)
    -- (2.5, 16) -- (2.5, 15) -- (2, 15) -- (2, 13) -- (2.5, 13) -- (2.5, 11.5)
    -- (3, 11.5) -- (3, 11) -- (3.5, 11) -- (3.5, 9.5) -- (3, 9.5) -- (3, 9)
    -- (2, 9) -- (2, 8) -- (1.5, 8) -- (1.5, 7) -- (1, 7) -- (1, 5)
    -- (1.5, 5) -- (1.5, 4.5) -- (2, 4.5) -- (2, 4) -- (3.5, 4) -- (3.5, 3.5)
    -- (4, 3.5) -- (4, 2.5) -- (3.5, 2.5) -- (3.5, 2) -- cycle;

draw(shift(panel1) * frontOutline, outlinePen);

// SIDE VIEW OUTLINE
path sideOutline = (3, 2)
    -- (3, 1) -- (7, 1) -- (7, 2)
    -- (6.5, 2) -- (6.5, 2.5) -- (6, 2.5) -- (6, 3.5) -- (6.5, 3.5) -- (6.5, 4)
    -- (8, 4) -- (8, 4.5) -- (8.5, 4.5) -- (8.5, 6) -- (8, 6) -- (8, 7.5)
    -- (7.5, 7.5) -- (7.5, 8) -- (7, 8) -- (7, 9.5) -- (7.5, 9.5) -- (7.5, 10.5)
    -- (8, 10.5) -- (8, 11) -- (8, 11.5) -- (8.5, 11.5) -- (8.5, 12) -- (8, 12)
    -- (8, 12.5) -- (9, 12.5) -- (9, 13.5) -- (8, 13.5) -- (8, 14.5) -- (8.5, 14.5)
    -- (8.5, 15) -- (8, 15) -- (8, 15.5) -- (7.5, 15.5) -- (7.5, 16) -- (7, 16)
    -- (7, 16.5) -- (6.5, 16.5) -- (6.5, 17) -- (4.5, 17) -- (4.5, 16.5) -- (3.5, 16.5)
    -- (3.5, 16) -- (3, 16) -- (3, 14.5) -- (2.5, 14.5) -- (2.5, 13) -- (3, 13)
    -- (3, 11.5) -- (3.5, 11.5) -- (3.5, 10) -- (3, 10) -- (3, 9.5) -- (2.5, 9.5)
    -- (2.5, 8) -- (2, 8) -- (2, 7) -- (1.5, 7) -- (1.5, 5) -- (2, 5)
    -- (2, 4.5) -- (3, 4.5) -- (3, 4) -- (3.5, 4) -- (3.5, 3.5) -- (4, 3.5)
    -- (4, 2.5) -- (3.5, 2.5) -- (3.5, 2) -- cycle;

draw(shift(panel2) * sideOutline, outlinePen);

// TOP VIEW OUTLINES
// Outer Shoulder Outline
path topShoulders = (1, 8)
    -- (1, 10) -- (2, 10) -- (2, 11) -- (3, 11) -- (3, 12) -- (4, 12)
    -- (4, 13) -- (6, 13) -- (6, 12) -- (7, 12) -- (7, 11) -- (8, 11)
    -- (8, 10) -- (9, 10) -- (9, 8) -- (8, 8) -- (8, 7) -- (7, 7)
    -- (7, 6) -- (6, 6) -- (6, 5) -- (4, 5) -- (4, 6) -- (3, 6)
    -- (3, 7) -- (2, 7) -- (2, 8) -- cycle;
draw(shift(panel3) * topShoulders, outlinePen);

/*
// Head Outline (inside the shoulders)
path topHead = (3, 8)
    -- (3, 10) -- (4, 10) -- (4, 11) -- (6, 11) -- (6, 10) -- (7, 10)
    -- (7, 8) -- (6, 8) -- (6, 7.5) -- (5.5, 7.5) -- (5.5, 7)
    -- (4.5, 7) -- (4.5, 7.5) -- (4, 7.5) -- (4, 8) -- cycle;
draw(shift(panel3) * topHead, outlinePen);
*/

// Labels
/*
label("\textbf{\textsf{FRONT VIEW}}", panel1 + (5, 0.6));
label("\textbf{\textsf{SIDE VIEW}}", panel2 + (5, 0.6));
label("\textbf{\textsf{TOP VIEW}}", panel3 + (5, 0.6));
*/
