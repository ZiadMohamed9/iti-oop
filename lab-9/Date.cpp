/*
4- Class date:
===============

	Write "date class":
		- Constructors
		- PrintDate()  // Day/Moth/Year

	
	apply operator overloading for:
	
	int operator-(date);			//diff = d2 - d3;
	date operator+(int);			//d1 = d2 + 10;
	date operator++(); //Prefix		//d1= ++d2;
	date operator++(int); //Postfix		//d1= d2++;
	void operator=(date); 		 	//d1 = d2;

	bool operator==(date);			//if(d1==d2);

	operator int(); //casting operator	//int x= (int)d1;
	// Note: No return type for the casting operator,
	// because it automatically returns the type you are casting to.

	int operator [] (char ch);		//int day=d1['d'];  //int month=d1['m'];  //int year=d1['y'];
*/
#include <iostream>
#include <cctype>

using namespace std;

class Date
{
private:
    int day, month, year;

    static bool isLeap(int y)
    {
        return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0;
    }

    static int daysInMonth(int m, int y)
    {
        static const int dim[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        return (m == 2 && isLeap(y)) ? 29 : dim[m - 1];
    }

    static bool isValid(int d, int m, int y)
    {
        return m >= 1 && m <= 12 && d >= 1 && d <= daysInMonth(m, y);
    }

    // Days since 1/1/1970 (negative before it). Proleptic Gregorian calendar.
    int toDays() const
    {
        int y = year - (month <= 2);
        int era = (y >= 0 ? y : y - 399) / 400;
        int yoe = y - era * 400;
        int doy = (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
        int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + doe - 719468;
    }

    // Sets this date from a day count since 1/1/1970.
    void fromDays(int z)
    {
        z += 719468;
        int era = (z >= 0 ? z : z - 146096) / 146097;
        int doe = z - era * 146097;
        int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
        int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
        int mp = (5 * doy + 2) / 153;

        this->day = doy - (153 * mp + 2) / 5 + 1;
        this->month = mp < 10 ? mp + 3 : mp - 9;
        this->year = yoe + era * 400 + (this->month <= 2);
    }

public:
    // Constructors
    Date() : day(1), month(1), year(1970)
    {
    }

    Date(int d, int m, int y)
    {
        if (isValid(d, m, y))
        {
            this->day = d;
            this->month = m;
            this->year = y;
        }
        else
        {
            cout << "Invalid date " << d << "/" << m << "/" << y
                 << ", using 1/1/1970" << endl;
            this->day = 1;
            this->month = 1;
            this->year = 1970;
        }
    }

    void PrintDate() const
    {
        cout << day << "/" << month << "/" << year << endl;
    }

    // diff = d2 - d3;   (difference in days)
    int operator-(const Date &d) const
    {
        return this->toDays() - d.toDays();
    }

    // d1 = d2 + 10;   (add days)
    Date operator+(int n) const
    {
        Date res(*this);
        res.fromDays(this->toDays() + n);
        return res;
    }

    // d1 = ++d2;   (prefix)
    Date &operator++()
    {
        this->fromDays(this->toDays() + 1);
        return *this;
    }

    // d1 = d2++;   (postfix)
    Date operator++(int)
    {
        Date old(*this);
        this->fromDays(this->toDays() + 1);
        return old;
    }

    // d1 = d2;
    Date &operator=(const Date &d)
    {
        this->day = d.day;
        this->month = d.month;
        this->year = d.year;
        return *this;
    }

    // if (d1 == d2)
    bool operator==(const Date &d) const
    {
        return day == d.day && month == d.month && year == d.year;
    }

    // int x = (int)d1;   (days since 1/1/1970)
    operator int() const
    {
        return this->toDays();
    }

    // int day = d1['d'];  int month = d1['m'];  int year = d1['y'];
    int operator[](char ch) const
    {
        switch (tolower(ch))
        {
        case 'd':
            return day;
        case 'm':
            return month;
        case 'y':
            return year;
        default:
            cout << "Invalid index, use 'd', 'm' or 'y'" << endl;
            return 0;
        }
    }
};

int main()
{
    Date d1(28, 2, 2024), d2(25, 12, 2026), d3;

    cout << "d1 = ";
    d1.PrintDate();
    cout << "d2 = ";
    d2.PrintDate();
    cout << "d3 (default) = ";
    d3.PrintDate();

    // operator-
    int diff = d2 - d1;
    cout << "\nd2 - d1 = " << diff << " days" << endl;

    // operator+
    cout << "d1 + 2 = ";
    (d1 + 2).PrintDate(); // crosses Feb 29 (2024 is a leap year)
    cout << "d2 + 10 = ";
    (d2 + 10).PrintDate();
    cout << "d2 + 365 = ";
    (d2 + 365).PrintDate();

    // prefix / postfix ++
    Date e(31, 12, 2026), f;
    f = ++e;
    cout << "\nAfter f = ++e:  e = ";
    e.PrintDate();
    cout << "                f = ";
    f.PrintDate();

    Date g(28, 2, 2025), h;
    h = g++;
    cout << "After h = g++:  g = ";
    g.PrintDate();
    cout << "                h = ";
    h.PrintDate();

    // operator= and operator==
    Date k;
    k = d2;
    cout << "\nk = d2:  k == d2 ? " << (k == d2) << ",  k == d1 ? " << (k == d1) << endl;

    // casting
    int x = (int)d1;
    cout << "(int)d1 = " << x << "  (days since 1/1/1970)" << endl;
    cout << "(int)d3 = " << (int)d3 << endl;

    // operator[]
    cout << "\nd2: day = " << d2['d'] << ", month = " << d2['m'] << ", year = " << d2['y'] << endl;

    // invalid date
    Date bad(31, 4, 2025);

    return 0;
}