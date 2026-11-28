/*
    3- Modify Class Stack:
    =======================

    - Overload the following Operators for Stack class:

    operator= //S1 = S2;

    operator+ //S3 = S1 + S2; //Append 

    // cout<< S1[i];
    // S1[i] = X; 



    - add the following members:

    static int counter  --> private member
    static int getCounter()  --> public function
*/

#include <iostream>

using namespace std;

template <typename T>
class Stack
{
private:
    T *Stk;
    int Size;
    int Tos;

    static int counter;

public:
    Stack() : Stack(16)
    {
    }

    Stack(int Size)
    {
        Stk = new T[Size];
        this->Size = Size;
        Tos = -1;
        counter++;
    }

    Stack(const Stack &o)
    {
        this->Size = o.Size;
        this->Tos = o.Tos;
        this->Stk = new T[Size];
        for (int i = 0; i <= Tos; i++)
        {
            Stk[i] = o.Stk[i];
        }
        counter++;
    }

    static int getCounter()
    {
        return counter;
    }

    bool IsEmpty() const
    {
        return Tos == -1;
    }

    T Peak() const
    {
        if (!IsEmpty())
            return Stk[Tos];

        cout << "Empty!" << endl;
        return T();
    }

    bool IsFull() const
    {
        return Tos == Size - 1;
    }

    void Push(const T &n)
    {
        if (IsFull())
        {
            cout << "Stack is full! Can't add " << n << "." << endl;
            return;
        }
        Stk[++Tos] = n;
    }

    T Pop()
    {
        if (IsEmpty())
        {
            cout << "Empty!" << endl;
            return T();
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

    Stack &operator=(const Stack &s)
    {
        if (this == &s)
            return *this;

        delete[] this->Stk;

        this->Size = s.Size;
        this->Tos = s.Tos;
        this->Stk = new T[Size];
        for (int i = 0; i <= Tos; i++)
        {
            Stk[i] = s.Stk[i];
        }
        return *this; // allows S1 = S2 = S3
    }

    Stack operator+(const Stack &s) const
    {
        Stack res(this->Size + s.Size);
        for (int i = 0; i <= this->Tos; i++)
            res.Push(this->Stk[i]);
        for (int i = 0; i <= s.Tos; i++)
            res.Push(s.Stk[i]);
        return res;
    }

    T &operator[](int i)
    {
        static T dummy;
        if (i < 0 || i > Tos)
        {
            cout << "Invalid index " << i << "!" << endl;
            dummy = T();
            return dummy;
        }
        return Stk[i];
    }

    ~Stack()
    {
        for (int i = Tos; i >= 0; i--)
        {
            Stk[i] = T();
        }
        delete[] Stk;
    }

    template <typename U>
    friend void viewContent(Stack<U> s);
};

template <typename T>
int Stack<T>::counter = 0;

template <typename T>
void viewContent(Stack<T> s)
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

// int main()
// {
//     cout << "Counter at start: " << Stack<int>::getCounter() << endl;

//     Stack<int> S1, S2(5);

//     S1.Push(10);
//     S1.Push(20);
//     S1.Push(30);

//     S2.Push(1);
//     S2.Push(2);

//     cout << "Counter after S1, S2: " << Stack<int>::getCounter() << endl;

//     // operator[]
//     cout << "S1[0] = " << S1[0] << ", S1[2] = " << S1[2] << endl;
//     cout << S1[7] << endl; // invalid index

//     // operator+
//     Stack<int> S3 = S1 + S2;
//     cout << "\nS3 = S1 + S2:" << endl;
//     viewContent(S3);

//     // operator= (and chaining)
//     Stack<int> S4, S5;
//     S4 = S5 = S1;
//     S4.Push(40);
//     cout << "\nS4 after S4 = S5 = S1, then Push(40):" << endl;
//     viewContent(S4);
//     cout << "S1 is untouched:" << endl;
//     viewContent(S1);

//     // self-assignment
//     S1 = S1;
//     cout << "\nS1 after S1 = S1:" << endl;
//     viewContent(S1);

//     return 0;
// }
