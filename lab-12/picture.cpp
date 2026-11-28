#include <graphics.h>
#include <iostream>
using namespace std;

// ---------------------------------------------------------------- Point
class Point
{
    int x, y;

public:
    Point(int x = 0, int y = 0) : x(x), y(y)
    {
        cout << "\nPoint";
    }

    void setX(int v) { x = v; }
    void setY(int v) { y = v; }
    void set(int nx, int ny)
    {
        x = nx;
        y = ny;
    }
    int getX() const { return x; }
    int getY() const { return y; }

    void Draw(int color = WHITE) const
    {
        putpixel(x, y, color);
        setcolor(color);
        line(x - 3, y, x + 3, y);
        line(x, y - 3, x, y + 3);
    }
};

// ---------------------------------------------------------------- Line
class Line
{
    Point p1, p2; // composition: a Line HAS two Points
    int color;

public:
    Line() : p1(0, 0), p2(0, 0), color(WHITE)
    {
        cout << "\nLine";
    }
    Line(const Point &a, const Point &b, int color = WHITE) : p1(a), p2(b), color(color)
    {
        cout << "\nLine";
    }
    Line(int x1, int y1, int x2, int y2, int color = WHITE) : p1(x1, y1), p2(x2, y2), color(color)
    {
        cout << "\nLine";
    }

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
    Point topLeft, bottomRight;
    int color;

public:
    Rect() : topLeft(0, 0), bottomRight(0, 0), color(WHITE)
    {
        cout << "\nRect";
    }
    Rect(const Point &tl, const Point &br, int color = WHITE) : topLeft(tl), bottomRight(br), color(color)
    {
        cout << "\nRect";
    }
    Rect(int l, int t, int r, int b, int color = WHITE) : topLeft(l, t), bottomRight(r, b), color(color)
    {
        cout << "\nRect";
    }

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
    Point center;
    int radius;
    int color;

public:
    Circle() : center(0, 0), radius(0), color(WHITE)
    {
        cout << "\nCircle";
    }
    Circle(const Point &c, int r, int color = WHITE) : center(c), radius(r), color(color)
    {
        cout << "\nCircle";
    }
    Circle(int x, int y, int r, int color = WHITE) : center(x, y), radius(r), color(color)
    {
        cout << "\nCircle";
    }

    void setCenter(const Point &c) { center = c; }
    void setRadius(int r) { radius = r; }
    void setColor(int c) { color = c; }
    Point getCenter() const { return center; }
    int getRadius() const { return radius; }
    int getColor() const { return color; }

    void Draw() const
    {
        setcolor(color);
        circle(center.getX(), center.getY(), radius);
    }
};

class Picture
{
    Rect *rects;
    int nRects;
    Circle *circles;
    int nCircles;
    Line *lines;
    int nLines;

public:
    Picture() : rects(0), nRects(0), circles(0), nCircles(0), lines(0), nLines(0) {}
    Picture(Rect *r, int nr, Circle *c, int nc, Line *l, int nl)
        : rects(r), nRects(nr), circles(c), nCircles(nc), lines(l), nLines(nl) {}

    void setRects(Rect *r, int n)
    {
        rects = r;
        nRects = n;
    }
    void setCircles(Circle *c, int n)
    {
        circles = c;
        nCircles = n;
    }
    void setLines(Line *l, int n)
    {
        lines = l;
        nLines = n;
    }

    void Paint() const
    {
        for (int i = 0; i < nRects; i++)
            rects[i].Draw();
        for (int i = 0; i < nCircles; i++)
            circles[i].Draw();
        for (int i = 0; i < nLines; i++)
            lines[i].Draw();
    }
};

// ---------------------------------------------------------------- main
// run:  bgicc Composition.cpp -o composition && ./composition;
int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char *)"");

    // The shapes live here in main, independent of any Picture.
    Rect rects[2] = {
        Rect(Point(250, 250), Point(450, 400), LIGHTGREEN),   // house body
        Rect(Point(330, 320), Point(370, 400), YELLOW)        // door
    };
    Circle circles[1] = {
        Circle(Point(550, 100), 40, YELLOW)                   // sun
    };
    Line lines[3] = {
        Line(Point(230, 250), Point(350, 160), RED),          // roof, left
        Line(Point(350, 160), Point(470, 250), RED),          // roof, right
        Line(Point(0, 400), Point(getmaxx(), 400), WHITE)     // ground
    };

    // The Picture just points at them.
    Picture pic(rects, 2, circles, 1, lines, 3);
    pic.Paint();
    outtextxy(10, 10, "Press a key: shapes change colour (Picture is untouched)");
    getch();

    rects[0].setColor(LIGHTBLUE);
    circles[0].setColor(WHITE);
    lines[0].setColor(MAGENTA);
    lines[1].setColor(MAGENTA);
    cleardevice();
    pic.Paint();
    outtextxy(10, 10, "Same Picture, repainted. Press a key to quit");
    getch();

    closegraph();
    return 0;
}
