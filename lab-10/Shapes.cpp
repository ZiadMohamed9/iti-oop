#include <iostream>
using namespace std;

const double PI = 3.14159265358979;

class GeoShape
{
private:
    double dim1;
    double dim2;

public:
    GeoShape() : dim1(0), dim2(0) {}

    GeoShape(double d1, double d2) : dim1(d1), dim2(d2) {}

    ~GeoShape() {}

    void setDim1(double d1) { dim1 = d1; }
    void setDim2(double d2) { dim2 = d2; }
    double getDim1() const { return dim1; }
    double getDim2() const { return dim2; }

    double CalcArea() const
    {
        return 0;
    }
};

class Rectangle : public GeoShape
{
public:
    Rectangle() : GeoShape() {}

    Rectangle(double width, double height) : GeoShape(width, height) {}

    ~Rectangle() {}

    double CalcArea() const
    {
        return getDim1() * getDim2();
    }
};

class Square : public GeoShape
{
public:
    Square() : GeoShape() {}

    Square(double side) : GeoShape(side, side) {}

    ~Square()  {}

    double CalcArea() const
    {
        return getDim1() * getDim1();
    }
};

class Circle : public GeoShape
{
public:
    Circle() : GeoShape() {}

    Circle(double radius) : GeoShape(radius, radius) {}

    ~Circle() {}

    double CalcArea() const
    {
        return PI * getDim1() * getDim1();
    }
};

class Triangle : public GeoShape
{
public:
    Triangle() : GeoShape() {}

    Triangle(double base, double height) : GeoShape(base, height) {}

    ~Triangle() {}

    double CalcArea() const
    {
        return 0.5 * getDim1() * getDim2();
    }
};

int main()
{
    GeoShape shape(5, 5);
    Rectangle rect(4, 6);
    Square sq(5);
    Circle circ(3);
    Triangle tri(4, 5);

    cout << "GeoShape area  = " << shape.CalcArea() << '\n'; // 0
    cout << "Rectangle area = " << rect.CalcArea() << '\n';  // 24
    cout << "Square area    = " << sq.CalcArea() << '\n';    // 25
    cout << "Circle area    = " << circ.CalcArea() << '\n';  // 28.2743
    cout << "Triangle area  = " << tri.CalcArea() << '\n';   // 10

    return 0;
}