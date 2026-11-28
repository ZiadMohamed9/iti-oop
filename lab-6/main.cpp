#include <iostream>
#include <cstdlib>
#include <ctime>
#include "../console_utils.h"

using namespace std;
using namespace console;

/*
1) int* IncrementArray()
	- declare Array inside this function, read data from user and increment each value by 10.
	- try to return fixed Array first, see what happened.
	- then rerun dynamically allocated array.
*/
const int SIZE = 5;

int* IncrementArrayFixed() {
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
		cout << "Enter value for element " << i + 1 << ": ";
        cin >> arr[i];
        arr[i] += 10;
    }
    return arr;
}

int* IncrementArrayDynamic() {
    int* arr = new int[SIZE];
    for (int i = 0; i < SIZE; i++) {
		cout << "Enter value for element " << i + 1 << ": ";
        cin >> arr[i];
        arr[i] += 10;
    }
    return arr;
}

void q1(bool isDynamic) {
	clearScreen();

	int* arr;
	if (isDynamic) {
		arr = IncrementArrayDynamic();
	} else {
		arr = IncrementArrayFixed();
	}

	cout << "Incremented Array: ";
	for (int i = 0; i < SIZE; i++) {
		cout << arr[i] << " ";
	}
	cout << endl;

	if (isDynamic) {
		delete[] arr;
	}
}

// ---------------------------------------------------------------- //

/*
3) Re-Write day3_Program that calculate sum of student degrees, and average of each subject, but ask the user for students and subject numbers. (Dynamic Allocation of 2D Array - Pointer to Pointer)
*/
void q3() {
	clearScreen();
	srand(time(0));
	
	int students, subjects;
	cout << "\n\nEnter number of students: ";
	cin >> students;
	cout << "\n\nEnter number of subjects: ";
	cin >> subjects;

	// Dynamically allocate 2D array
	double** degrees = new double*[students];
	for (int i = 0; i < students; ++i) 
	{
		degrees[i] = new double[subjects];
		for (int j = 0; j < subjects; ++j) 
		{
			degrees[i][j] = rand() % 10;
		}
	}

	// Calculate sum of students degrees and each subject average
	int degreesTotal[students] = {0};
	int avgDegrees[subjects] = {0};
	for (int i = 0; i < students; i++)
	{
		for (int j = 0; j < subjects; j++)
		{
			degreesTotal[i] += degrees[i][j];
			avgDegrees[j] += degrees[i][j];
		}
	}

	cout << "\nGenerated 2D Array:\n";
	for (int i = 0; i < students; i++)
	{
		for (int j = 0; j < subjects; j++)
		{
			cout << degrees[i][j] << " ";
		}
		cout << endl;
	}

	cout << "\nSum of each row(students):\n";
	for (int i = 0; i < students; i++)
	{
		cout << "Row " << i + 1 << ": " << degreesTotal[i] << endl;
	}

	cout << "\nAverage of each column(subjects):\n";
	for (int j = 0; j < subjects; j++)
	{
		cout << "Column " << j + 1 << ": " << (double)avgDegrees[j] / students << endl;
	}

	// Deallocate memory
	for (int i = 0; i < students; ++i) {
		delete[] degrees[i];
	}
	delete[] degrees;
}

// ---------------------------------------------------------------- //

/*
4) Complex Class:

	- member data: real , img
	- member functions: setters & getters
	- Standalone functions:
		Complex Add(Complex C1, Complex C2);  
		Complex Subtract(Complex C1, Complex C2);  
		void print(Complex C);   // C = 5+3i

	- try to re-write Add function to be member function:
		Complex Add(Complex C);  
 
	
	- Check different cases of print:

		real = 5, img = 3  // C1 = 5+3i

		real = 5, img = -3  //wrong: C1 = 5 + -3i   ==> correct: C1 = 5-3i

		real = 5, img = 0  // wrong: C1 = 5 + 0i   ==> correct: C1 = 5

		real = 0, img = 3  // wrong: C1 = 0 + 3i   ==> correct: C1 = 3i

		real = 0, img = 0  // wrong: C1 = 0 + 0i   ==> correct: C1 = 0
*/
class Complex
{
	private:
		int real, img;

	public:
		int getReal()
		{
			return real;
		}

		int getImg()
		{
			return img;
		}

		void setReal(int real)
		{
			this->real = real;
		}

		void setImg(int img)
		{
			this->img = img;
		}

		Complex Add(Complex c)
		{
			int real = getReal() + c.getReal();
			int img = getImg() + c.getImg();

			Complex c3;
			c3.setReal(real);
			c3.setImg(img);

			return c3;
		}

};

Complex Add(Complex c1, Complex c2)
{
	int real = c1.getReal() + c2.getReal();
	int img = c1.getImg() + c2.getImg();

	Complex c3;
	c3.setReal(real);
	c3.setImg(img);

	return c3;
}

Complex Subtract(Complex c1, Complex c2)
{
	int real = c1.getReal() - c2.getReal();
	int img = c1.getImg() - c2.getImg();

	Complex c3;
	c3.setReal(real);
	c3.setImg(img);

	return c3;
}

void print(Complex c)
{
	int real = c.getReal();
	int img = c.getImg();

	cout << "C = ";

	if (real == 0 && img == 0) cout << 0;
	else
	{
		if (real != 0) cout << real;
		
		if (img != 0)
		{
			if (img > 0) cout << "+";
			else cout << "-";

			cout << img << "i";
		}
	}
	
}

// ---------------------------------------------------------------- //

/*
5) Continue Line Editor, make its width dynamic "dynamic allocation using (new)", 
   Update your single line editor to add "delete" & "backspace".
*/
const int ROW = 5;      // row where the line is edited
const int START_X = 2;  // column where the text starts (after the "> " prompt)

// Redraw the line and put the cursor at its position
void draw(char* line, int pos) {
    printAt(START_X, ROW, line);
    cout << ' ';                    // wipe the one char left behind by a delete
    gotoxy(START_X + pos, ROW);
}

void singleLineEditor()
{
    int cap = 16;                   // current capacity, grows on demand
    char* line = new char[cap];
    line[0] = '\0';
    int len = 0;
    int pos = 0;
    bool accepted = false;

    clearScreen();
    printAt(0, 2, "Single Line Editor");
    printAt(0, 3, "Left/Right, Home, End, Backspace | Enter = accept | Esc = cancel");
    printAt(0, ROW, "> ");
    draw(line, pos);

    while (true) {
        int ch = getch();

        if (ch == '\n' || ch == '\r') {
            accepted = true;
            break;
        }

        if (ch == -1) break;

        if (ch == 27) {
            int next = getch();

            if (next != '[' && next != 'O')
                break;

            int code = getch();

            if (code == 'C' && pos < len)               // right
                pos++;
            else if (code == 'D' && pos > 0)            //left
                pos--;
            else if (code == 'H')                       // home
                pos = 0;
            else if (code == 'F')                       // end
                pos = len;
			else if (code == '3') {                       // delete
				getch();
				if (pos < len) {
					for (int i = pos; i < len; ++i)
						line[i] = line[i + 1];
					len--;
				}
			} 
        } else if (ch == 127 || ch == 8) {              // backspace
            if (pos == 0) continue;
            for (int i = pos; i <= len; ++i) {
                line[i - 1] = line[i];
            }
            len--;
            pos--;
        } else if (ch >= 32 && ch < 127) {
            if (len + 1 >= cap) {                           // grow (double)
                int newCap = cap * 2;
                char* bigger = new char[newCap];
                for (int i = 0; i <= len; ++i)
                    bigger[i] = line[i];
                delete[] line;
                line = bigger;
                cap = newCap;
            }
            for (int i = len; i >= pos; --i)                // shift right
                line[i + 1] = line[i];
            line[pos] = ch;
            len++;
            pos++;
        }

        draw(line, pos);
    }

    gotoxy(0, ROW + 2);
    if (accepted)
        cout << "You entered: " << line << endl;
    else
        cout << "Cancelled." << endl;
}

// ---------------------------------------------------------------- //

/*
6) Try to implement --jagged array-- on Day3 Assignment Using Pointers:
 (each student may have number of subjects different than the others). 
*/
void jagged()
{
	clearScreen();
	srand(time(0));

	int rows = rand() % 10 + 1;
    cout << "\nNumber of rows: " << rows << endl;

    int** jag = new int*[rows];       // array of row pointers
    int* sizes = new int[rows];      // length of each row

    // allocate + fill
    for (int i = 0; i < rows; ++i) {
        sizes[i] = rand() % 10 + 1;
        jag[i] = new int[sizes[i]];
		cout << "\nSize of row " << i << ": " << sizes[i];
        for (int j = 0; j < sizes[i]; ++j) {
            jag[i][j] = rand() % 10;
        }
    }

    // print
    cout << "\n\nJagged array:\n";
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < sizes[i]; ++j)
            cout << jag[i][j] << ' ';
        cout << '\n';
    }

    // free: rows first, then the pointer array, then sizes
    for (int i = 0; i < rows; ++i)
        delete[] jag[i];
    delete[] jag;
    delete[] sizes;

	int again;
	cout << "\nWanna try again?\n1-yes 0-no" << endl;
	cin >> again;
	if (again == 1) jagged();
}

int main()
{
	jagged();

	return 0;
}