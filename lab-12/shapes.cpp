#include <iostream>
using namespace std;

const double PI = 3.14159265358979;

class Shape
{
private:
    double dim1;
    double dim2;

public:
    Shape() : dim1(0), dim2(0) {}

    Shape(double d1, double d2) : dim1(d1), dim2(d2) {}

    virtual ~Shape() {}

    void setDim1(double d1) { dim1 = d1; }
    void setDim2(double d2) { dim2 = d2; }
    double getDim1() const { return dim1; }
    double getDim2() const { return dim2; }

    virtual double CalcArea() const = 0;
};

class Rectangle : public Shape
{
public:
    Rectangle() : Shape() {}

    Rectangle(double width, double height) : Shape(width, height) {}

    ~Rectangle() override {}

    double CalcArea() const override
    {
        return getDim1() * getDim2();
    }
};

class Square : public Shape
{
public:
    Square() : Shape() {}

    Square(double side) : Shape(side, side) {}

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

class Circle : public Shape
{
public:
    Circle() : Shape() {}

    Circle(double radius) : Shape(radius, radius) {}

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

class Triangle : public Shape
{
public:
    Triangle() : Shape() {}

    Triangle(double base, double height) : Shape(base, height) {}

    ~Triangle() override {}

    double CalcArea() const override
    {
        return 0.5 * getDim1() * getDim2();
    }
};

double sumOfAllShapesArea(Shape* s1, Shape* s2, Shape* s3, Shape* s4)
{
    return s1->CalcArea() + s2->CalcArea() + s3->CalcArea() + s4->CalcArea();
}

int main() {
    // GeoShape* shape = new GeoShape(5, 5);   // error: GeoShape is abstract

    // Rectangle and Triangle inherit publicly, so a GeoShape* can point to them
    Shape* rect = new Rectangle(4, 6);
    Shape* tri = new Triangle(4, 5);
    Shape* sq = new Square(5);
    Shape* circ = new Circle(3);

    cout << "Rectangle area = " << rect->CalcArea() << '\n';  // 24
    cout << "Square area    = " << sq->CalcArea() << '\n';    // 25
    cout << "Circle area    = " << circ->CalcArea() << '\n';  // ~28.2743
    cout << "Triangle area  = " << tri->CalcArea() << '\n';   // 10

    cout << "Total area  = " << sumOfAllShapesArea(rect, tri, sq, circ) << '\n';

    return 0;
}
