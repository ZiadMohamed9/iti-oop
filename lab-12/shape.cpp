#include <graphics.h>

// ---------------------------------------------------------------- Point
class Point
{
    int x, y;

public:
    Point(int x = 0, int y = 0) : x(x), y(y) {}

    void setX(int v) { x = v; }
    void setY(int v) { y = v; }
    void set(int nx, int ny)
    {
        x = nx;
        y = ny;
    }
    int getX() const { return x; }
    int getY() const { return y; }
};

// ---------------------------------------------------------------- Shape
class Shape
{
    int color;

public:
    Shape(int color = WHITE) : color(color) {}
    virtual ~Shape() {} // virtual: safe deletion via Shape*

    void setColor(int c) { color = c; }
    int getColor() const { return color; }

    virtual void Draw() const = 0;
};

// ---------------------------------------------------------------- Line
class Line : public Shape
{
    Point p1, p2; // composition

public:
    Line() : Shape(WHITE) {}
    Line(const Point &a, const Point &b, int color = WHITE) : Shape(color), p1(a), p2(b) {}
    Line(int x1, int y1, int x2, int y2, int color = WHITE) : Shape(color), p1(x1, y1), p2(x2, y2) {}

    void setP1(const Point &p) { p1 = p; }
    void setP2(const Point &p) { p2 = p; }
    Point getP1() const { return p1; }
    Point getP2() const { return p2; }

    void Draw() const
    {
        setcolor(getColor());
        line(p1.getX(), p1.getY(), p2.getX(), p2.getY());
    }
};

// ---------------------------------------------------------------- Rect
class Rect : public Shape
{
    Point topLeft, bottomRight; // composition

public:
    Rect() : Shape(WHITE) {}
    Rect(const Point &tl, const Point &br, int color = WHITE) : Shape(color), topLeft(tl), bottomRight(br) {}
    Rect(int l, int t, int r, int b, int color = WHITE) : Shape(color), topLeft(l, t), bottomRight(r, b) {}

    void setTopLeft(const Point &p) { topLeft = p; }
    void setBottomRight(const Point &p) { bottomRight = p; }
    Point getTopLeft() const { return topLeft; }
    Point getBottomRight() const { return bottomRight; }

    void Draw() const
    {
        setcolor(getColor());
        rectangle(topLeft.getX(), topLeft.getY(), bottomRight.getX(), bottomRight.getY());
    }
};

// -------------------------------------------------------------- Circle
class Circle : public Shape
{
    Point center; // composition
    int radius;

public:
    Circle() : Shape(WHITE), radius(0) {}
    Circle(const Point &c, int r, int color = WHITE) : Shape(color), center(c), radius(r) {}
    Circle(int x, int y, int r, int color = WHITE) : Shape(color), center(x, y), radius(r) {}

    void setCenter(const Point &c) { center = c; }
    void setRadius(int r) { radius = r; }
    Point getCenter() const { return center; }
    int getRadius() const { return radius; }

    void Draw() const
    {
        setcolor(getColor());
        circle(center.getX(), center.getY(), radius);
    }
};

// ------------------------------------------------------------- Picture
class Picture
{
    Shape **shapes; // array of pointers to Shape
    int count;

public:
    Picture() : shapes(0), count(0) {}
    Picture(Shape *arr[], int n) : shapes(arr), count(n) {}

    void setShapes(Shape *arr[], int n)
    {
        shapes = arr;
        count = n;
    }

    void Paint() const
    {
        for (int i = 0; i < count; i++)
            shapes[i]->Draw(); // polymorphism: calls Line/Rect/Circle::Draw
    }
};

// ---------------------------------------------------------------- main
int main()
{
    int gd = DETECT, gm;
    initgraph(&gd, &gm, (char *)"");

    Rect body(Point(250, 250), Point(450, 400), LIGHTGREEN);
    Rect door(Point(330, 320), Point(370, 400), YELLOW);
    Circle sun(Point(550, 100), 40, YELLOW);
    Line roofL(Point(230, 250), Point(350, 160), RED);
    Line roofR(Point(350, 160), Point(470, 250), RED);
    Line ground(Point(0, 400), Point(getmaxx(), 400), WHITE);

    Shape *shapes[] = {&body, &door, &sun, &roofL, &roofR, &ground};
    Picture pic(shapes, 6);

    pic.Paint();
    outtextxy(10, 10, "Press a key: change colours through Shape pointers");
    getch();

    // setColor() is inherited from Shape, so it works through a Shape*
    shapes[0]->setColor(LIGHTBLUE);
    shapes[2]->setColor(WHITE);
    shapes[3]->setColor(MAGENTA);
    shapes[4]->setColor(MAGENTA);
    cleardevice();
    pic.Paint();
    outtextxy(10, 10, "Same Picture, repainted. Press a key to quit");
    getch();

    closegraph();
    return 0;
}