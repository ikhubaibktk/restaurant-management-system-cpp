#ifndef ANALYTICSSYSTEM_H
#define ANALYTICSSYSTEM_H

#include <iostream>
#include "../data_structures/DoublyLinkedList.h"
#include "../data_structures/Stack.h"
#include "../systems/MenuSystem.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
using namespace std;

struct AnalyticsSystem {
    DoublyLinkedList& activeOrders;
    TransactionStack& transactionHistory;
    MenuSystem& menuSystem;

    AnalyticsSystem(DoublyLinkedList& orders, TransactionStack& txns, MenuSystem& menu)
        : activeOrders(orders), transactionHistory(txns), menuSystem(menu) {
    }

    void viewOrderCount() {
        cout << "Total Active Orders: " << activeOrders.getSize() << endl;
    }

    void viewDailyRevenue() {
        cout << "Daily Revenue: Rs." << transactionHistory.getDailyTotal() << endl;
    }

    void viewAllActiveOrders() {
        activeOrders.displayAll();
    }

    void viewAllTransactions() {
        transactionHistory.displayAll();
    }

    void viewFullMenu() {
        menuSystem.viewAllItems();
    }

    void showMenu() {
        printHeader("ANALYTICS (ADMIN)");
        cout << "1. View Active Order Count" << endl;
        cout << "2. View Daily Revenue" << endl;
        cout << "3. View All Active Orders" << endl;
        cout << "4. View All Transactions" << endl;
        cout << "5. View Full Menu" << endl;
        cout << "0. Back" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if (choice == 1) viewOrderCount();
            else if (choice == 2) viewDailyRevenue();
            else if (choice == 3) viewAllActiveOrders();
            else if (choice == 4) viewAllTransactions();
            else if (choice == 5) viewFullMenu();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif