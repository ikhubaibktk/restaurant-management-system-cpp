#ifndef WAITER_H
#define WAITER_H

#include <iostream>
#include "../systems/WaitlistSystem.h"
#include "../systems/OrderSystem.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
#include "../models/TableStatus.h"
#include "../data_structures/DoublyLinkedList.h"
using namespace std;

struct Waiter {
    WaitlistSystem& waitlistSystem;
    OrderSystem& orderSystem;

    DoublyLinkedList& activeOrders;
    TableStatus& tableStatus;

    Waiter(WaitlistSystem& waitlist, OrderSystem& orders, DoublyLinkedList& active, TableStatus& tables)
        : waitlistSystem(waitlist), orderSystem(orders), activeOrders(active), tableStatus(tables) {
    }

    void manageWaitlist() {
        waitlistSystem.run();
    }

    void manageOrders() {
        orderSystem.run();
    }

    void viewTables() {
        printHeader("TABLE STATUS");
        for (int i = 1; i <= TABLE_COUNT; i++) {
            cout << "Table " << i << ": " << (tableStatus.occupied[i] ? "Occupied" : "Free") << endl;
        }
    }

    int readTableNo(const string& action) {
        return readInt("Enter table number to " + action + " (1-" + to_string(TABLE_COUNT) + "): ",
                       1, TABLE_COUNT);
    }

    void assignTable() {
        int tableNo = readTableNo("assign");
        if (tableStatus.occupied[tableNo]) {
            cout << "Table " << tableNo << " is already occupied." << endl;
        } else {
            tableStatus.occupied[tableNo] = true;
            cout << "Table " << tableNo << " is now occupied." << endl;
        }
    }

    void freeTable() {
        int tableNo = readTableNo("free");
        if (activeOrders.findByTableNo(tableNo) != NULL) {
            cout << "Table " << tableNo << " has an unpaid order. Process payment first." << endl;
            return;
        }
        tableStatus.occupied[tableNo] = false;
        cout << "Table " << tableNo << " is now free." << endl;
    }

    void showMenu() {
        printHeader("WAITER PANEL");
        cout << "1. Manage Waitlist" << endl;
        cout << "2. Manage Orders" << endl;
        cout << "3. View Tables" << endl;
        cout << "4. Assign Table" << endl;
        cout << "5. Free Table" << endl;
        cout << "0. Logout" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if (choice == 1) manageWaitlist();
            else if (choice == 2) manageOrders();
            else if (choice == 3) viewTables();
            else if (choice == 4) assignTable();
            else if (choice == 5) freeTable();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif