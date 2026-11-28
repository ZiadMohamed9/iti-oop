/*
2) Function Overloading:
========================
class myTestClass
{
	// Function Add: Add 2 integer numbers:  int Add(int, int)
	// Function Add: Add 3 integer numbers:  int Add(int, int, int)
        // Function Add: Add 3 characters  // concatenate them: void Add(char c1, char c2, char ch)
	// Function Add: Add 2 Strings  // concatenate them: void Add(char* str1, char* str2)
}
*/

#include <iostream>
#include <cstring>

using namespace std;

class myTestClass {
public:
    int Add(int n1, int n2) {
        return n1 + n2;
    }

    int Add(int n1, int n2, int n3) {
        return n1 + n2 + n3;
    }

    void Add(char c1, char c2, char c3) {
        char str[4] = { c1, c2, c3, '\0' };
        cout << str << endl;
    }

    void Add(char* str1, char* str2) {
        char* result = new char[strlen(str1) + strlen(str2) + 1];
        strcpy(result, str1);
        strcat(result, str2);
        cout << result << endl;
        delete[] result;                       
    }
};

int main() {
    myTestClass c;
    c.Add('a', 'b', 'c');

    char* str1 = new char[3]{'H', 'i', ' '};
    char* str2 = new char[5]{'O', 'm', 'a', 'r', '!'};
    c.Add(str1, str2);

    return 0;
}