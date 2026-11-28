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

    const int ROWS = 5;
    const int rowLen[ROWS] = { 1, 2, 3, 4, 5 };          // different length per row
    const int rowColor[ROWS] = { YELLOW, LIGHTGREEN, LIGHTCYAN, LIGHTMAGENTA, LIGHTRED };

    // ---- build the jagged array: Shape* array of arrays, each sized separately
    Shape **shapes[ROWS];                                   // shapes[r] = pointer to row r
    for (int r = 0; r < ROWS; r++) {
        shapes[r] = new Shape *[rowLen[r]];                 // row r has rowLen[r] slots
        for (int c = 0; c < rowLen[r]; c++) {
            // centre each row horizontally, 100 px between shapes
            int x = getmaxx() / 2 - (rowLen[r] - 1) * 50 + c * 100;
            int y = 80 + r * 100;

            switch (c % 3) {                             // cycle: Circle, Rect, Line
            case 0:  shapes[r][c] = new Circle(Point(x, y), 30, rowColor[r]); break;
            case 1:  shapes[r][c] = new Rect(Point(x - 30, y - 25), Point(x + 30, y + 25), rowColor[r]); break;
            default: shapes[r][c] = new Line(Point(x - 30, y + 25), Point(x + 30, y - 25), rowColor[r]); break;
            }
        }
    }

    // ---- draw: row by row, each row has its own length
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < rowLen[r]; c++)
            shapes[r][c]->Draw();                           // polymorphic call

    outtextxy(10, 10, "Jagged array of shapes. Press a key to quit");
    getch();

    // ---- free memory: every element, then every row
    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < rowLen[r]; c++)
            delete shapes[r][c];
        delete[] shapes[r];
    }

    closegraph();
    return 0;
}
