#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include "../models/Order.h"
using namespace std;

struct KitchenQueue {
    Order orders[50];
    int front;
    int rear;
    int size;
    int capacity;

    KitchenQueue() {
        capacity = 50;
        front = 0;
        rear = -1;
        size = 0;
    }

    bool isEmpty() {
        return size == 0;
    }

    bool isFull() {
        return size == capacity;
    }

    void enqueue(Order o) {
        if (isFull()) {
            cout << "Kitchen queue is full!" << endl;
            return;
        }
        rear = (rear + 1) % capacity;
        orders[rear] = o;
        size++;
        cout << "Order #" << o.orderID << " added to kitchen queue." << endl;
    }

    Order dequeue() {
        Order empty;
        if (isEmpty()) {
            cout << "No orders in kitchen queue." << endl;
            return empty;
        }
        Order o = orders[front];
        front = (front + 1) % capacity;
        size--;
        return o;
    }

    Order peekFront() {
        Order empty;
        if (isEmpty()) {
            cout << "No orders in kitchen queue." << endl;
            return empty;
        }
        return orders[front];
    }

    void displayAll() {
        if (isEmpty()) {
            cout << "Kitchen queue is empty." << endl;
            return;
        }
        cout << "=== Kitchen Queue ===" << endl;
        int i = front;
        for (int count = 0; count < size; count++) {
            orders[i].display();
            i = (i + 1) % capacity;
        }
    }
};


// ---- Priority Queue for Kitchen (lower priority number = served first) ----
// Uses sorted static array insertion (same style as assignment Task 9)

struct PriorityKitchenQueue {
    Order orders[50];
    int capacity;
    int currentSize;

    PriorityKitchenQueue() {
        capacity = 50;
        currentSize = 0;
    }

    bool isEmpty() {
        return currentSize == 0;
    }

    bool isFull() {
        return currentSize == capacity;
    }

    // Insert in sorted position by priority (1=Urgent first), ties broken by prepTime (shortest first)
    void enqueue(Order o) {
        if (isFull()) {
            cout << "Priority kitchen queue is full!" << endl;
            return;
        }
        int i = currentSize - 1;
        while (i >= 0) {
            bool higherPriority = orders[i].priority > o.priority;
            bool samePriorityLongerPrep = (orders[i].priority == o.priority && orders[i].prepTime > o.prepTime);
            if (higherPriority || samePriorityLongerPrep) {
                orders[i + 1] = orders[i];
                i--;
            } else {
                break;
            }
        }
        orders[i + 1] = o;
        currentSize++;
        cout << "Order #" << o.orderID << " added | Priority: " << o.getPriorityLabel()
             << " | PrepTime: " << o.prepTime << "min" << endl;
    }

    Order dequeue() {
        Order empty;
        if (isEmpty()) {
            cout << "No orders in priority queue." << endl;
            return empty;
        }
        Order o = orders[0];
        for (int i = 0; i < currentSize - 1; i++) {
            orders[i] = orders[i + 1];
        }
        currentSize--;
        return o;
    }

    Order peekFront() {
        Order empty;
        if (isEmpty()) {
            cout << "No orders in priority queue." << endl;
            return empty;
        }
        return orders[0];
    }

    // Display all orders sorted by priority and prep time
    void displayAll() {
        if (isEmpty()) {
            cout << "Priority kitchen queue is empty." << endl;
            return;
        }
        cout << "=== Priority Kitchen Queue (Urgent first, then shortest prep) ===" << endl;
        for (int i = 0; i < currentSize; i++) {
            cout << (i + 1) << ". ";
            orders[i].display();
        }
    }

    // Preparation time optimization: show total estimated kitchen time
    void showPrepSchedule() {
        if (isEmpty()) {
            cout << "No orders to schedule." << endl;
            return;
        }
        cout << "=== Preparation Schedule ===" << endl;
        int elapsed = 0;
        for (int i = 0; i < currentSize; i++) {
            cout << "Order #" << orders[i].orderID
                 << " | Table: " << orders[i].tableNo
                 << " | Priority: " << orders[i].getPriorityLabel()
                 << " | PrepTime: " << orders[i].prepTime << "min"
                 << " | Starts at: " << elapsed << "min"
                 << " | Ready at: " << (elapsed + orders[i].prepTime) << "min" << endl;
            elapsed += orders[i].prepTime;
        }
        cout << "Total kitchen time: " << elapsed << " minutes" << endl;
    }
};

#endif