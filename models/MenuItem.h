#ifndef MENUITEM_H
#define MENUITEM_H

#include <iostream>
using namespace std;

class MenuItem {
public:
    int id;
    string name;
    string category;
    double price;
    bool available;

    MenuItem() {
        id = 0;
        name = "";
        category = "";
        price = 0.0;
        available = true;
    }

    MenuItem(int id, string name, string category, double price) {
        this->id = id;
        this->name = name;
        this->category = category;
        this->price = price;
        this->available = true;
    }

    void display() {
        cout << "ID: " << id << " | " << name << " | " << category
             << " | Rs." << price << " | " << (available ? "Available" : "Unavailable") << endl;
    }
};

#endif