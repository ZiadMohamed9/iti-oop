#include <iostream>
#include "Stack.cpp"
#include "Complex.cpp"

using namespace std;

/*
1- Implement Function Sum with "Default Arguments":
====================================================

int SUM ( int x, int y, int z);  //try it with all possible default values
*/
int sum(int x = 0, int y = 0, int z = 0)
{
    return x + y + z;
}

/*
5- Apply Templates on Swap Function , Stack Class:
===================================================
*/
template <typename T>
void Swap(T &a, T &b)
{
    T temp = a;
    a = b;
    b = temp;
}

int main()
{
    cout << sum(1, 2, 3) << endl;
    cout << sum(1, 2) << endl;
    cout << sum(1) << endl;
    cout << sum() << endl;

    int a=3, b = 5;
    Swap<int>(a,b);
    cout<<"\nAfter Swap: "<<a<<", "<<b<<endl;

    char Ch1='Z', Ch2='O';
    Swap<char>(Ch1, Ch2);
    cout<<"\nAfter Swap: "<<Ch1<<", "<<Ch2<<endl;

    Complex C1(5), C2(2,7);
    Swap<Complex>(C1, C2);
	
    cout<<"\nComplex1 After Swap: "<<endl;
    C1.PrintComplex();
    cout<<"\nComplex2 After Swap: "<<endl;
    C2.PrintComplex();

    Stack<int> S;
    S.Push(10);
    S.Push(20);
    cout<< S.Pop();    

    Stack<char> S2(3);
    S2.Push('A');
    S2.Push('B');
    S2.Push('C');
    cout<< S2.Pop();    
    
    Stack<Complex> S3(4);
    S3.Push(C1);
    S3.Push(C2);
    Complex C = S3.Pop();
    C.PrintComplex();

    return 0;
}