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

class Stack
{
private:
    int *Stk;
    int Size;
    int Tos;

public:
    Stack()
    {
        Stk = new int[16];
        Size = 16;
        Tos = -1;
    }

    Stack(int Size)
    {
        Stk = new int[Size];
        this->Size = Size;
        Tos = -1;
    }

    // Stack(const Stack &o)
    // {
    //     this->Size = o.Size;
    //     this->Tos = o.Tos;
    //     this->Stk = new int[Size];
    //     for (int i = 0; i <= Tos; i++)
    //     {
    //         Stk[i] = o.Stk[i];
    //     }
    // }

    bool IsEmpty() const
    {
        return Tos == -1;
    }

    int Peak() const
    {
        if (!IsEmpty())
            return Stk[Tos];

        cout << "Empty!" << endl;
        return -1;
    }

    bool IsFull() const
    {
        return Tos == Size - 1;
    }

    void Push(int n)
    {
        if (IsFull())
        {
            cout << "Stack is full! Can't add " << n << "." << endl;
            return;
        }
        Stk[++Tos] = n;
    }

    int Pop()
    {
        if (IsEmpty())
        {
            cout << "Empty!" << endl;
            return -1;
        }

        return Stk[Tos--];
    }

    Stack Reverse()
    {
        Stack reversed(Size);
        for (int i = Tos; i >= 0; i--)
        {
            reversed.Push(Stk[i]);
        }
        return reversed;  // Stack temp = reversed;
    }

    ~Stack()
    {
        for (int i = Tos; i >= 0; i--)
        {
            Stk[i] = -1;
        }
        delete[] Stk;
    }

    friend void viewContent(Stack s);
};

void viewContent(Stack s)
{
    if (s.IsEmpty())
    {
        cout << "[empty]\n";
        return;
    }
    cout << "top -> ";
    for (int i = s.Tos; i >= 0; i--)
        cout << (i != s.Tos ? "       " : "") << s.Stk[i] << (i != 0 ? "\n" : "");
    cout << " <- bottom\n";
}

int main()
{
    ///************* Copy Ctor Case(1): Pass by value to function ********************
    // /*
        // Stack S1;

        // S1.Push(10);
        // S1.Push(20);
        // S1.Push(30);
        // S1.Push(40);

        // viewContent(S1);

        // cout<<"Num = "<<S1.Pop()<<endl;
        // cout<<"Num = "<<S1.Pop()<<endl;
    // */


    /*
    Deep copy with copy constructor:
        Stack:                     Heap:
        S1: Stk ──────────────────► [10|20|30|40| ... ]   (16 ints)
            Size=16, Tos=3

        s : Stk ──────────────────► [10|20|30|40| ... ]   (separate 16 ints)
            Size=16, Tos=3


    Without it, shallow copy:
        S1: Stk ──┐
                  ├────────────► [10|20|30|40| ... ]   (ONE array)
        s : Stk ──┘
    */










    ///************* Copy Ctor Case(2): Return by value from function ********************
    // /*
        // Stack S1;

        // S1.Push(10);
        // S1.Push(20);
        // S1.Push(30);
        // S1.Push(40);

        // Stack SS = S1.Reverse();
        // cout << SS.Pop() << endl;
    // */

    /*
    With copy constructor:
        reversed (local)          temp / SS
        Stk ──► [40|30|20|10]     Stk ──► [40|30|20|10]   (new array, deep copy)
        │
        └─ destroyed on return, frees its own array only

    Without copy constructor and NRVO:
        reversed: Stk ──┐
                        ├────────────► [10|20|30|40| ... ]   (ONE array)
        temp/SS : Stk ──┘
    */













    ///************* Copy Ctor Case(3): Create obj in terms of another obj "Explicitly" ********************
    // /*
        Stack S1;

        S1.Push(10);
        S1.Push(20);
        S1.Push(30);
        S1.Push(40);

        Stack S3(S1);

        for(int i=0; i<10; i++)
            S3.Pop();


        for(int i=0; i<10; i++)
            S3.Push(-1);

        cout<<"Num = "<<S1.Pop()<<endl;
        cout<<"Num = "<<S1.Pop()<<endl;
    // */

    /*
    With:
        S1: Stk ──► [10|20|30|40| ...]        Tos=3
        S3: Stk ──► [10|20|30|40| ...]        Tos=3   (independent copy)

    Without:
        S1: Tos=3 ──┐
                    ├──► [10|20|30|40| ... ]    (ONE shared array)
        S3: Tos=3 ──┘
    */
}