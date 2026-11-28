/*
    1) Class Complex:
    =================
        - member variables(real, img)
        - constructors(default, parameterized)
        - setters & getters
        - member functions: "Addcomplex, SubComplex, PrintComplex"  (use scope operator "::")
        - destructor
        - use "this" as much as you can


    try this main, count No of constructors vs No of destructors:

    void main()
    {
        Complex C1(3,4), C2(5), C3;
        C3 = C1.Addcopmlex(C2);
    }
*/
#include <iostream>

using namespace std;

class Complex
{
private:
    int real, img;

public:
    // Constructors
    Complex()
    {
        cout << "Constructor: 1" << endl;
    }

    Complex(int r, int i)
    {
        this->real = r;
        this->img = i;

        cout << "Constructor: 2" << endl;
    }

    Complex(int n)
    {
        this->real = this->img = n;

        cout << "Constructor: 3" << endl;
    }

    Complex(const Complex &o)
    {
        this->real = o.real;
        this->img = o.img;

        cout << "Copy Constructor" << endl;
    }

    // Setters & Getters
    int getReal()
    {
        return real;
    }

    int getImg()
    {
        return img;
    }

    void setReal(int r)
    {
        this->real = r;
    }

    void setImg(int i)
    {
        this->img = i;
    }

    Complex AddComplex(Complex c);

    Complex SubComplex(Complex c);

    void PrintComplex();

    ~Complex()
    {
        this->real = 0;
        this->img = 0;

        cout << "Destructor: " << "C = 0" << endl;
    }
};

Complex Complex::AddComplex(Complex c)
{
    return Complex(real + c.real, img + c.img);
}

Complex Complex::SubComplex(Complex c)
{
    return Complex(real - c.real, img - c.img);
}

void Complex::PrintComplex()
{
    int r = this->real;
    int i = this->img;

    cout << "C = ";

    if (i == 0)
        cout << r;
    else if (r == 0)
        cout << i << "i";
    else
        cout << r << (i > 0 ? "+" : "") << i << "i";
    cout << endl;
}

int main()
{
    Complex C1(3, 4), C2(5), C3;
    C3 = C1.AddComplex(C2);

    return 0;
}