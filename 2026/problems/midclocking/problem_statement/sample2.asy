settings.outformat = "pdf";
size(14cm, 8cm);

// Colors for different cooling/speed states
pen color100 = rgb("#a2d2df");   // Ice Blue for 100% speed
pen color60  = rgb("EF6C00");   // Soft Orange for 60% speed
pen color30  = rgb("C62828");   // Soft Red for 30% speed
pen colorEmpty = rgb("396d7c");  // Slate Grey for empty buffer slots
pen borderPen = rgb("37474F") + 1.2;

// Configurations
real slotWidth = 60;
real slotHeight = 120;
real slotGap = 12;

// Processor Data Structure with Explicit Initializer
struct Processor {
    int id;
    string name;
    real duration;
    int neighbors;
    real speed;
    real actualTime;
    pen p;

    // Explicit constructor to handle member-wise initialization
    void operator init(int id, string name, real duration, int neighbors, real speed, real actualTime, pen p) {
        this.id = id;
        this.name = name;
        this.duration = duration;
        this.neighbors = neighbors;
        this.speed = speed;
        this.actualTime = actualTime;
        this.p = p;
    }
}

// Statically allocated slots representing optimal placement
Processor[] slots = {
    Processor(4, "T4", 5, 1, 0.6, 8.33, color60),
    Processor(5, "T5", 4, 1, 0.6, 6.67, color60),
    Processor(0, "Empty", 0, 0, 0.1, 0.00, colorEmpty),
    Processor(6, "T6", 7, 0, 1.0, 7.00, color100),
    Processor(0, "Empty", 0, 0, 0.1, 0.00, colorEmpty),
    Processor(1, "T1", 5, 1, 0.6, 8.33, color60),
    Processor(2, "T2", 2, 2, 0.3, 6.67, color30),
    Processor(3, "T3", 3, 1, 0.6, 5.00, color60),
    Processor(0, "Empty", 0, 0, 0.1, 0.00, colorEmpty),
    Processor(7, "T7", 6, 0, 1.0, 6.00, color100)
};

// Draw Slots
for(int i = 0; i < 10; ++i) {
    real x = i * (slotWidth + slotGap);
    real y = 0;
    
    // Draw background block of each slot
    filldraw(box((x, y), (x + slotWidth, y + slotHeight * slots[i].speed)), slots[i].p, borderPen);
    
    // Slot number at top
//    label(format("Slot %d", i+1), (x + slotWidth/2, y + slotHeight + 8), N, rgb("37474F"));
    
    if (slots[i].id != 0) {
        // Task Name
        label("{\bf " + slots[i].name + "}", (x + slotWidth/2, y + slotHeight * (slots[i].speed + 0.1)), borderPen);
        
        // Base duration label
//        label("Base: " + (string)slots[i].duration + "s", (x + slotWidth/2, y + slotHeight * 0.5), rgb("37474F"));
        
        // Speed multiplier label
        string speedLabel = format("%.0f%%", slots[i].speed * 100);
//        label("Speed: " + speedLabel, (x + slotWidth/2, y + slotHeight * 0.32), rgb("37474F"));
        
        // Actual execution duration
//        label("{\bf " + format("%.2fs", slots[i].actualTime) + "}", (x + slotWidth/2, y + slotHeight * 0.12), rgb("1A237E"));
    } else {
        // Empty Slot Indicators
//        label("{\it Empty}", (x + slotWidth/2, y + slotHeight/2 + 10), rgb("78909C"));
//        label("(Buffer)", (x + slotWidth/2, y + slotHeight/2 - 10), rgb("78909C"));
    }
}

// Draw Legend
real legX = 50;
real legY = -40;
real legW = 15;
real legH = 15;

//filldraw(box((legX, legY), (legX+legW, legY+legH)), color100, borderPen);
//label("{\bf 100\\% Speed} (0 adjacent)", (legX+legW+5, legY+legH/2), E, rgb("37474F"));

//filldraw(box((legX + 220, legY), (legX+220+legW, legY+legH)), color60, borderPen);
//label("{\bf 60\\% Speed} (1 adjacent)", (legX+220+legW+5, legY+legH/2), E, rgb("37474F"));

//filldraw(box((legX + 440, legY), (legX+440+legW, legY+legH)), color30, borderPen);
//label("{\bf 30\\% Speed} (2 adjacent)", (legX+440+legW+5, legY+legH/2), E, rgb("37474F"));

