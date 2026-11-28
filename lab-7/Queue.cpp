/*
4) Queue (FIFO): (2 methods: "Circular & Shifting")
================  
	- int* Q, Head, Tail 
	- constructors (Parameterless & Parameterized)
	- destructor	
	- IsFull()
	- IsEmpty()
	- int DeQueue() 
	- void EnQueue(int)  
*/

#include <iostream>

using namespace std;

class QueueC {
private:
    int* Q;
    int Head;
    int Tail;
    int Size;
    int Count;

public:
    QueueC() {
        Size = 5;
        Q = new int[Size];
        Head = 0;
        Tail = 0;
        Count = 0;
    }

    QueueC(int size) {
        Size = size;
        Q = new int[Size];
        Head = 0;
        Tail = 0;
        Count = 0;
    }

    bool IsFull() {
        return Count == Size;
    }

    bool IsEmpty() {
        return Count == 0;
    }

    void EnQueue(int value) {
        if (IsFull()) {
            cout << "Queue is full! Cannot add " << value << endl;
            return;
        }
        Q[Tail] = value;
        Tail = (Tail + 1) % Size;
        Count++;
    }

    int DeQueue() {
        if (IsEmpty()) {
            cout << "Queue is empty!" << endl;
            return -1;
        }
        int value = Q[Head];
        Head = (Head + 1) % Size;
        Count--;
        return value;
    }

    ~QueueC() {
        delete[] Q;
    }
};

class QueueS {
private:
    int* Q;
    int Head;
    int Tail;
    int Size;
    int Count;

public:
    QueueS() {
        Size = 5;
        Q = new int[Size];
        Head = 0;
        Tail = 0;
        Count = 0;
    }

    QueueS(int size) {
        Size = size;
        Q = new int[Size];
        Head = 0;
        Tail = 0;
        Count = 0;
    }

    bool IsFull() {
        return Count == Size;
    }

    bool IsEmpty() {
        return Count == 0;
    }

    void EnQueue(int value) {
        if (IsFull()) {
            cout << "Queue is full! Cannot add " << value << endl;
            return;
        }
        Q[Tail++] = value;
        Count++;
    }

    int DeQueue() {
        if (IsEmpty()) {
            cout << "Queue is empty!" << endl;
            return -1;
        }
        int value = Q[Head];

        for (int i = 0; i < Tail - 1; i++) {
            Q[i] = Q[i + 1];
        }
        Tail--;
        Count--;
        return value;
    }

    ~QueueS() {
        delete[] Q;
    }
};

int main() {
    QueueC q(3);                 // capacity = 3

    q.EnQueue(10);
    q.EnQueue(20);
    q.EnQueue(30);
    q.EnQueue(40);              // full -> rejected

    cout << q.DeQueue() << endl;   // 10
    cout << q.DeQueue() << endl;   // 20

    q.EnQueue(50);              // Tail wrapped around to index 0
    q.EnQueue(60);              // reuses the freed slot

    while (!q.IsEmpty()) {
        cout << q.DeQueue() << " ";   // 30 50 60
    }
    cout << endl;

    q.DeQueue();                // empty -> message

    return 0;
}
