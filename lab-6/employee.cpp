#include <iostream>
#include "../console_utils.h"

using namespace console;
using namespace std;

/*
2) Employee with Dynamic Allocation and Highlight Menu (allow the user to specify the size of array at runtime).
*/
struct Employee {
    int id = 0;
    string name;
    double salary = 0, bonus = 0, deduction = 0;
    bool isExisted = true;
    double netSalary() const { return salary + bonus - deduction; }
};

Employee* emps;

int lastIdx = 0; // slots used (alive + deleted). Deleted slots keep their index.
int count = 0; // alive employees count
int MAX_EMPLOYEES = 0; // max employees allowed (size of array)
 
bool IdExists(int id) {
    for (int i = 0; i < lastIdx; ++i)
        if (emps[i].isExisted && emps[i].id == id) return true;
    return false;
}

void DisplayEmployee(Employee emp)
{
    if (!emp.isExisted) {
        cout << "This employee has been deleted." << endl;
        return;
    }
    cout << "Employee ID: " << emp.id << endl;
    cout << "Employee Name: " << emp.name << endl;
    cout << "Net Salary: " << emp.netSalary() << endl;
}

Employee AddNewEmployee()
{
    if (lastIdx >= MAX_EMPLOYEES) {
        cout << "Employee list is full (" << MAX_EMPLOYEES << " max)." << endl;
        return Employee();
    }

    Employee emp;

    cout << "Enter Employee ID: ";
    while (!(cin >> emp.id) || emp.id < 0 || IdExists(emp.id))
    {
        if (cin.eof()) return Employee();
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid or duplicate ID (whole number >= 0). Try again: ";
    }

    cout << "Enter Employee Name: ";
    getline(cin, emp.name);

    cout << "Enter Employee Salary: ";
    cin >> emp.salary;

    cout << "Enter Employee Bonus: ";
    cin >> emp.bonus;

    cout << "Enter Employee Deduction: ";
    cin >> emp.deduction;

    emps[lastIdx++] = emp;
    count++; // Increment alive employees count
    return emp;
}

void DisplayAllEmployees()
{
    int shown = 0;
    for (int i = 0; i < lastIdx; ++i)
    {
        if (emps[i].isExisted)
        {
            cout << "Employee " << i << ":" << endl; // real index, so Delete/Display match
            DisplayEmployee(emps[i]);
            cout << endl;
            shown++;
        }
    }
    if (shown == 0)
        cout << "No employees to display." << endl;
}

Employee DeleteEmployee(int index)
{
    if (index < 0 || index >= lastIdx || !emps[index].isExisted)
    {
        cout << "Invalid index. No employee deleted." << endl;
        return Employee(); // Return default employee
    }

    emps[index].isExisted = false; // Mark as deleted
    count--; // Decrement alive employees count
    return emps[index];
}

void DeleteAllEmployees()
{
    for (int i = 0; i < lastIdx; ++i)
    {
        emps[i].isExisted = false; // Mark all as deleted
    }
    lastIdx = 0; // Reset count
    count = 0; // Reset alive employees count
}

enum Key { K_NONE, K_UP, K_DOWN, K_ENTER, K_EOF };
 
// Built only on getch() from console_utils.h.
// Arrow keys arrive as ESC [ A / ESC [ B. Other escape sequences
// (Home, Delete, F-keys...) are swallowed so their bytes don't act as keys.
Key readKey()
{
    int c = getch();
 
    if (c == -1) return K_EOF;
    if (c == '\n' || c == '\r') return K_ENTER;
    if (c == 'k' || c == 'w') return K_UP;
    if (c == 'j' || c == 's') return K_DOWN;
 
    if (c == 27)
    {
        int c2 = getch();
        if (c2 != '[' && c2 != 'O') return K_NONE;
        int c3 = getch();
        if (c3 == 'A') return K_UP;
        if (c3 == 'B') return K_DOWN;
        while (c3 != -1 && !((c3 >= 'A' && c3 <= 'Z') || c3 == '~')) // e.g. ESC [ 3 ~
            c3 = getch();
    }
    return K_NONE;
}

bool IsValidIndex(int index) {
    return index >= 0 && index < lastIdx && emps[index].isExisted;
}

void DrawMenu(string items[], int n, int sel)
{
    int width = 0;
    for (int i = 0; i < n; ++i)
        if ((int)items[i].size() > width) width = items[i].size();
    width += 6;
 
    int x = (getScreenWidth() - width) / 2;
    if (x < 0) x = 0;
    int gap = (getScreenHeight() >= 2 * n + 4) ? 2 : 1; // tighter spacing on small terminals
    int y0 = (getScreenHeight() - gap * n) / 2;
    if (y0 < 2) y0 = 2;
 
    printCentered(y0 - 2, "=== Employee Manager ===");
 
    for (int i = 0; i < n; ++i)
    {
        int pad = width - items[i].size();
        string text = string(pad / 2, ' ') + items[i] + string(pad - pad / 2, ' ');
 
        if (i == sel)
            setColor(BLACK, GREEN);
        else
            resetColor();
 
        printAt(x, y0 + i * gap, text);
    }
    resetColor();
}

void AddSampleEmployees()
{
    int ids[5] = {101, 102, 103, 104, 105};
    string names[5] = {"Ahmed Hassan", "Sara Ali", "Omar Khaled", "Mona Samir", "Youssef Adel"};
    double salaries[5] = {8000, 9500, 7200, 11000, 6500};
    double bonuses[5] = {500, 800, 300, 1200, 0};
    double deductions[5] = {200, 350, 100, 600, 50};
 
    for (int i = 0; i < 5; ++i)
    { 
        emps[lastIdx].id = ids[i];
        emps[lastIdx].name = names[i];
        emps[lastIdx].salary = salaries[i];
        emps[lastIdx].bonus = bonuses[i];
        emps[lastIdx].deduction = deductions[i];
        emps[lastIdx].isExisted = true;
        lastIdx++;
        count++;
    }
}

void InitializeEmployees()
{
    int size;
    cout << "Enter the number of employees: ";
    cin >> size;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear the input buffer

    MAX_EMPLOYEES = size;
    emps = new Employee[size];
    AddSampleEmployees();
    clearScreen();

    string items[6] = {"New", "Display", "Display All", "Delete", "Delete All", "Exit"};
    int sel = 0;
 
    hideCursor();
    clearScreen();
 
    while (true)
    {
        DrawMenu(items, 6, sel);
 
        Key k = readKey();
 
        if (k == K_EOF)
            break;
        else if (k == K_UP)
            sel = (sel - 1 + 6) % 6;
        else if (k == K_DOWN)
            sel = (sel + 1) % 6;
        else if (k == K_ENTER)
        {
            if (sel == 5) // Exit
                break;
 
            // Leave the menu screen so prompts don't print over it
            resetColor();
            showCursor();
            clearScreen();
            gotoxy(0, 0);
            cout << "--- " << items[sel] << " ---" << endl << endl;
 
            switch (sel)
            {
                case 0: // New
                    AddNewEmployee();
                    cout << endl << "Employee added successfully!" << endl;
                    DisplayEmployee(emps[lastIdx - 1]);
                    break;
 
                case 1: // Display
                {
                    if (count == 0)
                    {
                        cout << "No employees yet." << endl;
                        break;
                    }
                    int index;
                    cout << "Enter employee index between 0 and " << lastIdx - 1 << " to display: ";
                    while (!(cin >> index) || !IsValidIndex(index))
                    {
                        if (cin.eof()) break;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid index. Please try again: ";
                    }
                    if (cin.eof()) break;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    DisplayEmployee(emps[index]);
                    break;
                }
 
                case 2: // Display All
                    DisplayAllEmployees();
                    break;
 
                case 3: // Delete
                {
                    if (count == 0)
                    {
                        cout << "No employees yet." << endl;
                        break;
                    }
                    int index;
                    cout << "Enter employee index between 0 and " << lastIdx - 1 << " to delete: ";
                    while (!(cin >> index) || !IsValidIndex(index))
                    {
                        if (cin.eof()) break;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid index. Please try again: ";
                    }
                    if (cin.eof()) break;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    Employee deletedEmp = DeleteEmployee(index);
                    DisplayEmployee(deletedEmp);
                    cout << "Employee deleted." << endl;
                    break;
                }
 
                case 4: // Delete All
                {
                    if (count == 0)
                    {
                        cout << "Nothing to delete." << endl;
                        break;
                    }
                    char answer;
                    cout << "Delete ALL employees? (y/n): ";
                    cin >> answer;
                    if (cin.eof()) break;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    if (answer == 'y' || answer == 'Y')
                    {
                        DeleteAllEmployees();
                        cout << "All employees deleted." << endl;
                    }
                    else
                        cout << "Cancelled." << endl;
                    break;
                }
            }
 
            if (cin.eof())
                break;
 
            cout << endl << "Press any key to return to the menu...";
            readKey();
            hideCursor();
            clearScreen();
        }
    }
 
    // Always restore the terminal
    resetColor();
    showCursor();
    clearScreen();
    gotoxy(0, 0);
}

int main()
{
    InitializeEmployees();
    delete[] emps;
    return 0;
}