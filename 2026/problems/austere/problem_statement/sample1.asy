// ============================================================================
// Problem A: Austere Sign - Reversed Concept
// Original board text "lool lull" neatly repaired with metal plates to "good luck"
// ============================================================================

settings.outformat = "pdf";
settings.render = 0; // High-precision 2D vector graphics
unitsize(1cm);

texpreamble("\usepackage{lmodern}\usepackage{xcolor}");

// ----------------------------------------------------------------------------
// Color Palette & Pens
// ----------------------------------------------------------------------------
// Wood support posts
pen woodBase       = rgb(0.53, 0.36, 0.22);
pen woodShadow     = rgb(0.40, 0.27, 0.16);
pen woodGrain      = rgb(0.46, 0.31, 0.18) + 0.6pt;

// Ground & foliage
pen groundPen      = rgb(0.38, 0.54, 0.24) + 1.6pt;
pen grassPen       = rgb(0.30, 0.55, 0.20) + 1.2pt;

// Signboard plaque
pen signBoard      = rgb(0.95, 0.95, 0.95); // rgb(0.94, 0.92, 0.85);
pen signBorder     = rgb(0.24, 0.16, 0.08) + 2.2pt;
pen signInnerLine  = rgb(0.48, 0.36, 0.22) + 0.8pt;
pen boardShadow    = rgb(0.50, 0.5, 0.5);

// Original painted stencil lettering ("o", "o", "l", "u")
pen baseTextPen    = rgb(0.28, 0.25, 0.21);

// Neat brushed-metal patch plates
pen metalShadow    = rgb(0.65, 0.64, 0.60);
pen metalBase      = rgb(0.86, 0.89, 0.92);
pen metalHighlight = rgb(0.96, 0.98, 1.00) + 0.6pt;
pen metalBorder    = rgb(0.38, 0.42, 0.46) + 0.9pt;
pen metalInnerRim  = rgb(0.76, 0.80, 0.85) + 0.4pt;
pen metalBrushed   = white; // rgb(0.81, 0.84, 0.88) + 0.3pt;

// Engraved / enamel painted letters on metal plates
pen patchTextPen   = rgb(0.08, 0.10, 0.12);

// Screws & hardware
pen screwHeadFill  = rgb(0.92, 0.94, 0.96);
pen screwRim       = rgb(0.32, 0.35, 0.38) + 0.45pt;
pen screwSlot      = rgb(0.20, 0.22, 0.25) + 0.65pt;
pen boltFill       = rgb(0.76, 0.77, 0.79);
pen boltBorder     = rgb(0.32, 0.33, 0.36) + 0.5pt;
pen boltSlot       = rgb(0.22, 0.22, 0.25) + 0.8pt;

// ----------------------------------------------------------------------------
// Geometric Helper Functions
// ----------------------------------------------------------------------------
path roundedbox(pair c, real w, real h, real r) {
    real x0 = c.x - w/2, x1 = c.x + w/2;
    real y0 = c.y - h/2, y1 = c.y + h/2;
    return arc((x1-r, y0+r), r, -90, 0)
        -- arc((x1-r, y1-r), r, 0, 90)
        -- arc((x0+r, y1-r), r, 90, 180)
        -- arc((x0+r, y0+r), r, 180, 270)
        -- cycle;
}

void drawCornerScrew(pair pos, real angle=45) {
    real r = 0.08;
    fill(circle(pos, r), screwHeadFill);
    draw(circle(pos, r), screwRim);
    // Phillips-head drive cross
    pair d1 = (r * 0.75 * cos(radians(angle)), r * 0.75 * sin(radians(angle)));
    pair d2 = (-d1.y, d1.x);
    draw((pos - d1) -- (pos + d1), screwSlot);
    draw((pos - d2) -- (pos + d2), screwSlot);
}

void drawNeatMetalPatch(pair c, real w, real h, real r) {
    path p = roundedbox(c, w, h, r);
    
    // Crisp directional drop shadow
    fill(shift(0.07, -0.07) * p, metalShadow);
    
    // Solid metal plate fill & outer beveled edge
    fill(p, metalBase);
    draw(p, metalBorder);
    
    // Top-left reflective chamfer highlight
    path topEdge = arc((c.x + w/2 - r, c.y + h/2 - r), r, 45, 90)
                -- arc((c.x - w/2 + r, c.y + h/2 - r), r, 90, 180)
                -- arc((c.x - w/2 + r, c.y - h/2 + r), r, 180, 225);
    draw(topEdge, metalHighlight);
    
    // Inner milled border
    draw(roundedbox(c, w - 0.16, h - 0.16, max(0.02, r - 0.04)), metalInnerRim);
    
    // 4 precision countersunk corner screws
    real sx = w/2 - 0.18;
    real sy = h/2 - 0.19;
    drawCornerScrew(c + (-sx,  sy), angle=35);
    drawCornerScrew(c + ( sx,  sy), angle=70);
    drawCornerScrew(c + (-sx, -sy), angle=15);
    drawCornerScrew(c + ( sx, -sy), angle=55);
}

void drawSignBolt(pair pos) {
    real r = 0.13;
    fill(circle(pos, r), boltFill);
    draw(circle(pos, r), boltBorder);
    draw((pos + (-0.08, -0.05)) -- (pos + (0.08, 0.05)), boltSlot);
}

// ----------------------------------------------------------------------------
// 1. Support Posts & Ground
// ----------------------------------------------------------------------------
real groundY = -3.8;

// Left timber post
fill(box((-4.6, groundY), (-3.8, 0.6)), woodBase);
fill(box((-4.0, groundY), (-3.8, 0.6)), woodShadow);
/*
draw((-4.35, groundY) -- (-4.35, -0.2), woodGrain);
draw((-4.15, groundY + 0.4) -- (-4.15, 0.3), woodGrain);
*/
// Right timber post
fill(box((3.8, groundY), (4.6, 0.6)), woodBase);
fill(box((4.4, groundY), (4.6, 0.6)), woodShadow);
/*
draw((4.05, groundY) -- (4.05, -0.2), woodGrain);
draw((4.25, groundY + 0.4) -- (4.25, 0.3), woodGrain);
*/
// Ground plane
/*
draw((-6.6, groundY) -- (6.6, groundY), groundPen);
draw((-4.85, groundY) .. (-4.95, groundY + 0.42), grassPen);
draw((-4.65, groundY) .. (-4.60, groundY + 0.50), grassPen);
draw((-4.45, groundY) .. (-4.35, groundY + 0.35), grassPen);

draw((3.65, groundY) .. (3.50, groundY + 0.40), grassPen);
draw((3.80, groundY) .. (3.85, groundY + 0.52), grassPen);
draw((4.75, groundY) .. (4.90, groundY + 0.38), grassPen);
*/
// ----------------------------------------------------------------------------
// 2. Signboard Body
// ----------------------------------------------------------------------------
pair signCenter = (0, 0);
real signW = 14.0, signH = 4.2;

// Plaque shadow & body
fill(shift(0.12, -0.12) * roundedbox(signCenter, signW, signH, 0.45), boardShadow);
fill(roundedbox(signCenter, signW, signH, 0.45), signBoard);
draw(roundedbox(signCenter, signW, signH, 0.45), signBorder);
draw(roundedbox(signCenter, signW - 0.65, signH - 0.65, 0.28), signInnerLine);

// Plaque mounting corner bolts
drawSignBolt((-6.3, -1.5));
drawSignBolt(( 6.3, -1.5));
drawSignBolt((-6.3,  1.5));
drawSignBolt(( 6.3,  1.5));

// ----------------------------------------------------------------------------
// 3. Text Letter Coordinates (Uniform Baselines via \vphantom)
// ----------------------------------------------------------------------------
real yText = -0.05;

// Spacing for 8 positions: "good luck"
real x0 = -4.65; // 'g' (neat metal patch)
real x1 = -3.30; // 'o' (original painted board)
real x2 = -1.95; // 'o' (original painted board)
real x3 = -0.60; // 'd' (neat metal patch)

real x4 =  0.75; // 'l' (original painted board)
real x5 =  2.10; // 'u' (original painted board)
real x6 =  3.45 - 0.1; // 'c' (neat metal patch)
real x7 =  4.80 + 0.1; // 'k' (neat metal patch)

// Original painted letters that stayed ("o", "o", "l", "u")
label(scale(1.9) * Label("\vphantom{Qy}\textbf{\textsf{o}}"), (x1, yText), baseTextPen);
label(scale(1.9) * Label("\vphantom{Qy}\textbf{\textsf{o}}"), (x2, yText), baseTextPen);
label(scale(1.9) * Label("\vphantom{Qy}\textbf{\textsf{l}}"), (x4, yText), baseTextPen);
label(scale(1.9) * Label("\vphantom{Qy}\textbf{\textsf{u}}"), (x5, yText), baseTextPen);

// ----------------------------------------------------------------------------
// 4. Four Neat Metal Patches & Screws
// ----------------------------------------------------------------------------
real patchW = 1.35, patchH = 2.15, patchR = 0.14;

drawNeatMetalPatch((x0, yText + 0.2), patchW, patchH, patchR);
drawNeatMetalPatch((x3, yText + 0.0), patchW, patchH, patchR);
drawNeatMetalPatch((x6, yText + 0.3), patchW, patchH, patchR);
drawNeatMetalPatch((x7, yText - 0.1), patchW, patchH, patchR);

// Crisp enamel letters engraved on the metal plates
label(scale(1.9) * Label("\vphantom{Qy}\textbf{\textsf{g}}"), (x0, yText + 0.2), patchTextPen);
label(scale(1.9) * Label("\vphantom{Qy}\textbf{\textsf{d}}"), (x3, yText + 0.0), patchTextPen);
label(scale(1.9) * Label("\vphantom{Qy}\textbf{\textsf{c}}"), (x6, yText + 0.3), patchTextPen);
label(scale(1.9) * Label("\vphantom{Qy}\textbf{\textsf{k}}"), (x7, yText - 0.1), patchTextPen);
