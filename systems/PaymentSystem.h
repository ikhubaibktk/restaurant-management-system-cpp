#ifndef PAYMENTSYSTEM_H
#define PAYMENTSYSTEM_H

#include <iostream>
#include "../data_structures/Stack.h"
#include "../data_structures/DoublyLinkedList.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
#include "../models/TableStatus.h"
using namespace std;

struct PaymentSystem {
    TransactionStack transactionHistory;
    DoublyLinkedList& activeOrders;
    TableStatus& tableStatus;
    int nextTransactionID;

    PaymentSystem(DoublyLinkedList& orders, TableStatus& tables)
        : activeOrders(orders), tableStatus(tables) {
        nextTransactionID = 1;
    }

    void processPayment() {
        if (transactionHistory.isFull()) {   // never remove an order we cannot record
            cout << "Transaction history is full. Payment cannot be processed." << endl;
            return;
        }
        int tableNo = readInt("Enter table number to process payment: ", 1, TABLE_COUNT);

        DLLNode* node = activeOrders.findByTableNo(tableNo);
        if (node == NULL) {
            cout << "No active order found for Table " << tableNo << endl;
            return;
        }
        // A table may have several orders: bill the oldest one that is READY
        DLLNode* ready = node;
        while (ready != NULL && !(ready->order.tableNo == tableNo && ready->order.status == "READY")) {
            ready = ready->next;
        }
        if (ready == NULL) {
            cout << "Order is not ready yet. Current status: " << node->order.status << endl;
            return;
        }
        node = ready;

        // Show receipt
        cout << endl;
        printLine();
        cout << "           RECEIPT" << endl;
        printLine();
        node->order.display();
        double subtotal = node->order.getTotal();
        double tax = subtotal * 0.10;
        double total = subtotal + tax;
        cout << "  Subtotal : Rs." << subtotal << endl;
        cout << "  Tax (10%): Rs." << tax << endl;
        cout << "  TOTAL    : Rs." << total << endl;
        printLine();

        string method;
        while (method.empty()) {
            string input = toLower(readLine("Payment method (Cash/Card, or 0 to cancel): "));
            if (input == "cash") method = "Cash";
            else if (input == "card") method = "Card";
            else if (input == "0") {
                cout << "Payment cancelled." << endl;
                return;
            } else {
                cout << "Please type Cash or Card." << endl;
            }
        }

        Transaction txn(nextTransactionID++, node->order.orderID, tableNo, subtotal, method, getTimestamp());
        transactionHistory.push(txn);

        activeOrders.deleteByOrderID(node->order.orderID);
        cout << "Payment successful! Thank you." << endl;

        if (activeOrders.findByTableNo(tableNo) == NULL) {
            tableStatus.occupied[tableNo] = false;
            cout << "Table " << tableNo << " is now free." << endl;
        } else {
            cout << "Table " << tableNo << " still has unpaid orders." << endl;
        }
    }

    void viewRecentTransaction() {
        Transaction t = transactionHistory.peek();
        if (t.transactionID != 0) {
            cout << "=== Most Recent Transaction ===" << endl;
            t.display();
        }
    }

    void viewAllTransactions() {
        transactionHistory.displayAll();
    }

    void viewDailyTotal() {
        double total = transactionHistory.getDailyTotal();
        cout << "=== Daily Revenue ===" << endl;
        cout << "Total Collected: Rs." << total << endl;
    }

    void showMenu() {
        printHeader("PAYMENT SYSTEM (CASHIER)");
        cout << "1. Process Payment" << endl;
        cout << "2. View Most Recent Transaction" << endl;
        cout << "3. View All Transactions" << endl;
        cout << "4. View Daily Revenue Total" << endl;
        cout << "0. Back" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if (choice == 1) processPayment();
            else if (choice == 2) viewRecentTransaction();
            else if (choice == 3) viewAllTransactions();
            else if (choice == 4) viewDailyTotal();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif