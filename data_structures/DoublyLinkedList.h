#ifndef DOUBLYLINKEDLIST_H
#define DOUBLYLINKEDLIST_H

#include <iostream>
#include "../models/Order.h"
using namespace std;

struct DLLNode {
    Order order;
    DLLNode* prev;
    DLLNode* next;

    DLLNode(Order order) {
        this->order = order;
        prev = NULL;
        next = NULL;
    }
};

struct DoublyLinkedList {
    DLLNode* head;
    DLLNode* tail;
    int size;

    DoublyLinkedList() {
        head = NULL;
        tail = NULL;
        size = 0;
    }

    ~DoublyLinkedList() {
        while (head != NULL) {
            DLLNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // The list owns its nodes, so copying is not allowed
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void insertAtTail(Order order) {
        DLLNode* newNode = new DLLNode(order);
        if (head == NULL) {
            head = tail = newNode;
        } else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        size++;
        cout << "Order #" << order.orderID << " added to active orders." << endl;
    }

    void deleteByOrderID(int orderID) {
        DLLNode* current = head;
        while (current != NULL) {
            if (current->order.orderID == orderID) {
                if (current->prev != NULL) current->prev->next = current->next;
                if (current->next != NULL) current->next->prev = current->prev;
                if (current == head) head = current->next;
                if (current == tail) tail = current->prev;
                delete current;
                size--;
                cout << "Order #" << orderID << " removed from active orders." << endl;
                return;
            }
            current = current->next;
        }
        cout << "Order #" << orderID << " not found." << endl;
    }

    DLLNode* findByTableNo(int tableNo) {
        DLLNode* current = head;
        while (current != NULL) {
            if (current->order.tableNo == tableNo) {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    DLLNode* findByOrderID(int orderID) {
        DLLNode* current = head;
        while (current != NULL) {
            if (current->order.orderID == orderID) {
                return current;
            }
            current = current->next;
        }
        return NULL;
    }

    void updateStatus(int orderID, string newStatus) {
        DLLNode* node = findByOrderID(orderID);
        if (node != NULL) {
            node->order.status = newStatus;
            cout << "Order #" << orderID << " status updated to " << newStatus << endl;
        } else {
            cout << "Order #" << orderID << " not found." << endl;
        }
    }

    void displayAll() {
        if (head == NULL) {
            cout << "No active orders." << endl;
            return;
        }
        cout << "=== Active Orders ===" << endl;
        DLLNode* current = head;
        while (current != NULL) {
            current->order.display();
            current = current->next;
        }
    }

    void displayReverse() {
        if (tail == NULL) {
            cout << "No active orders." << endl;
            return;
        }
        cout << "=== Active Orders (Reverse) ===" << endl;
        DLLNode* current = tail;
        while (current != NULL) {
            current->order.display();
            current = current->prev;
        }
    }

    int getSize() {
        return size;
    }
};

#endif