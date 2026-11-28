#include <iostream>
#include "../console_utils.h"
#include <string>
#include <cstring>

using namespace std;
using namespace console;

/*
1) Program to swap 2 integer values. (3 Versions of Swap function:
	- Pass by Value
 	- Pass by Address
 	- Pass by Reference
*/

void swapByValue(int a, int b)
{
    int temp = a;
    a = b;
    b = temp;
    cout << "  Inside swapByValue:   a = " << a << ", b = " << b << endl;
}

void swapByAddress(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void swapByReference(int& a, int& b)
{
    int temp = a;
    a = b;
    b = temp;
}

void q1()
{
    int again;
    do
    {
        clearScreen();

        cout << "\n\nEnter 2 integer values: ";
        int x, y;
        cin >> x >> y;

        cout << "\n\nBefore swapping: x = " << x << ", y = " << y << endl;
        cout << "\nSwapping by Value..." << endl;
        swapByValue(x, y);
        cout << "After swapping by Value: x = " << x << ", y = " << y << endl;

        cout << "\n\nBefore swapping: x = " << x << ", y = " << y << endl;
        cout << "\nSwapping by Address..." << endl;
        swapByAddress(&x, &y);
        cout << "After swapping by Address: x = " << x << ", y = " << y << endl;

        cout << "\n\nBefore swapping: x = " << x << ", y = " << y << endl;
        cout << "\nSwapping by Reference..." << endl;
        swapByReference(x, y);
        cout << "After swapping by Reference: x = " << x << ", y = " << y << endl;

        cout << "\nDo you want to try again? (1 for Yes, 0 for No): ";
        cin >> again;
    } while (again == 1);
}


/*
2) SumArray Program: 
	- Function take an array of integers as input, print array values and then return sum of array elements.
	- In main: read array data from user
	- Input and Print Array using pointers
 	- Try to use "Array Notation while reading data" and "Pointer notation while printing data"
*/

int sumArray(int* arr, int size)
{
    int sum = 0;
    cout << "\nArray values: ";
    for (int i = 0; i < size; ++i)
    {
        cout << *(arr + i) << " ";
        sum += *(arr + i);
    }
    return sum;
}

void q2()
{
    int again;
    do
    {
        clearScreen();

        cout << "\n\nEnter the size of the array: ";
        int size;
        cin >> size;

        int* arr = new int[size];

        cout << "\nEnter " << size << " integer values:\n";
        for (int i = 0; i < size; ++i)
        {
            cin >> arr[i];
        }

        int sum = sumArray(arr, size);
        cout << "\nSum of array elements: " << sum << endl;

        delete[] arr;

        cout << "\nDo you want to try again? (1 for Yes, 0 for No): ";
        cin >> again;
    } while (again == 1);
}

/*
3)  Return Multiple values from function "Using Pass By Address":
void Calculate(int X, int Y, int* SumPtr, int* SubPtr, int* MultipPtr, int* DivPtr);
*/
void Calculate(int X, int Y, int* SumPtr, int* SubPtr, int* MultipPtr, int* DivPtr)
{
    *SumPtr = X + Y;
    *SubPtr = X - Y;
    *MultipPtr = X * Y;

    (Y != 0) ? *DivPtr = X / Y : *DivPtr = 0;
}

void q3()
{
    int again;
    do
    {
        clearScreen();

        cout << "\n\nEnter 2 integer values: ";
        int x, y;
        cin >> x >> y;

        int sum, sub, multip, div;
        Calculate(x, y, &sum, &sub, &multip, &div);

        cout << "\nResults:\n";
        cout << "Sum: " << sum << endl;
        cout << "Subtraction: " << sub << endl;
        cout << "Multiplication: " << multip << endl;
        cout << "Division: " << div << endl;

        cout << "\nDo you want to try again? (1 for Yes, 0 for No): ";
        cin >> again;
    } while (again == 1);
}

/*
4) Single Line Editor... ( -> , <- , Home , End, Enter , Esc )
    -> Move cursor right
    <- Move cursor left
    Home Move cursor to the beginning of the line
    End Move cursor to the end of the line
    Enter Accept the line, print and exit the editor
    Esc Exit the editor without accepting the line
*/
const int ROW = 5;      // row where the line is edited
const int START_X = 2;  // column where the text starts (after the "> " prompt)

// Redraw the line and put the cursor at its position
void draw(const char line[], int pos) {
    printAt(START_X, ROW, line);
    cout << ' ';                    // wipe the one char left behind by a delete
    gotoxy(START_X + pos, ROW);
}


void singleLineEditor()
{
    char line[100] = {'\0'};
    int pos = 0;
    bool accepted = false;

    clearScreen();
    printAt(0, 2, "Single Line Editor");
    printAt(0, 3, "Left/Right, Home, End, Backspace | Enter = accept | Esc = cancel");
    printAt(0, ROW, "> ");
    draw(line, pos);
    int len = 0;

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

            if (code == 'C' && pos < len)
                pos++;
            else if (code == 'D' && pos > 0)
                pos--;
            else if (code == 'H')  // sdkjbskdjbgg
                pos = 0;
            else if (code == 'F')
                pos = len;
        } else if (ch == 127 || ch == 8) {
            if (pos == 0) continue;
            for (int i = pos; i <= len; ++i) {
                line[i - 1] = line[i];
            }
            len--;
            pos--;
        } else if (ch >= 32 && ch <= 126) {
            if (len >= sizeof(line) - 1) continue;

            line[pos] = ch;
            pos++;

            if (pos > len) {
                line[pos] = '\0';
                len++;
            }
        }

        draw(line, pos);
    }

    gotoxy(0, ROW + 2);
    if (accepted)
        cout << "You entered: " << line << endl;
    else
        cout << "Cancelled." << endl;
}

void q4()
{
    int again;
    do
    {
        singleLineEditor();

        cout << "\nDo you want to try again? (1 for Yes, 0 for No): ";
        cin >> again;
    } while (again == 1);
}

int main()
{
    q4();
    return 0;
}