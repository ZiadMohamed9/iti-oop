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

// ---------------------------------------------------------------- main
// run:  bgicc Composition.cpp -o composition && ./composition;
int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char *)"");

    Point p(100, 100);
    Line l(Point(150, 80), Point(350, 160), YELLOW);
    Rect r(Point(100, 220), Point(300, 340), LIGHTGREEN);
    Circle c(Point(500, 280), 70, LIGHTCYAN);

    p.Draw(RED);
    l.Draw();
    r.Draw();
    c.Draw();

    // setters/getters in action: move the circle's center to the rect's
    // corner and make a second circle from it
    Circle c2(r.getBottomRight(), 40, LIGHTMAGENTA);
    c2.Draw();

    getch();
    closegraph();
    return 0;
}