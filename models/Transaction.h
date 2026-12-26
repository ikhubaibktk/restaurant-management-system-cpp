#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
using namespace std;

class Transaction {
public:
    int transactionID;
    int orderID;
    int tableNo;
    double amount;
    double tax;
    double totalPaid;
    string paymentMethod;
    string time;

    Transaction() {
        transactionID = 0;
        orderID = 0;
        tableNo = 0;
        amount = 0;
        tax = 0;
        totalPaid = 0;
        paymentMethod = "";
        time = "";
    }

    Transaction(int transactionID, int orderID, int tableNo, double amount, string paymentMethod, string time) {
        this->transactionID = transactionID;
        this->orderID = orderID;
        this->tableNo = tableNo;
        this->amount = amount;
        this->tax = amount * 0.10;
        this->totalPaid = amount + this->tax;
        this->paymentMethod = paymentMethod;
        this->time = time;
    }

    void display() {
        cout << "TXN ID: " << transactionID << " | Order: " << orderID
             << " | Table: " << tableNo << " | Amount: Rs." << amount
             << " | Tax: Rs." << tax << " | Total: Rs." << totalPaid
             << " | " << paymentMethod << " | " << time << endl;
    }
};

#endif