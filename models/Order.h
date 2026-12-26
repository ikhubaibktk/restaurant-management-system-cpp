#ifndef ORDER_H
#define ORDER_H

#include <iostream>
using namespace std;

const int MAX_ORDER_ITEMS = 20;

class Order {
public:
    int orderID;
    int tableNo;
    string items[MAX_ORDER_ITEMS];
    double prices[MAX_ORDER_ITEMS];
    int itemCount;
    string status;   // PENDING, COOKING, READY, PAID
    string orderTime;
    int priority;    // 1 = Urgent, 2 = Normal, 3 = Low  (lower number = higher priority)
    int prepTime;    // estimated preparation time in minutes

    Order() {
        orderID = 0;
        tableNo = 0;
        itemCount = 0;
        status = "PENDING";
        orderTime = "";
        priority = 2;
        prepTime = 15;
    }

    Order(int orderID, int tableNo, string orderTime) {
        this->orderID = orderID;
        this->tableNo = tableNo;
        this->orderTime = orderTime;
        this->itemCount = 0;
        this->status = "PENDING";
        this->priority = 2;
        this->prepTime = 15;
    }

    void addItem(string itemName, double price) {
        if (itemCount < MAX_ORDER_ITEMS) {
            items[itemCount] = itemName;
            prices[itemCount] = price;
            itemCount++;
        }
    }

    double getTotal() {
        double total = 0;
        for (int i = 0; i < itemCount; i++) {
            total += prices[i];
        }
        return total;
    }

    string getPriorityLabel() {
        if (priority == 1) return "URGENT";
        if (priority == 2) return "NORMAL";
        return "LOW";
    }

    void display() {
        cout << "Order ID: " << orderID << " | Table: " << tableNo
             << " | Status: " << status << " | Priority: " << getPriorityLabel()
             << " | PrepTime: " << prepTime << "min | Time: " << orderTime << endl;
        for (int i = 0; i < itemCount; i++) {
            cout << "  - " << items[i] << " : Rs." << prices[i] << endl;
        }
        cout << "  Total: Rs." << getTotal() << endl;
    }
};

#endif