settings.outformat = "pdf";
settings.prc = false;
size(15cm, 0);

// Colors & Pens
pen borderPen = rgb("1A202C") + linewidth(2);
pen defaultFill = rgb("EDF2F7");
pen activeFill = rgb("EBF8FF");
pen arrow1Pen = rgb("E53E3E") + linewidth(2.5);
pen arrow2Pen = rgb("319795") + linewidth(2.5);
pen arrow3Pen = rgb("DD6B20") + linewidth(2.5);
pen textPen = rgb("1A202C");

real w = 2.6;
real gap = 0.4;
real h = 1.6;
string[] labels = {"bounce", "skip", "hop", "jump", "bound"};
bool[] active = {false, true, true, true, false};

// Draw Cells with Drop Shadows
for(int i = 0; i < 5; ++i) {
    real x = i * (w + gap);
    fill(shift(0.08, -0.08)*box((x, 0), (x + w, h)), rgb("CBD5E0"));
    fill(box((x, 0), (x + w, h)), active[i] ? activeFill : defaultFill);
    draw(box((x, 0), (x + w, h)), borderPen);
    
    // Cell Number
    fill(box((x + 0.15, h - 0.45), (x + 0.5, h - 0.15)), rgb("1A202C"));
    label(scale(0.85)*Label(string(i+1)), (x + 0.325, h - 0.3), white);
    
    // Label Text
    label(scale(1.25)*Label(labels[i]), (x + w/2, h/2), textPen + (active[i] ? rgb("2B6CB0") : rgb("718096")));
}

// Arrow paths winding inside the cells
real yMid = h/2;

// Path 1: hop (cell 3, center 7.0) to skip (cell 2, center 4.2)
path p1 = (7.0, yMid + 0.6) .. (5.6, yMid + 0.95) .. (4.6, yMid + 0.6);
draw(p1, arrow1Pen, Arrow(SimpleHead, size=8));

// Path 2: skip (cell 2, center 4.2) back to hop (cell 3, center 7.0)
path p2 = (4.6, yMid - 0.4) .. (5.6, yMid - 0.65) .. (7.0, yMid - 0.4);
draw(p2, arrow2Pen, Arrow(SimpleHead, size=8));

// Path 3: hop (cell 3, center 7.0) to jump (cell 4, center 9.8)
path p3 = (7.6, yMid - 0.4) .. (8.6, yMid - 0.65) .. (10, yMid - 0.4);
draw(p3, arrow3Pen, Arrow(SimpleHead, size=8));
