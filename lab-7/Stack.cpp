/*
3) Stack (LIFO):
================

Class Stack
{
	int[] Stk, Tos, Size;

	int Peak()
	{ ... }

	Stack Reverse() //return new stack "with reversed internal array of original stack"
	{ ... }

	void PrintStack() //print stack content without Popping them out
	{ ... }
}
*/

#include <iostream>

using namespace std;

class Stack {
    int* Stk;
    int Size;
    int Tos;

    void checkCap() {
        if (Tos == Size - 1) {  // full: double the array
            int* bigger = new int[Size * 2];
            for (int i = 0; i <= Tos; i++) 
                bigger[i] = Stk[i];
            delete[] Stk;
            Stk = bigger;
            Size *= 2;
        }
    }

public:
    Stack() {
        Stk = new int[16];
        Size = 16;
        Tos = -1;
    }

    Stack(int Size) {
        Stk = new int[Size];
        this->Size = Size;
        Tos = -1;
    }

    bool IsEmpty() {
        return Size == 0;
    }

    int Peak () {
        if (!IsEmpty())
            return Stk[Tos];
        
        cout << "Empty!" << endl;
        return -1;
    }

    int size() {
        return Size;
    }

    void Push(int n) {
        checkCap();
        Stk[++Tos] = n;
        Size++;
    }

    int Pop() {
        if (IsEmpty()) {
            cout << "Empty!" << endl;
            return -1;
        }
        
        return Stk[Tos--];   
    }

    Stack Reverse() {
        Stack reversed(Size);
        for (int i = Tos; i >= 0; i--) {
            reversed.Push(Stk[i]);
        }
        return reversed;
    }

    void PrintStack() {
        if (IsEmpty()) {
            cout << "[empty]\n";
            return;
        }
        cout << "top -> ";
        for (int i = Tos; i >= 0; i--) cout << (i != Tos ? "       " : "") << Stk[i] << (i != 0 ? "\n" : "");
        cout << " <- bottom\n";
    }

    ~Stack() {
        delete[] Stk;
    }
};

int main() {
    Stack S1(5);
	
	S1.Push(10);
	S1.Push(20);
	S1.Push(30);

	cout<< S1.Peak() << endl; //30
	cout<< S1.Peak() << endl; //30

	cout<< S1.Pop() << endl; //30
	cout<< S1.Pop() << endl; //20

	Stack S2(5);
	
	S2.Push(3);
	S2.Push(4);
	S2.Push(5);
	S2.Push(6);

	cout<< S2.Reverse().Pop() << endl;
}