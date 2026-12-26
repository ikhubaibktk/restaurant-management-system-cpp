#ifndef ORDERSYSTEM_H
#define ORDERSYSTEM_H

#include <iostream>
#include "../data_structures/Stack.h"
#include "../data_structures/Queue.h"
#include "../data_structures/DoublyLinkedList.h"
#include "../systems/MenuSystem.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
#include "../models/TableStatus.h"
using namespace std;

struct OrderSystem {
    CartStack cart;          // Waiter's current order (undo/redo)
    CartStack redoStack;     // Redo buffer
    DoublyLinkedList& activeOrders;
    KitchenQueue& kitchenQueue;
    MenuSystem& menuSystem;
    TableStatus& tableStatus;
    int nextOrderID;
    int currentTableNo;
    bool orderInProgress;

    OrderSystem(DoublyLinkedList& orders, KitchenQueue& queue, MenuSystem& menu, TableStatus& tables)
        : activeOrders(orders), kitchenQueue(queue), menuSystem(menu), tableStatus(tables) {
        nextOrderID = 1;
        currentTableNo = 0;
        orderInProgress = false;
    }

    void startOrder() {
        if (orderInProgress) {
            cout << "An order is already in progress. Submit or cancel it first." << endl;
            return;
        }
        currentTableNo = readInt("Enter table number: ", 1, TABLE_COUNT);
        cart = CartStack();    // reset cart
        redoStack = CartStack();
        orderInProgress = true;
        cout << "Order started for Table " << currentTableNo << endl;
    }

    void addItemToCart() {
        if (!orderInProgress) {
            cout << "No order in progress. Start an order first." << endl;
            return;
        }
        if (cart.isFull()) {
            cout << "Cart is full (max " << MAX_ORDER_ITEMS << " items). Submit this order first." << endl;
            return;
        }
        menuSystem.viewAllItems();
        int itemID = readInt("Enter item ID to add: ", 1, 1000000);
        MenuItem* item = menuSystem.getItemByID(itemID);
        if (item == NULL) {
            cout << "Item not found." << endl;
            return;
        }
        if (!item->available) {
            cout << item->name << " is currently unavailable." << endl;
            return;
        }
        cart.push(item->name, item->price);
        redoStack = CartStack();  // clear redo on new action
        cout << item->name << " added to cart." << endl;
    }

    void undoLastItem() {
        if (!orderInProgress) {
            cout << "No order in progress." << endl;
            return;
        }
        ItemEntry removed = cart.pop();
        if (removed.itemName != "") {
            redoStack.push(removed.itemName, removed.price);
            cout << "Undo: removed " << removed.itemName << endl;
        }
    }

    void redoLastItem() {
        if (!orderInProgress) {
            cout << "No order in progress." << endl;
            return;
        }
        ItemEntry restored = redoStack.pop();
        if (restored.itemName != "") {
            cart.push(restored.itemName, restored.price);
            cout << "Redo: added back " << restored.itemName << endl;
        }
    }

    void viewCart() {
        if (!orderInProgress) {
            cout << "No order in progress." << endl;
            return;
        }
        cart.display();
    }

    void submitOrder() {
        if (!orderInProgress) {
            cout << "No order in progress." << endl;
            return;
        }
        if (cart.isEmpty()) {
            cout << "Cart is empty. Add items before submitting." << endl;
            return;
        }
        // Check first: otherwise the order would be billed but never reach the kitchen
        if (kitchenQueue.isFull()) {
            cout << "Kitchen queue is full. Please try again shortly (cart is kept)." << endl;
            return;
        }
        Order newOrder(nextOrderID++, currentTableNo, getTimestamp());
        for (int i = 0; i <= cart.top; i++) {
            newOrder.addItem(cart.items[i].itemName, cart.items[i].price);
        }
        activeOrders.insertAtTail(newOrder);
        kitchenQueue.enqueue(newOrder);
        tableStatus.occupied[currentTableNo] = true;
        cart = CartStack();
        redoStack = CartStack();
        orderInProgress = false;
        cout << "Order #" << newOrder.orderID << " submitted for Table " << currentTableNo << endl;
    }

    void cancelOrder() {
        if (!orderInProgress) {
            cout << "No order in progress." << endl;
            return;
        }
        cart = CartStack();
        redoStack = CartStack();
        orderInProgress = false;
        cout << "Order cancelled." << endl;
    }

    void showMenu() {
        printHeader("ORDER SYSTEM");
        cout << "1. Start New Order" << endl;
        cout << "2. Add Item to Cart" << endl;
        cout << "3. Undo Last Item" << endl;
        cout << "4. Redo Last Item" << endl;
        cout << "5. View Cart" << endl;
        cout << "6. Submit Order" << endl;
        cout << "7. Cancel Order" << endl;
        cout << "0. Back" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if (choice == 1) startOrder();
            else if (choice == 2) addItemToCart();
            else if (choice == 3) undoLastItem();
            else if (choice == 4) redoLastItem();
            else if (choice == 5) viewCart();
            else if (choice == 6) submitOrder();
            else if (choice == 7) cancelOrder();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif