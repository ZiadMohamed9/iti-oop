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

    virtual ~GeoShape() {}

    void setDim1(double d1) { dim1 = d1; }
    void setDim2(double d2) { dim2 = d2; }
    double getDim1() const { return dim1; }
    double getDim2() const { return dim2; }

    virtual double CalcArea() const = 0;
};

class Rectangle : public GeoShape
{
public:
    Rectangle() : GeoShape() {}

    Rectangle(double width, double height) : GeoShape(width, height) {}

    ~Rectangle() override {}

    double CalcArea() const override
    {
        return getDim1() * getDim2();
    }
};

// protected inheritance: GeoShape's public interface (setDim1/setDim2/...)
// becomes protected here, so outside code can no longer set different dims.
class Square : protected GeoShape
{
public:
    Square() : GeoShape() {}

    Square(double side) : GeoShape(side, side) {}

    ~Square() override {}

    // the only way to change a Square keeps both dims equal
    void setSide(double side)
    {
        setDim1(side);
        setDim2(side);
    }
    double getSide() const { return getDim1(); }

    double CalcArea() const override
    {
        return getDim1() * getDim1();
    }
};

class Circle : protected GeoShape
{
public:
    Circle() : GeoShape() {}

    Circle(double radius) : GeoShape(radius, radius) {}

    ~Circle() override {}

    void setRadius(double radius)
    {
        setDim1(radius);
        setDim2(radius);
    }
    double getRadius() const { return getDim1(); }

    double CalcArea() const override
    {
        return PI * getDim1() * getDim1();
    }
};

class Triangle : public GeoShape
{
public:
    Triangle() : GeoShape() {}

    Triangle(double base, double height) : GeoShape(base, height) {}

    ~Triangle() override {}

    double CalcArea() const override
    {
        return 0.5 * getDim1() * getDim2();
    }
};

int main() {
    // GeoShape* shape = new GeoShape(5, 5);   // error: GeoShape is abstract

    // Rectangle and Triangle inherit publicly, so a GeoShape* can point to them
    GeoShape* rect = new Rectangle(4, 6);
    GeoShape* tri = new Triangle(4, 5);

    // Square and Circle inherit protected, so they need their own pointer types
    Square* sq = new Square(5);
    Circle* circ = new Circle(3);

    cout << "Rectangle area = " << rect->CalcArea() << '\n';  // 24
    cout << "Square area    = " << sq->CalcArea() << '\n';    // 25
    cout << "Circle area    = " << circ->CalcArea() << '\n';  // ~28.2743
    cout << "Triangle area  = " << tri->CalcArea() << '\n';   // 10

    sq->setSide(7);
    circ->setRadius(2);
    cout << "\nSquare (side 7) area   = " << sq->CalcArea() << '\n';   // 49
    cout << "Circle (radius 2) area = " << circ->CalcArea() << '\n';   // ~12.5664

    delete rect;   // virtual destructor in GeoShape makes this safe
    delete tri;
    delete sq;
    delete circ;

    return 0;
}
