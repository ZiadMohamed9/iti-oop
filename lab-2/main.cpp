#include <iostream>
#include "console.h"
using namespace std;

// 1- Receive numbers from the user, exit when the sum exceeds 100
void q1() {
    int choice;
    do {
        clrscr();
        int sum = 0, n;
        while (sum <= 100) {
            cout << "Enter a number: ";
            cin >> n;
            sum += n;
            cout << "Current sum = " << sum << endl;
        }
        cout << "Sum exceeded 100. Exiting.\n";
        cout << "Do you want to try again? (1-Yes, 0-No): ";
        cin >> choice;
    } while (choice == 1);
}

// 2- Simple menu with 3 choices
void q2() {
    int choice;
    do {
        cout << "\n--- Menu ---\n"
             << "1. Add two numbers\n"
             << "2. Check even / odd\n"
             << "3. Back to main menu\n"
             << "Choice: ";
        cin >> choice;
        clrscr();
        switch (choice) {
            case 1: {
                double a, b;
                cout << "Enter two numbers: ";
                cin >> a >> b;
                cout << "Sum = " << a + b << endl;
                break;
            }
            case 2: {
                int x;
                cout << "Enter a number: ";
                cin >> x;
                cout << x << (x % 2 == 0 ? " is even" : " is odd") << endl;
                break;
            }
            case 3:
                cout << "Leaving menu.\n";
                break;
            default:
                cout << "Invalid choice, try again.\n";
        }
    } while (choice != 3);
}

// 3- Magic Box (odd-order magic square: every row, column and diagonal
//    adds up to the same value). Uses the Siamese method.
void q3() {
    char again;
    do {
        clrscr();
        int n = 0;
        while (true) {
            cout << "Enter an odd size (e.g. 3, 5, 7): ";
            if (cin >> n && n > 0 && n % 2 == 1) break;
            cout << "Size must be a positive odd number.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
 
        // layout: width of the biggest number decides the column spacing
        int w = 1;
        for (int t = n * n; t >= 10; t /= 10) w++;
        int colStep = w + 2;
        int rowStep = (n <= 9) ? 2 : 1;      // tighter rows for big boxes
        int left = 4, top = 2;
        int delay = 2000 / (n * n);          // whole animation takes ~2 seconds
        if (delay > 200) delay = 200;
 
        clrscr();
        gotoxy(left, 0);
        cout << "Magic box " << n << "x" << n;
 
        int r = 0, c = n / 2;
        for (int k = 1; k <= n * n; k++) {
            SetColor(k % 6 + 9);             // bright colors 9..14
            gotoxy(left + c * colStep, top + r * rowStep);
            cout << k << flush;
            Sleep(delay);
 
            if (k % n == 0) {
                r = (r + 1) % n;             // blocked: step down
            } else {
                r = (r - 1 + n) % n;         // up
                c = (c + 1) % n;             // right
            }
        }
        resetcolor();
 
        gotoxy(0, top + (n - 1) * rowStep + 2);
        cout << "Each row/column/diagonal sums to " << n * (n * n + 1) / 2 << endl;
 
        // keep asking until the answer is y or n
        while (true) {
            cout << "Try again with another number? (y/n): ";
            if (!(cin >> again)) return;
            cin.ignore(10000, '\n');
            if (again == 'y' || again == 'Y' || again == 'n' || again == 'N') break;
            cout << "Please type y or n.\n";
        }
    } while (again == 'y' || again == 'Y');
}

// 4- Largest of three numbers
void q4() {
    int choice;
    do {
        clrscr();
        double a, b, c;
        cout << "Enter three numbers: ";
        cin >> a >> b >> c;
        double largest = a;
        if (b > largest) largest = b;
        if (c > largest) largest = c;
        cout << "Largest = " << largest << endl;
        cout << "Do you want to check another set? (1-Yes, 0-No): ";
        cin >> choice;
    } while (choice == 1);
}

// 5- Multiplication table: 1*3=3, 2*3=6, ...
void q5() {
    int choice;
    do {
        clrscr();
        int n;
        cout << "Enter a number for multiplication table: ";
        cin >> n;
        for (int i = 1; i <= 10; i++) {
            cout << i << " * " << n << " = " << i * n << endl;
        }
        cout << "Do you want to see another table? (1-Yes, 0-No): ";
        cin >> choice;
    } while (choice == 1);
}

// 6- Check whether a character is an alphabet
void q6() {
    int choice;
    do {
        clrscr();
        char ch;
        cout << "Enter a character: ";
        cin >> ch;
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            cout << ch << " is an alphabet.\n";
        } else {
            cout << ch << " is not an alphabet.\n";
        }
        cout << "Do you want to check another character? (1-Yes, 0-No): ";
        cin >> choice;
    } while (choice == 1);
}

// 7- Count alphabets and words in a sentence (no std::string, char array only)
void q7() {
    int choice;
    do {
        clrscr();
        cout << "Enter a sentence: ";
        cin.ignore(10000, '\n');           // discard the leftover newline from the menu
    
        int letters = 0, words = 0;
        bool inWord = false;               // are we currently inside a word?
        char ch;
        while (cin.get(ch) && ch != '\n') {
            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))
                letters++;
            if (ch == ' ' || ch == '\t') {
                inWord = false;            // a space ends the current word
            } else if (!inWord) {
                inWord = true;             // first non-space char of a new word
                words++;
            }
        }
        cout << "Alphabets: " << letters << "\nWords: " << words << endl;
        cout << "Do you want to analyze another sentence? (1-Yes, 0-No): ";
        cin >> choice;
    } while (choice == 1);
}

int main() {
    int choice;
    do {
        clrscr();
        cout << "\n===== Main Menu =====\n"
             << "1. Sum until > 100\n"
             << "2. Simple menu\n"
             << "3. Magic box\n"
             << "4. Largest of three\n"
             << "5. Multiplication table\n"
             << "6. Is alphabet?\n"
             << "7. Count alphabets & words\n"
             << "0. Exit\n"
             << "Choice: ";
        cin >> choice;
        switch (choice) {
            case 1: q1(); break;
            case 2: q2(); break;
            case 3: q3(); break;
            case 4: q4(); break;
            case 5: q5(); break;
            case 6: q6(); break;
            case 7: q7(); break;
            case 0: cout << "Bye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}