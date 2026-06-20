#ifndef STACK_QUEUE_H
#define STACK_QUEUE_H

// Stack - LIFO (Last In, First Out)
// like a pile of books - the last book you put on top
// is the first one you take off
// used here for corrections (undo feature)
//
// Key operations:
//   push(data) - add to top - O(1)
//   pop() - remove from top - O(1)
//   peek() - look at top without removing
//   isEmpty() - check if stack is empty
//
// Applications: undo/redo, function call stack, expression evaluation
template<typename T>
class Stack {
private:
    // each node holds data and points to the node below it
    struct Node {
        T data;
        Node* next;

        Node(T d, Node* n) : data(d), next(n) {}
    };

    Node* topNode; // points to the topmost element
    int count;

public:
    Stack() : topNode(nullptr), count(0) {}

    ~Stack() {
        while (topNode)
            pop();
    }

    // add item on top - O(1)
    void push(T data) {
        topNode = new Node(data, topNode);
        count++;
    }

    // remove and return top item - O(1)
    T pop() {
        if (topNode == nullptr)
            return T();

        Node* temp = topNode;
        T data = topNode->data;
        topNode = topNode->next;
        delete temp;
        count--;
        return data;
    }

    bool isEmpty() {
        return topNode == nullptr;
    }

    int size() {
        return count;
    }
};

// Queue - FIFO (First In, First Out)
// like a line at a ticket counter - first person in line
// gets served first
// used here for registration requests
//
// Key operations:
//   enqueue(data) - add to rear - O(1)
//   dequeue() - remove from front - O(1)
//   peek() - look at front without removing
//   isEmpty() - check if queue is empty
//
// Applications: BFS, task scheduling, print queue, buffer
template<typename T>
class Queue {
private:
    struct Node {
        T data;
        Node* next;

        Node(T d) : data(d), next(nullptr) {}
    };

    Node* frontNode; // front of the line (will be dequeued next)
    Node* rearNode;  // back of the line (new people join here)
    int count;

public:
    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    ~Queue() {
        while (frontNode)
            dequeue();
    }

    // add to back of queue - O(1)
    void enqueue(T data) {
        Node* newNode = new Node(data);
        if (rearNode != nullptr)
            rearNode->next = newNode;
        else
            frontNode = newNode;
        rearNode = newNode;
        count++;
    }

    // remove from front of queue - O(1)
    T dequeue() {
        if (frontNode == nullptr)
            return T();

        Node* temp = frontNode;
        T data = frontNode->data;
        frontNode = frontNode->next;

        if (frontNode == nullptr)
            rearNode = nullptr;

        delete temp;
        count--;
        return data;
    }

    bool isEmpty() {
        return frontNode == nullptr;
    }

    int size() {
        return count;
    }
};

#endif
