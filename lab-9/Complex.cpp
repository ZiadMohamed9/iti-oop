/*
    2- Modify Class Complex:
    =========================

    - Overload the following Operators for Complex class:

    C3 = C1 - C2;

    C3 = 7 - C2;

    C3 = C2 - 7;

    C1-=C2;

    C2=--C1;

    C2 = C1--; 

    C1 == C2

    C1 != C2

    C1 > C2,  C1 >= C2,

    C1 < C2, C1 <= C2,  

    (int) C1

    cout<< C1['R']
*/
#include <iostream>

using namespace std;

class Complex
{
private:
    int real, img;

public:
    // Constructors
    Complex() : real(0), img(0)
    {
        // cout << "Constructor: 1" << endl;
    }

    Complex(int r, int i)
    {
        this->real = r;
        this->img = i;

        // cout << "Constructor: 2" << endl;
    }

    Complex(int n)
    {
        this->real = this->img = n;

        // cout << "Constructor: 3" << endl;
    }

    Complex(const Complex &o)
    {
        this->real = o.real;
        this->img = o.img;

        // cout << "Copy Constructor" << endl;
    }

    // Setters & Getters
    int getReal() const
    {
        return real;
    }

    int getImg() const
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

    Complex AddComplex(const Complex &c);

    Complex SubComplex(const Complex &c);

    void PrintComplex();

    Complex operator-(const Complex &c)
    {
        return Complex(this->real - c.real, this->img - c.img);
    }

    Complex operator-(int n)
    {
        return Complex(this->real - n, this->img);
    }

    Complex &operator-=(const Complex &c)
    {
        this->real -= c.real;
        this->img -= c.img;

        return *this;
    }

    Complex &operator--()
    {
        real--;
        img--;
        return *this;
    }

    Complex operator--(int)
    {
        Complex old(real, img);
        real--;
        img--;
        return old;
    }

    bool operator==(const Complex &c) const
    {
        return this->real == c.real && this->img == c.img;
    }

    bool operator!=(const Complex &c) const
    {
        return !(*this == c);
    }

    bool operator>(const Complex &c) const
    {
        return this->norm() > c.norm();
    }

    bool operator>=(const Complex &c) const
    {
        return this->norm() >= c.norm();
    }

    bool operator<(const Complex &c) const
    {
        return this->norm() < c.norm();
    }

    bool operator<=(const Complex &c) const
    {
        return this->norm() <= c.norm();
    }

    operator int() const
    {
        return this->real;
    }

    int operator[](char ch) const
    {
        switch (toupper(ch))
        {
        case 'R':
            return this->real;
        case 'I':
            return this->img;
        default:
            cout << "Invalid index, use 'R' or 'I'" << endl;
            return 0;
        }
    }

    friend ostream &operator<<(ostream &os, const Complex &c);
    friend istream &operator>>(istream &is, Complex &c);

    ~Complex()
    {
        this->real = 0;
        this->img = 0;

        // cout << "Destructor: " << "C = 0" << endl;
    }

private:
    int norm() const { return real * real + img * img; }
};

Complex Complex::AddComplex(const Complex &c)
{
    return Complex(real + c.real, img + c.img);
}

Complex Complex::SubComplex(const Complex &c)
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

Complex operator-(int n, const Complex &c)
{
    return Complex(n - c.getReal(), -c.getImg());
}

ostream &operator<<(ostream &os, const Complex &c)
{
    if (c.img == 0)
        os << c.real;
    else if (c.real == 0)
        os << c.img << "i";
    else
        os << c.real << (c.img > 0 ? "+" : "") << c.img << "i";
    return os;
}

// cin >> C1;  reads the real part, then the imaginary part
istream &operator>>(istream &is, Complex &c)
{
    is >> c.real >> c.img;
    return is;
}

// int main()
// {
//     Complex C1(3, 4), C2(5), C3;

//     C3 = C1 - C2;
//     C3.PrintComplex(); // -2-1i
//     C3 = 7 - C2;
//     C3.PrintComplex(); // 2-5i
//     C3 = C2 - 7;
//     C3.PrintComplex(); // -2+5i

//     C1 -= C2;
//     C1.PrintComplex(); // -2-1i
//     C2 = --C1;
//     C2.PrintComplex(); // -3-2i
//     C2 = C1--;
//     C2.PrintComplex(); // -3-2i, C1 = -4-3i
//     C1.PrintComplex();

//     cout << (C1 == C2) << (C1 != C2) << endl;
//     cout << (C1 > C2) << (C1 >= C2) << (C1 < C2) << (C1 <= C2) << endl;

//     cout << (int)C1 << endl;
//     cout << C1['R'] << " " << C1['I'] << endl;

//     return 0;
// }
