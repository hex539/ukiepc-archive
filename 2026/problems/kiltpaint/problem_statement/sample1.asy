settings.outformat = "pdf";
size(12cm, 8cm);

int n = 4; // Rows
int m = 6; // Columns

// Base canvas background and faint grid dividers
pen bgFill      = rgb(0.93, 0.94, 0.96);          // Neutral canvas background
pen gridLinePen = rgb(0.80, 0.83, 0.88) + 0.8bp + dashed; // Faint cell dividers
pen borderPen   = rgb(0.15, 0.15, 0.18) + 0.6bp; // Crisp stroke edge outline

// Vivid saturated color palette
pen colorA = rgb(0.98, 0.72, 0.04); // 'a': Vivid Amber Gold
pen colorB = rgb(0.92, 0.22, 0.12); // 'b': Vivid Crimson Red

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

// Chronological brush sequence for Sample 1:
// 1-4: Four horizontal strokes of 'a' across rows 1, 2, 3, 4
drawHorizontalStroke(1, colorA);
drawHorizontalStroke(2, colorA);
drawHorizontalStroke(3, colorA);
drawHorizontalStroke(4, colorA);

// 5: Vertical stroke of 'b' down column 5 (layers over 'a', leaving 'a' margins visible)
drawVerticalStroke(5, colorB);

// Outer canvas frame
draw(box((0, 0), (m, n)), rgb(0.10, 0.12, 0.16) + 2bp);

