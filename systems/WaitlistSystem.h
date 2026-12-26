#ifndef WAITLISTSYSTEM_H
#define WAITLISTSYSTEM_H

#include <iostream>
#include "../data_structures/CircularLinkedList.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
using namespace std;

struct WaitlistSystem {
    CircularLinkedList waitlist;
    int nextCustomerID;

    WaitlistSystem() {
        nextCustomerID = 1;
    }

    void addCustomer() {
        string name = readLine("Enter customer name: ");
        int partySize = readInt("Enter party size: ", 1, 50);
        string time = readLine("Enter arrival time: ");
        waitlist.addToWaitlist(Customer(nextCustomerID++, name, partySize, time));
    }

    void seatNext() {
        waitlist.seatNextCustomer();
    }

    void removeCustomer() {
        int id = readInt("Enter customer ID to remove: ", 1, 1000000);
        waitlist.removeCustomer(id);
    }

    void viewWaitlist() {
        waitlist.displayWaitlist();
        cout << "Total waiting: " << waitlist.getSize() << endl;
    }

    void showMenu() {
        printHeader("WAITLIST MANAGEMENT");
        cout << "1. Add Customer to Waitlist" << endl;
        cout << "2. Seat Next Customer" << endl;
        cout << "3. Remove Customer (Left)" << endl;
        cout << "4. View Waitlist" << endl;
        cout << "0. Back" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if (choice == 1) addCustomer();
            else if (choice == 2) seatNext();
            else if (choice == 3) removeCustomer();
            else if (choice == 4) viewWaitlist();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif