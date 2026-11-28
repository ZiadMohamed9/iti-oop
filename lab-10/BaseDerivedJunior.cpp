#include <iostream>
using namespace std;

class Base
{
private:
    int x;

protected:
    int y;

public:
    Base() : x(0), y(0)
    {
        cout << "Base default constructor\n";
    }

    Base(int x, int y) : x(x), y(y)
    {
        cout << "Base parameterized constructor\n";
    }

    ~Base()
    {
        cout << "Base destructor\n";
    }

    void setX(int x) { this->x = x; }
    void setY(int y) { this->y = y; }
    int getX() const { return x; }
    int getY() const { return y; }

    int sum() const
    {
        return x + y;
    }
};

class Derived : public Base
{
private:
    int z;

public:
    Derived() : Base(), z(0)
    {
        cout << "Derived default constructor\n";
    }

    Derived(int x, int y, int z) : Base(x, y), z(z)
    {
        cout << "Derived parameterized constructor\n";
    }

    ~Derived()
    {
        cout << "Derived destructor\n";
    }

    void setZ(int z) { this->z = z; }
    int getZ() const { return z; }

    int sum() const
    {
        return Base::sum() + z;
    }
};

class Derived_Junior : public Derived
{
private:
    int m;

public:
    Derived_Junior() : Derived(), m(0)
    {
        cout << "Derived_Junior default constructor\n";
    }

    Derived_Junior(int x, int y, int z, int m) : Derived(x, y, z), m(m)
    {
        cout << "Derived_Junior parameterized constructor\n";
    }

    ~Derived_Junior()
    {
        cout << "Derived_Junior destructor\n";
    }

    void setM(int m) { this->m = m; }
    int getM() const { return m; }

    int sum() const
    {
        return Derived::sum() + m;
    }
};

int main() {
    Base b(1, 2); // base
    Derived d(1, 2, 3); // base + derived
    Derived_Junior j(1, 2, 3, 4); // base + derived + junior

    cout << "\nBase sum           = " << b.sum() << '\n';   // 3
    cout << "Derived sum        = " << d.sum() << '\n';   // 6
    cout << "Derived_Junior sum = " << j.sum() << "\n\n"; // 10

    return 0;
}
