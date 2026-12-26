#ifndef CIRCULARLINKEDLIST_H
#define CIRCULARLINKEDLIST_H

#include <iostream>
#include "../models/Customer.h"
using namespace std;

struct CLLNode {
    Customer customer;
    CLLNode* next;

    CLLNode(Customer customer) {
        this->customer = customer;
        next = NULL;
    }
};

struct CircularLinkedList {
    CLLNode* tail;   // tail->next = head (circular)
    int size;

    CircularLinkedList() {
        tail = NULL;
        size = 0;
    }

    ~CircularLinkedList() {
        if (tail == NULL) return;
        CLLNode* current = tail->next;
        tail->next = NULL;          // break the circle before freeing
        while (current != NULL) {
            CLLNode* temp = current;
            current = current->next;
            delete temp;
        }
    }

    // The list owns its nodes, so copying is not allowed
    CircularLinkedList(const CircularLinkedList&) = delete;
    CircularLinkedList& operator=(const CircularLinkedList&) = delete;

    void addToWaitlist(Customer customer) {
        CLLNode* newNode = new CLLNode(customer);
        if (tail == NULL) {
            tail = newNode;
            tail->next = tail;  // points to itself
        } else {
            newNode->next = tail->next;  // new node points to head
            tail->next = newNode;        // old tail points to new node
            tail = newNode;              // new node becomes tail
        }
        size++;
        cout << "Customer added to waitlist: " << customer.name << endl;
    }

    // Seat the front customer (dequeue from head)
    Customer seatNextCustomer() {
        Customer empty;
        if (tail == NULL) {
            cout << "Waitlist is empty." << endl;
            return empty;
        }
        CLLNode* head = tail->next;
        Customer c = head->customer;
        c.seated = true;
        if (tail == head) {
            // Only one node
            tail = NULL;
        } else {
            tail->next = head->next;
        }
        delete head;
        size--;
        cout << "Seating customer: " << c.name << endl;
        return c;
    }

    // Remove a specific customer by ID (they left)
    void removeCustomer(int customerID) {
        if (tail == NULL) {
            cout << "Waitlist is empty." << endl;
            return;
        }
        CLLNode* current = tail->next;  // start at head
        CLLNode* prev = tail;
        for (int i = 0; i < size; i++) {
            if (current->customer.id == customerID) {
                if (size == 1) {
                    tail = NULL;
                } else {
                    prev->next = current->next;
                    if (current == tail) tail = prev;
                }
                cout << "Customer " << current->customer.name << " removed from waitlist." << endl;
                delete current;
                size--;
                return;
            }
            prev = current;
            current = current->next;
        }
        cout << "Customer ID " << customerID << " not found in waitlist." << endl;
    }

    void displayWaitlist() {
        if (tail == NULL) {
            cout << "Waitlist is empty." << endl;
            return;
        }
        cout << "=== Waitlist ===" << endl;
        CLLNode* current = tail->next;  // start at head
        for (int i = 0; i < size; i++) {
            cout << (i + 1) << ". ";
            current->customer.display();
            current = current->next;
        }
    }

    int getSize() {
        return size;
    }
};

#endif