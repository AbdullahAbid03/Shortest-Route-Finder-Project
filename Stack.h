#pragma once

// ─────────────────────────────────────────────────────────────
//  STACK  (array-based)
//  Used for:
//    • DFS path tracking & backtracking
//    • Reversing prev[] arrays to print paths (printPath / writePathToFile)
//
//  Interface used by Graph:
//    Stack<int>(capacity)
//    push(T)
//    pop()   → returns T
//    isEmpty()
// ─────────────────────────────────────────────────────────────
template <typename T>
class Stack {
    T* data;
    int top;
    int capacity;

public:
    Stack(int cap) : capacity(cap), top(-1) {
        data = new T[capacity];
    }

    ~Stack() {
        delete[] data;
    }

    // Copy constructor (safe copies)
    Stack(const Stack& other) : capacity(other.capacity), top(other.top) {
        data = new T[capacity];
        for (int i = 0; i <= top; i++)
            data[i] = other.data[i];
    }

    Stack& operator=(const Stack& other) {
        if (this != &other) {
            delete[] data;
            capacity = other.capacity;
            top = other.top;
            data = new T[capacity];
            for (int i = 0; i <= top; i++)
                data[i] = other.data[i];
        }
        return *this;
    }

    void push(const T& val) {
        if (top < capacity - 1)
            data[++top] = val;
    }

    T pop() {
        if (top >= 0)
            return data[top--];
        return T{};   // should not happen in correct usage
    }

    T peek() const {
        if (top >= 0) return data[top];
        return T{};
    }

    bool isEmpty() const { return top == -1; }
    bool isFull()  const { return top == capacity - 1; }
    int  getSize() const { return top + 1; }
};
