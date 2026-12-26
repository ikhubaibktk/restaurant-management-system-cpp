#ifndef KITCHENSYSTEM_H
#define KITCHENSYSTEM_H

#include <iostream>
#include "../data_structures/Queue.h"
#include "../data_structures/DoublyLinkedList.h"
#include "../data_structures/SinglyLinkedList.h"
#include "../systems/MenuSystem.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
using namespace std;

struct KitchenSystem {
    KitchenQueue& kitchenQueue;             // original FIFO queue (kept for normal orders)
    PriorityKitchenQueue priorityQueue;     // priority-based kitchen scheduling
    DoublyLinkedList& activeOrders;
    MenuSystem& menuSystem;

    KitchenSystem(KitchenQueue& queue, DoublyLinkedList& orders, MenuSystem& menu)
        : kitchenQueue(queue), activeOrders(orders), menuSystem(menu) {
    }

    // ---- FIFO Queue (original) ----

    void viewFIFOQueue() {
        kitchenQueue.displayAll();
    }

    void processNextFIFO() {
        if (kitchenQueue.isEmpty()) {
            cout << "No orders in FIFO kitchen queue." << endl;
            return;
        }
        startCooking(kitchenQueue.dequeue(), "FIFO");
    }

    // Set status on the shared active order, then show that up-to-date record
    void startCooking(const Order& o, const string& mode) {
        cout << "=== Now Cooking (" << mode << ") ===" << endl;
        activeOrders.updateStatus(o.orderID, "COOKING");
        DLLNode* node = activeOrders.findByOrderID(o.orderID);
        if (node != NULL) node->order.display();
    }

    // ---- Priority Queue ----

    void addToPriorityQueue() {
        // Pull the front of the FIFO queue and let chef assign priority + prepTime
        if (kitchenQueue.isEmpty()) {
            cout << "No orders in FIFO queue to escalate." << endl;
            return;
        }
        if (priorityQueue.isFull()) {      // check before dequeuing so nothing is lost
            cout << "Priority kitchen queue is full!" << endl;
            return;
        }
        Order o = kitchenQueue.dequeue();

        cout << "Order #" << o.orderID << " | Table: " << o.tableNo << endl;
        o.priority = readInt("Set priority (1=Urgent, 2=Normal, 3=Low): ", 1, 3);
        o.prepTime = readInt("Set estimated prep time (minutes): ", 1, 600);

        // Keep the shared active order in step with the queue copy
        DLLNode* node = activeOrders.findByOrderID(o.orderID);
        if (node != NULL) {
            node->order.priority = o.priority;
            node->order.prepTime = o.prepTime;
        }

        priorityQueue.enqueue(o);
    }

    void viewPriorityQueue() {
        priorityQueue.displayAll();
    }

    void processNextPriority() {
        if (priorityQueue.isEmpty()) {
            cout << "No orders in priority queue." << endl;
            return;
        }
        startCooking(priorityQueue.dequeue(), "Priority");
    }

    // ---- Prep Time Optimization ----

    void showPrepSchedule() {
        priorityQueue.showPrepSchedule();
    }

    // ---- Shared ----

    void markOrderReady() {
        int orderID = readInt("Enter Order ID to mark as READY: ", 1, 1000000);
        DLLNode* node = activeOrders.findByOrderID(orderID);
        if (node == NULL) {
            cout << "Order #" << orderID << " not found." << endl;
        } else if (node->order.status != "COOKING") {
            cout << "Only an order that is COOKING can be marked READY. Current status: "
                 << node->order.status << endl;
        } else {
            activeOrders.updateStatus(orderID, "READY");
        }
    }

    void viewAllActiveOrders() {
        activeOrders.displayAll();
    }

    void showRecipeSteps() {
        string dishName = readLine("Enter dish name to view recipe: ");
        menuSystem.viewRecipeSteps(dishName);
    }

    void showMenu() {
        printHeader("KITCHEN SYSTEM (CHEF)");
        cout << "--- FIFO Queue ---" << endl;
        cout << "1. View FIFO Kitchen Queue" << endl;
        cout << "2. Process Next Order (FIFO)" << endl;
        cout << "--- Priority Queue ---" << endl;
        cout << "3. Move Order to Priority Queue" << endl;
        cout << "4. View Priority Queue" << endl;
        cout << "5. Process Next Order (Priority)" << endl;
        cout << "6. View Preparation Schedule" << endl;
        cout << "--- General ---" << endl;
        cout << "7. Mark Order as Ready" << endl;
        cout << "8. View All Active Orders" << endl;
        cout << "9. View Recipe Steps" << endl;
        cout << "0. Back" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if      (choice == 1) viewFIFOQueue();
            else if (choice == 2) processNextFIFO();
            else if (choice == 3) addToPriorityQueue();
            else if (choice == 4) viewPriorityQueue();
            else if (choice == 5) processNextPriority();
            else if (choice == 6) showPrepSchedule();
            else if (choice == 7) markOrderReady();
            else if (choice == 8) viewAllActiveOrders();
            else if (choice == 9) showRecipeSteps();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif