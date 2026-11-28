#include <iostream>
using namespace std;

class Base
{
private:
    int x;

protected:
    int y;

public:
    Base()
    {
        x = 0;
        y = 0;
        cout << "Base default constructor\n";
    }

    Base(int x, int y)
    {
        this->x = x;
        this->y = y;
        cout << "Base parameterized constructor\n";
    }

    virtual ~Base()
    {
        cout << "Base destructor\n";
    }

    void setX(int x) { this->x = x; }
    void setY(int y) { this->y = y; }
    int getX() const { return x; }
    int getY() const { return y; }

    virtual int sum() const
    {
        return x + y;
    }
};

class Derived : public Base
{
private:
    int z;

public:
    Derived()
    {
        z = 0;
        cout << "Derived default constructor\n";
    }

    Derived(int x, int y, int z)
    {
        setX(x);
        setY(y);
        this->z = z;
        cout << "Derived parameterized constructor\n";
    }

    ~Derived() override
    {
        cout << "Derived destructor\n";
    }

    void setZ(int z) { this->z = z; }
    int getZ() const { return z; }

    int sum() const override
    {
        return Base::sum() + z;
    }
};

class Derived_Junior : public Derived
{
private:
    int m;

public:
    Derived_Junior()
    {
        m = 0;
        cout << "Derived_Junior default constructor\n";
    }

    Derived_Junior(int x, int y, int z, int m)
    {
        setX(x);
        setY(y);
        setZ(z);
        this->m = m;
        cout << "Derived_Junior parameterized constructor\n";
    }

    ~Derived_Junior() override
    {
        cout << "Derived_Junior destructor\n";
    }

    void setM(int m) { this->m = m; }
    int getM() const { return m; }

    int sum() const override
    {
        return Derived::sum() + m;
    }
};

int main()
{
    Base b(1, 2);
    Derived d(1, 2, 3);
    Derived_Junior j(1, 2, 3, 4);

    cout << "\n===== Base* pointing to each object =====\n";
    Base *pb = &b;
    cout << "pb -> Base:           sum=" << pb->sum() << " x=" << pb->getX() << " y=" << pb->getY() << '\n';
    pb = &d;
    cout << "pb -> Derived:        sum=" << pb->sum() << " x=" << pb->getX() << " y=" << pb->getY() << '\n';
    pb = &j;
    cout << "pb -> Derived_Junior: sum=" << pb->sum() << " x=" << pb->getX() << " y=" << pb->getY() << '\n';
    cout << "pb->Base::sum() on Derived_Junior (bypass virtual) = " << pb->Base::sum() << '\n';
    pb->setX(10); // setters from Base work through the pointer
    cout << "after pb->setX(10): j.getX()=" << j.getX() << " j.sum()=" << j.sum() << '\n';
    // pb->getZ();  // error: Base has no member getZ
    // pb->getM();  // error: Base has no member getM
    // pb->y;       // error: y is protected

    cout << "\n===== Derived* pointing to each child object =====\n";
    Derived *pd = &d;
    cout << "pd -> Derived:        sum=" << pd->sum() << " z=" << pd->getZ() << '\n';
    pd = &j;
    cout << "pd -> Derived_Junior: sum=" << pd->sum() << " z=" << pd->getZ() << '\n';
    cout << "pd->Derived::sum() on Derived_Junior (bypass virtual) = " << pd->Derived::sum() << '\n';
    // pd->getM();  // error: Derived has no member getM
    // pd = &b;     // error: cannot convert Base* to Derived*

    cout << "\n";
    return 0;
}