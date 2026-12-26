#ifndef ADMIN_H
#define ADMIN_H

#include <iostream>
#include "../systems/MenuSystem.h"
#include "../systems/AnalyticsSystem.h"
#include "../data_structures/SinglyLinkedList.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
using namespace std;

struct Admin {
    MenuSystem& menuSystem;
    AnalyticsSystem& analytics;

    string currentRecipeDish;

    Admin(MenuSystem& menu, AnalyticsSystem& anal)
        : menuSystem(menu), analytics(anal) {
        currentRecipeDish = "";
    }

    void manageMenu() {
        menuSystem.run();
    }

    void manageRecipes() {
        int choice;
        do {
            printHeader("RECIPE MANAGEMENT");
            cout << "1. Set Dish Name" << endl;
            cout << "2. Add Recipe Step" << endl;
            cout << "3. Remove Recipe Step" << endl;
            cout << "4. View Recipe Steps" << endl;
            cout << "0. Back" << endl;
            printLine();
            choice = readChoice();

            if (choice == 1) {
                currentRecipeDish = readLine("Enter dish name: ");
                cout << "Dish set to: " << currentRecipeDish << endl;
            } else if (choice == 2) {
                if (currentRecipeDish == "") {
                    cout << "Set a dish name first." << endl;
                } else {
                    string step = readLine("Enter step: ");
                    menuSystem.addRecipeStep(currentRecipeDish, step);
                    cout << "Step added." << endl;
                }
            } else if (choice == 3) {
                if (currentRecipeDish == "") {
                    cout << "Set a dish name first." << endl;
                } else {
                    string step = readLine("Enter exact step text to remove: ");
                    if (menuSystem.removeRecipeStep(currentRecipeDish, step)) {
                        cout << "Step removed." << endl;
                    } else {
                        cout << "No step with that exact text." << endl;
                    }
                }
            } else if (choice == 4) {
                if (currentRecipeDish == "") {
                    cout << "Set a dish name first." << endl;
                } else {
                    menuSystem.viewRecipeSteps(currentRecipeDish);
                }
            } else if (choice != 0) {
                cout << "Invalid choice." << endl;
            }
        } while (choice != 0);
    }

    void viewAnalytics() {
        analytics.run();
    }

    void showMenu() {
        printHeader("ADMIN PANEL");
        cout << "1. Manage Menu" << endl;
        cout << "2. Manage Recipes" << endl;
        cout << "3. View Analytics" << endl;
        cout << "0. Logout" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if (choice == 1) manageMenu();
            else if (choice == 2) manageRecipes();
            else if (choice == 3) viewAnalytics();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif