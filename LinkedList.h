#pragma once

// ─────────────────────────────────────────────────────────────
//  NODE  — singly-linked list node
// ─────────────────────────────────────────────────────────────
template <typename T>
struct Node {
    T       data;
    Node<T>* next;

    Node(const T& d) : data(d), next(nullptr) {}
};

// ─────────────────────────────────────────────────────────────
//  LINKED LIST
//  Used as the adjacency list in Graph: LinkedList<Edge>
//
//  Interface used by Graph:
//    insertEnd(T)          — append a node
//    getHead()             — return head pointer for traversal
// ─────────────────────────────────────────────────────────────
template <typename T>
class LinkedList {
    Node<T>* head;
    Node<T>* tail;
    int      size;

public:
    LinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~LinkedList() {
        Node<T>* cur = head;
        while (cur) {
            Node<T>* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
    }

    // Append to end
    void insertEnd(const T& data) {
        Node<T>* newNode = new Node<T>(data);
        if (!tail) {
            head = tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        size++;
    }

    // Return head for external traversal (used in DFS / BFS / Dijkstra)
    Node<T>* getHead() const {
        return head;
    }

    int getSize() const { return size; }

    bool isEmpty() const { return head == nullptr; }
};
