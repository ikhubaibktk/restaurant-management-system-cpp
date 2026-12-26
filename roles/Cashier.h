#ifndef CASHIER_H
#define CASHIER_H

#include <iostream>
#include "../systems/PaymentSystem.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
using namespace std;

struct Cashier {
    PaymentSystem& paymentSystem;

    Cashier(PaymentSystem& payment) : paymentSystem(payment) {
    }

    void showMenu() {
        printHeader("CASHIER PANEL");
        cout << "1. Process Payment" << endl;
        cout << "2. View Most Recent Transaction" << endl;
        cout << "3. View All Transactions" << endl;
        cout << "4. View Daily Revenue Total" << endl;
        cout << "0. Logout" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if (choice == 1) paymentSystem.processPayment();
            else if (choice == 2) paymentSystem.viewRecentTransaction();
            else if (choice == 3) paymentSystem.viewAllTransactions();
            else if (choice == 4) paymentSystem.viewDailyTotal();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif