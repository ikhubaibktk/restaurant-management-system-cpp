#ifndef STACK_H
#define STACK_H

#include <iostream>
#include "../models/Order.h"
#include "../models/Transaction.h"
using namespace std;

// ---- Stack for Order Items (Waiter Undo/Redo Cart) ----

struct ItemEntry {
    string itemName;
    double price;
};

struct CartStack {
    ItemEntry items[MAX_ORDER_ITEMS];   // a cart can never exceed one order
    int top;

    CartStack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == MAX_ORDER_ITEMS - 1;
    }

    bool push(string itemName, double price) {
        if (isFull()) {
            cout << "Cart is full (max " << MAX_ORDER_ITEMS << " items)." << endl;
            return false;
        }
        top++;
        items[top].itemName = itemName;
        items[top].price = price;
        return true;
    }

    ItemEntry pop() {
        ItemEntry empty;
        empty.itemName = "";
        empty.price = 0;
        if (isEmpty()) {
            cout << "Cart is empty, nothing to undo." << endl;
            return empty;
        }
        return items[top--];
    }

    ItemEntry peek() {
        ItemEntry empty;
        empty.itemName = "";
        empty.price = 0;
        if (isEmpty()) {
            cout << "Cart is empty." << endl;
            return empty;
        }
        return items[top];
    }

    void display() {
        if (isEmpty()) {
            cout << "Cart is empty." << endl;
            return;
        }
        cout << "=== Current Cart ===" << endl;
        double total = 0;
        for (int i = 0; i <= top; i++) {
            cout << "  " << items[i].itemName << " - Rs." << items[i].price << endl;
            total += items[i].price;
        }
        cout << "  Subtotal: Rs." << total << endl;
    }
};

// ---- Stack for Transactions (Cashier History) ----

struct TransactionStack {
    Transaction transactions[100];
    int top;

    TransactionStack() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == 99;
    }

    void push(Transaction t) {
        if (isFull()) {
            cout << "Transaction history is full!" << endl;
            return;
        }
        transactions[++top] = t;
    }

    Transaction pop() {
        Transaction empty;
        if (isEmpty()) {
            cout << "No transactions found." << endl;
            return empty;
        }
        return transactions[top--];
    }

    Transaction peek() {
        Transaction empty;
        if (isEmpty()) {
            cout << "No transactions found." << endl;
            return empty;
        }
        return transactions[top];
    }

    void displayAll() {
        if (isEmpty()) {
            cout << "No transaction history." << endl;
            return;
        }
        cout << "=== Transaction History ===" << endl;
        for (int i = top; i >= 0; i--) {
            transactions[i].display();
        }
    }

    double getDailyTotal() {
        double total = 0;
        for (int i = 0; i <= top; i++) {
            total += transactions[i].totalPaid;
        }
        return total;
    }
};

#endif