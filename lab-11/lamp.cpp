#include <graphics.h>
#include <cmath>

// ---------------------------------------------------------------- Point
class Point
{
    int x, y;

public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    void setX(int v) { x = v; }
    void setY(int v) { y = v; }
    void set(int nx, int ny) { x = nx; y = ny; }
    int getX() const { return x; }
    int getY() const { return y; }

    void Draw(int color = WHITE) const
    {
        putpixel(x, y, color);
        // a lone pixel is hard to see, so mark it with a small cross
        setcolor(color);
        line(x - 3, y, x + 3, y);
        line(x, y - 3, x, y + 3);
    }
};

// ---------------------------------------------------------------- Line
class Line
{
    Point p1, p2;      // composition: a Line HAS two Points
    int color;

public:
    Line() : p1(0, 0), p2(0, 0), color(WHITE) {}
    Line(const Point &a, const Point &b, int color = WHITE) : p1(a), p2(b), color(color) {}
    Line(int x1, int y1, int x2, int y2, int color = WHITE) : p1(x1, y1), p2(x2, y2), color(color) {}

    void setP1(const Point &p) { p1 = p; }
    void setP2(const Point &p) { p2 = p; }
    void setColor(int c) { color = c; }
    Point getP1() const { return p1; }
    Point getP2() const { return p2; }
    int getColor() const { return color; }

    void Draw() const
    {
        setcolor(color);
        line(p1.getX(), p1.getY(), p2.getX(), p2.getY());
    }
};

// ---------------------------------------------------------------- Rect
class Rect
{
    Point topLeft, bottomRight;   // composition: a Rect HAS two Points
    int color;

public:
    Rect() : topLeft(0, 0), bottomRight(0, 0), color(WHITE) {}
    Rect(const Point &tl, const Point &br, int color = WHITE) : topLeft(tl), bottomRight(br), color(color) {}
    Rect(int l, int t, int r, int b, int color = WHITE) : topLeft(l, t), bottomRight(r, b), color(color) {}

    void setTopLeft(const Point &p) { topLeft = p; }
    void setBottomRight(const Point &p) { bottomRight = p; }
    void setColor(int c) { color = c; }
    Point getTopLeft() const { return topLeft; }
    Point getBottomRight() const { return bottomRight; }
    int getColor() const { return color; }
    int getWidth() const { return bottomRight.getX() - topLeft.getX(); }
    int getHeight() const { return bottomRight.getY() - topLeft.getY(); }

    void Draw() const
    {
        setcolor(color);
        rectangle(topLeft.getX(), topLeft.getY(), bottomRight.getX(), bottomRight.getY());
    }
};

// -------------------------------------------------------------- Circle
class Circle
{
    Point center;      // composition: a Circle HAS a center Point
    int radius;
    int color;
    bool filled;
    int fillColor;

public:
    Circle() : center(0, 0), radius(0), color(WHITE), filled(false), fillColor(WHITE) {}
    Circle(const Point &c, int r, int color = WHITE) : center(c), radius(r), color(color), filled(false), fillColor(WHITE) {}
    Circle(int x, int y, int r, int color = WHITE) : center(x, y), radius(r), color(color), filled(false), fillColor(WHITE) {}

    void setCenter(const Point &c) { center = c; }
    void setRadius(int r) { radius = r; }
    void setColor(int c) { color = c; }
    void setFill(bool f, int c = WHITE) { filled = f; fillColor = c; }
    bool isFilled() const { return filled; }
    Point getCenter() const { return center; }
    int getRadius() const { return radius; }
    int getColor() const { return color; }

    void Draw() const
    {
        setcolor(color);
        if (filled) {
            setfillstyle(SOLID_FILL, fillColor);
            fillellipse(center.getX(), center.getY(), radius, radius);
        } else
            circle(center.getX(), center.getY(), radius);
    }
};

// ---------------------------------------------------------------- main
// Linux:   bgicc lamp.cpp -o lamp
int main()
{
    const int W = 800, H = 600;
    initwindow(W, H, "Pull-cord lamp", 0, 0, true);   // true = double buffering

    // ---- the room: ceiling, lamp wire, lamp cap, bulb
    Line ceiling(80, 60, 720, 60, WHITE);
    Line wire(300, 60, 300, 200, WHITE);
    Rect cap(Point(285, 200), Point(315, 225), WHITE);
    Circle bulb(Point(300, 265), 40, WHITE);

    // ---- the man (head, body, legs, arms, face)
    const Point shoulder(580, 330);
    Circle head(Point(580, 270), 32, WHITE);
    Line eyeL(566, 262, 574, 262, WHITE), eyeR(586, 262, 594, 262, WHITE);
    Line mouth(573, 282, 587, 282, WHITE);
    Line body(shoulder, Point(580, 450), WHITE);
    Line legL(Point(580, 450), Point(540, 520), WHITE);
    Line legR(Point(580, 450), Point(625, 520), WHITE);
    Line floorLine(380, 520, 720, 520, DARKGRAY);
    Line armFree(shoulder, Point(640, 395), WHITE);       // the arm that does nothing
    Line arm(shoulder, Point(500, 380), WHITE);           // the pulling arm
    Circle hand(Point(500, 380), 6, WHITE);
    Line cord(Point(315, 215), Point(500, 380), LIGHTGRAY);   // string: lamp -> hand

    // ---- animation state
    const Point handRest(500, 380);
    const int MAX_PULL = 36;     // how far the hand travels down
    int  pull = 0;               // 0 = rest, MAX_PULL = fully pulled
    int  dir = 0;                // +1 pulling, -1 releasing, 0 idle
    bool on = false;
    int  page = 0;

    while (true) {
        // ---- input
        if (kbhit()) {
            int k = getch();
            if (k == 27) break;                              // ESC
            if ((k == 13 || k == 10) && dir == 0) dir = 1;   // ENTER -> start a pull
        }

        // ---- update
        if (dir != 0) {
            pull += dir * 4;
            if (pull >= MAX_PULL) { pull = MAX_PULL; on = !on; dir = -1; }  // click!
            else if (pull <= 0)   { pull = 0; dir = 0; }
        }
        Point h(handRest.getX() + pull / 4, handRest.getY() + pull);   // hand follows the pull
        hand.setCenter(h);
        arm.setP2(h);
        cord.setP2(h);
        bulb.setFill(on, YELLOW);

        // ---- draw (off-screen page, then show it)
        setactivepage(page);
        setbkcolor(BLACK);
        cleardevice();

        if (on) {                                  // light rays
            for (int i = 0; i < 12; i++) {
                double a = i * 3.14159265 / 6;
                Line ray(Point(300 + (int)(55 * cos(a)), 265 + (int)(55 * sin(a))),
                         Point(300 + (int)(80 * cos(a)), 265 + (int)(80 * sin(a))), YELLOW);
                ray.Draw();
            }
        }
        ceiling.Draw(); wire.Draw(); cap.Draw(); bulb.Draw();
        cord.Draw();
        head.Draw(); eyeL.Draw(); eyeR.Draw(); mouth.Draw();
        body.Draw(); legL.Draw(); legR.Draw(); floorLine.Draw();
        armFree.Draw(); arm.Draw(); hand.Draw();

        setcolor(DARKGRAY);
        outtextxy(10, H - 20, "ENTER: pull the cord    ESC: quit");

        setvisualpage(page);
        page = 1 - page;
        delay(16);
    }

    closegraph();
    return 0;
}
