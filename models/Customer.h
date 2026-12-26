#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
using namespace std;

class Customer {
public:
    int id;
    string name;
    int partySize;
    string arrivalTime;
    bool seated;

    Customer() {
        id = 0;
        name = "";
        partySize = 0;
        arrivalTime = "";
        seated = false;
    }

    Customer(int id, string name, int partySize, string arrivalTime) {
        this->id = id;
        this->name = name;
        this->partySize = partySize;
        this->arrivalTime = arrivalTime;
        this->seated = false;
    }

    void display() {
        cout << "ID: " << id << " | " << name << " | Party: " << partySize
             << " | Arrived: " << arrivalTime << endl;
    }
};

#endif