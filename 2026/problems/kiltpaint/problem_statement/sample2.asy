settings.outformat = "pdf";
size(10cm);

int n = 4; // Rows
int m = 4; // Columns

// Base canvas background and faint grid dividers
pen bgFill      = rgb(0.93, 0.94, 0.96);          // Neutral canvas background
pen gridLinePen = rgb(0.80, 0.83, 0.88) + 0.8bp + dashed; // Faint cell dividers
pen borderPen   = rgb(0.15, 0.15, 0.18) + 0.6bp; // Crisp stroke edge outline

// Vivid saturated color palette
pen colorL = rgb(0.14, 0.42, 0.94); // 'l': Vivid Royal Blue
pen colorD = rgb(0.06, 0.72, 0.36); // 'd': Vivid Emerald Green
pen colorA = rgb(0.98, 0.72, 0.04); // 'a': Vivid Amber Gold
pen colorB = rgb(0.92, 0.22, 0.12); // 'b': Vivid Crimson Red
pen colorQ = rgb(0.76, 0.12, 0.72); // 'q': Vivid Magenta Purple

// Canvas base board
filldraw(box((0, 0), (m, n)), bgFill, rgb(0.25, 0.25, 0.28) + 1.2bp);

// Faint cell divider guidelines
for (int i = 1; i < m; ++i) {
    draw((i, 0) -- (i, n), gridLinePen);
}
for (int j = 1; j < n; ++j) {
    draw((0, j) -- (m, j), gridLinePen);
}

// Helper: Vertical stroke taking 90% width (5% margin left/right)
void drawVerticalStroke(int c, pen fillPen) {
    real xLeft  = (c - 1) + 0.05;
    real xRight = c - 0.05;
    filldraw(box((xLeft, 0), (xRight, n)), fillPen, borderPen);
}

// Helper: Horizontal stroke taking 90% height (5% margin top/bottom)
void drawHorizontalStroke(int r, pen fillPen) {
    real yBottom = (n - r) + 0.05;
    real yTop    = (n - r + 1) - 0.05;
    filldraw(box((0, yBottom), (m, yTop)), fillPen, borderPen);
}

// Chronological brush sequence for Sample 2:
// Step 1: Vertical col 1 ('l')
drawVerticalStroke(1, colorL);

// Step 2: Horizontal row 2 ('d') -> covers col 1 in row 2, exposing top/bottom margins of 'l'
drawHorizontalStroke(2, colorD);

// Step 3: Vertical col 2 ('a') -> covers row 2 in col 2, exposing left/right margins of 'd'
drawVerticalStroke(2, colorA);

// Step 4: Vertical col 3 ('a') -> covers row 2 in col 3, exposing left/right margins of 'd'
drawVerticalStroke(3, colorA);

// Step 5: Horizontal row 4 ('b') -> covers cols 1-3 in row 4, exposing vertical margins
drawHorizontalStroke(4, colorB);

// Step 6: Vertical col 4 ('q') -> covers row 4 in col 4, exposing left/right margins of 'b'
drawVerticalStroke(4, colorQ);

// Outer canvas frame
draw(box((0, 0), (m, n)), rgb(0.10, 0.12, 0.16) + 2bp);

