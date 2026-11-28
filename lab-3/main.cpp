#include <iostream>
#include <cstdlib>
#include <ctime>
#include <ncurses.h>
#include <string>
#include "console.h"
using namespace std;

// 1- Program to find the minimum & maximum value of array elements. (Min_Max Array)
void q1()
{
    int again;
    do
    {
        clrscr();
        srand(time(0));

        int n;
        cout << "Enter the size of the array: ";
        while (!(cin >> n) || n <= 0 || n > 100)
        {
            cout << "Invalid input. Please enter a number between 1 and 100: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        int a[n];
        for (int i = 0; i < n; i++)
        {
            a[i] = rand() % 100;
        }

        int mn = a[0]; int mx = a[0];
        for (int i = 1; i < n; i++)
        {
            if (a[i] < mn) 
                mn = a[i];
            else if (a[i] > mx) 
                mx = a[i];
        }

        cout << "\nGenerated Array: ";
        for (int i = 0; i < n; i++)
        {
            cout << a[i] << " ";
        }

        cout << "\nMin: " << mn << "\nMax: " << mx;

        cout << "\nDo you want to try again? (1 for yes, 0 for no): ";
        cin >> again;
    } while (again == 1);
}

// 2- Program to Calculate "Sum of each row" , "Average of each column" in a 2D Array. (3 std, 4 subjects)
void q2()
{
    int again;
    do
    {
        clrscr();
        srand(time(0));

        int rows = 3, cols = 4;
        int arr[rows][cols];

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                arr[i][j] = rand() % 10;
            }
        }

        int rowSum[rows] = {0};
        int colSum[cols] = {0};
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                rowSum[i] += arr[i][j];
                colSum[j] += arr[i][j];
            }
        }

        // 1 2 3 4
        // 5 6 7 8
        // 9 0 1 2

        // int colSum[cols] = {0};
        // for (int j = 0; j < cols; j++)
        // {
        //     for (int i = 0; i < rows; i++)
        //     {
        //         colSum[j] += arr[i][j];
        //     }
        // }

        cout << "\nGenerated 2D Array:\n";
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << arr[i][j] << " ";
            }
            cout << endl;
        }

        cout << "Sum of each row(students):\n";
        for (int i = 0; i < rows; i++)
        {
            cout << "Row " << i + 1 << ": " << rowSum[i] << endl;
        }

        cout << "Average of each column(subjects):\n";
        for (int j = 0; j < cols; j++)
        {
            cout << "Column " << j + 1 << ": " << (double)colSum[j] / rows << endl;
        }

        cout << "\nDo you want to try again? (1 for yes, 0 for no): ";
        cin >> again;
    } while (again == 1);
}

// 3- Program to add two matrix and put the result in a third one, then print the result.
void q3()
{
    int again;
    do
    {
        clrscr();
        srand(time(0));

        int rows, cols;
        while (true)
        {
            cout << "Enter the number of rows (1-10): ";
            if (cin >> rows && rows > 0 && rows <= 10)
                break;
            else
            {
                cout << "Invalid input. Please enter a number between 1 and 10.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }

        while (true)
        {
            cout << "Enter the number of columns (1-10): ";
            if (cin >> cols && cols > 0 && cols <= 10)
                break;
            else
            {
                cout << "Invalid input. Please enter a number between 1 and 10.\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }

        int matrix1[rows][cols], matrix2[rows][cols], result[rows][cols];

        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                matrix1[i][j] = rand() % 10;
                matrix2[i][j] = rand() % 10;
                result[i][j] = matrix1[i][j] + matrix2[i][j];
            }
        }

        cout << "Matrix 1:\n";
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << matrix1[i][j] << " ";
            }
            cout << endl;
        }

        cout << "Matrix 2:\n";
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << matrix2[i][j] << " ";
            }
            cout << endl;
        }

        cout << "Resultant Matrix (Sum):\n";
        for (int i = 0; i < rows; i++)
        {
            for (int j = 0; j < cols; j++)
            {
                cout << result[i][j] << " ";
            }
            cout << endl;
        }

        cout << "\nDo you want to try again? (1 for yes, 0 for no): ";
        cin >> again;
    } while (again == 1);
}

// 4- Program to take char and displays if it is "Normal or Extended key" along with its Ascii value.
void q4()
{
    initscr();
    keypad(stdscr, TRUE);
    noecho();
    set_escdelay(25);

    int again;
    do {
        clear();
        printw("Press a key: ");
        int ch = getch();

        if (ch > 255)
            printw("\nExtended key, code: %d", ch);
        else
            printw("\nNormal key, ASCII: %d", ch);

        printw("\n\nEnter = try again, Esc = exit");
        do {
            again = getch();
        } while (again != 10 && again != KEY_ENTER && again != 27);

    } while (again != 27);

    endwin();
}

// 5- Highlight Menu: New Colored Menu "with Arrows"
void q5()
{
    string items[3] = {"New", "Display", "Exit"};
    int sel = 0;

    initscr();
    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);
    start_color();
    init_pair(1, COLOR_GREEN, COLOR_BLACK);  // normal item
    init_pair(2, COLOR_BLACK, COLOR_WHITE);  // highlighted item

    while (true) {
        clear();
        for (int i = 0; i < 3; i++) {
            int pair = (i == sel) ? 2 : 1;
            attron(COLOR_PAIR(pair));
            printw("%s\n", items[i].c_str());
            attroff(COLOR_PAIR(pair));
        }

        int ch = getch();
        if (ch == KEY_UP) sel = (sel + 2) % 3;
        else if (ch == KEY_DOWN) sel = (sel + 1) % 3;
        else if (ch == 10 || ch == KEY_ENTER) {
            if (sel == 2) break;
            clear();
            printw("\nYou chose: %s", items[sel].c_str());
            getch();
        }
    }
    endwin();
}

// 6- Program to Find the Frequency of each Character in a String
void q6()
{
    int again;
    do
    {
        clrscr();
        string str;
        cout << "Enter a string: ";
        cin.ignore();
        getline(cin, str);

        int freq[256] = {0};
        for (char c : str)
        {
            freq[(unsigned char)c]++;
        }

        cout << "Character frequencies:\n";
        for (int i = 0; i < 256; i++)
        {
            if (freq[i] > 0)
            {
                cout << "'" << (char)i << "' : " << freq[i] << endl;
            }
        }

        cout << "\nDo you want to try again? (1 for yes, 0 for no): ";
        cin >> again;
    } while (again == 1);
}

// 7- Program to Remove all Characters in a String Except Alphabet
void q7()
{
    int again;
    do
    {
        clrscr();
        string str;
        cout << "Enter a string: ";
        cin.ignore();
        getline(cin, str);

        string result;
        for (char c : str)
        {
            if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
            {
                result += c;
            }
        }

        cout << "String after removing non-alphabet characters: " << result << endl;

        cout << "\nDo you want to try again? (1 for yes, 0 for no): ";
        cin >> again;
    } while (again == 1);
}

// 8- Program to Find the Length of a String "without Using strlen() or size()"
void q8()
{
    int again;
    do
    {
        clrscr();
        string str;
        cout << "Enter a string: ";
        cin.ignore();
        getline(cin, str);

        int length = 0;
        for (char c : str)
        {
            length++;
        }

        cout << "Length of the string: " << length << endl;

        cout << "\nDo you want to try again? (1 for yes, 0 for no): ";
        cin >> again;
    } while (again == 1);
}

// 9- try to implement jagged-Array (without using pointers)
void q9()
{
    int again;
    do
    {
        clrscr();
        srand(time(0));

        int jagged [5][5] = {0}; // Initialize all elements to 0

        for (int i = 0; i < 5; i++)
        {
            int cols = rand() % 5 + 1; // Random number of columns between 1 and 5
            for (int j = 0; j < cols; j++)
            {
                jagged[i][j] = rand() % 10; // Fill with random values
            }
        }

        cout << "Jagged Array:\n";
        for (int i = 0; i < 5; i++)
        {
            cout << "Row " << i + 1 << ": ";
            for (int j = 0; j < 5; j++)
            {
                if (jagged[i][j] != 0) // Only print non-zero values
                    cout << jagged[i][j] << " ";
            }
            cout << endl;
        }

        cout << "\nDo you want to try again? (1 for yes, 0 for no): ";
        cin >> again;
    } while (again == 1);
}

int main()
{
    int choice;
    do
    {
        clrscr();
        cout << "\nMenu:\n";
        cout << "1. Min_Max Array\n";
        cout << "2. Sum of each row & Average of each column in 2D Array\n";
        cout << "3. Add two matrices\n";
        cout << "4. Normal or Extended key detection\n";
        cout << "5. Highlight Menu with Arrows\n";
        cout << "6. Frequency of each Character in a String\n";
        cout << "7. Remove all Characters Except Alphabet in a String\n";
        cout << "8. Length of a String without strlen() or size()\n";
        cout << "9. Jagged Array Implementation\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: q1(); break;
            case 2: q2(); break;
            case 3: q3(); break;
            case 4: q4(); break;
            case 5: q5(); break;
            case 6: q6(); break;
            case 7: q7(); break;
            case 8: q8(); break;
            case 9: q9(); break;
            case 0: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice, please try again.\n"; break;
        }
    } while (choice != 0);
}