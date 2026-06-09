#pragma once

// ─────────────────────────────────────────────────────────────
//  QUEUE  (circular array-based)
//  Used for BFS to find the fewest-stops path
//
//  Interface used by Graph:
//    Queue<int>(capacity)
//    enqueue(T)
//    dequeue()  → returns T
//    isEmpty()
// ─────────────────────────────────────────────────────────────
template <typename T>
class Queue {
    T* data;
    int front;
    int rear;
    int count;
    int capacity;

public:
    Queue(int cap) : capacity(cap), front(0), rear(-1), count(0) {
        data = new T[capacity];
    }

    ~Queue() {
        delete[] data;
    }

    void enqueue(const T& val) {
        if (count < capacity) {
            rear = (rear + 1) % capacity;
            data[rear] = val;
            count++;
        }
    }

    T dequeue() {
        if (count > 0) {
            T val = data[front];
            front = (front + 1) % capacity;
            count--;
            return val;
        }
        return T{};   // should not happen in correct usage
    }

    T peek() const {
        if (count > 0) return data[front];
        return T{};
    }

    bool isEmpty() const { return count == 0; }
    bool isFull()  const { return count == capacity; }
    int  getSize() const { return count; }
};
