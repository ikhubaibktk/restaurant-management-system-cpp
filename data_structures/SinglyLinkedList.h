#ifndef SINGLYLINKEDLIST_H
#define SINGLYLINKEDLIST_H

#include <iostream>
#include <string>
using namespace std;

struct SLLNode {
    string step;
    SLLNode* next;

    SLLNode(string step) {
        this->step = step;
        next = NULL;
    }
};

struct SinglyLinkedList {
    SLLNode* head;
    int size;

    SinglyLinkedList() {
        head = NULL;
        size = 0;
    }

    void insertAtTail(string step) {
        SLLNode* newNode = new SLLNode(step);
        if (head == NULL) {
            head = newNode;
        } else {
            SLLNode* current = head;
            while (current->next != NULL) {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
    }

    bool deleteByStep(string step) {
        if (head == NULL) return false;
        if (head->step == step) {
            SLLNode* temp = head;
            head = head->next;
            delete temp;
            size--;
            return true;
        }
        SLLNode* current = head;
        while (current->next != NULL) {
            if (current->next->step == step) {
                SLLNode* temp = current->next;
                current->next = temp->next;
                delete temp;
                size--;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    void displayAll(string dishName) {
        if (head == NULL) {
            cout << "No steps for " << dishName << endl;
            return;
        }
        cout << "=== Recipe Steps: " << dishName << " ===" << endl;
        SLLNode* current = head;
        int stepNo = 1;
        while (current != NULL) {
            cout << "  Step " << stepNo << ": " << current->step << endl;
            stepNo++;
            current = current->next;
        }
    }

    int getSize() const {
        return size;
    }

    // Deep copy support
    SinglyLinkedList(const SinglyLinkedList& other) {
        head = NULL;
        size = 0;
        SLLNode* current = other.head;
        while (current != NULL) {
            insertAtTail(current->step);
            current = current->next;
        }
    }

    SinglyLinkedList& operator=(const SinglyLinkedList& other) {
        if (this == &other) return *this;
        while (head != NULL) {
            SLLNode* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
        SLLNode* current = other.head;
        while (current != NULL) {
            insertAtTail(current->step);
            current = current->next;
        }
        return *this;
    }

    SinglyLinkedList(SinglyLinkedList&& other) noexcept {
        head = other.head;
        size = other.size;
        other.head = NULL;
        other.size = 0;
    }

    SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
        if (this == &other) return *this;
        while (head != NULL) {
            SLLNode* temp = head;
            head = head->next;
            delete temp;
        }
        head = other.head;
        size = other.size;
        other.head = NULL;
        other.size = 0;
        return *this;
    }

    ~SinglyLinkedList() {
        while (head != NULL) {
            SLLNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

#endif