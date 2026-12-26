#include <iostream>
#include <iomanip>
#include "data_structures/DoublyLinkedList.h"
#include "data_structures/Queue.h"
#include "systems/MenuSystem.h"
#include "systems/WaitlistSystem.h"
#include "systems/OrderSystem.h"
#include "systems/KitchenSystem.h"
#include "systems/PaymentSystem.h"
#include "systems/AnalyticsSystem.h"
#include "roles/Admin.h"
#include "roles/Waiter.h"
#include "roles/Chef.h"
#include "roles/Cashier.h"
#include "utils/Helpers.h"
#include "utils/Input.h"
#include "models/TableStatus.h"
using namespace std;

int main() {

    // Print large amounts in full (not as 1.23457e+06)
    cout << setprecision(12);

    // ---- Shared Data Structures ----
    DoublyLinkedList activeOrders;
    KitchenQueue kitchenQueue;
    TableStatus tableStatus;

    // ---- Systems ----
    MenuSystem menuSystem;
    WaitlistSystem waitlistSystem;
    OrderSystem orderSystem(activeOrders, kitchenQueue, menuSystem, tableStatus);
    KitchenSystem kitchenSystem(kitchenQueue, activeOrders, menuSystem);
    PaymentSystem paymentSystem(activeOrders, tableStatus);
    AnalyticsSystem analyticsSystem(activeOrders, paymentSystem.transactionHistory, menuSystem);

    // ---- Roles ----
    Admin admin(menuSystem, analyticsSystem);
    Waiter waiter(waitlistSystem, orderSystem, activeOrders, tableStatus);
    Chef chef(kitchenSystem);
    Cashier cashier(paymentSystem);

    // ---- Main Login Loop ----
    int choice;
    do {
        printHeader("RESTAURANT MANAGEMENT SYSTEM");
        cout << "Login as:" << endl;
        cout << "1. Admin" << endl;
        cout << "2. Waiter" << endl;
        cout << "3. Chef" << endl;
        cout << "4. Cashier" << endl;
        cout << "0. Exit" << endl;
        printLine();
        choice = readChoice();

        if (choice == 1) admin.run();
        else if (choice == 2) waiter.run();
        else if (choice == 3) chef.run();
        else if (choice == 4) cashier.run();
        else if (choice == 0) cout << "Goodbye!" << endl;
        else cout << "Invalid choice." << endl;

    } while (choice != 0);

    return 0;
}