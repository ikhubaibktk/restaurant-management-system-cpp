#ifndef MENUSYSTEM_H
#define MENUSYSTEM_H

#include <iostream>
#include <unordered_map>
#include "../data_structures/BST.h"
#include "../data_structures/SinglyLinkedList.h"
#include "../utils/Helpers.h"
#include "../utils/Input.h"
using namespace std;

struct MenuSystem {
    MenuBST menu;
    unordered_map<string, SinglyLinkedList> recipes;
    int nextID;

    MenuSystem() {
        nextID = 1;
        // Seed some default menu items
        menu.insert(MenuItem(nextID++, "Chicken Burger", "Fast Food", 350));
        menu.insert(MenuItem(nextID++, "Fries", "Snacks", 150));
        menu.insert(MenuItem(nextID++, "Zinger Burger", "Fast Food", 450));
        menu.insert(MenuItem(nextID++, "Pepsi", "Drinks", 100));
        menu.insert(MenuItem(nextID++, "Karahi", "Main Course", 800));
        menu.insert(MenuItem(nextID++, "Biryani", "Main Course", 500));
        menu.insert(MenuItem(nextID++, "Naan", "Bread", 30));
        menu.insert(MenuItem(nextID++, "Lassi", "Drinks", 120));

        // Seed some default recipes
        addRecipeStep("Chicken Burger", "Grill chicken patty for 5 minutes each side");
        addRecipeStep("Chicken Burger", "Toast the bun lightly");
        addRecipeStep("Chicken Burger", "Add lettuce, tomato, and sauce");
        addRecipeStep("Chicken Burger", "Assemble and wrap");

        addRecipeStep("Biryani", "Marinate chicken for 30 minutes");
        addRecipeStep("Biryani", "Fry onions until golden");
        addRecipeStep("Biryani", "Cook masala with chicken");
        addRecipeStep("Biryani", "Layer rice and steam for 20 minutes");
    }

    // True if a menu item with this name already exists (ignores letter case)
    bool nameExists(BSTNode* node, const string& lowerName) {
        if (node == NULL) return false;
        if (toLower(node->item.name) == lowerName) return true;
        return nameExists(node->left, lowerName) || nameExists(node->right, lowerName);
    }

    void addItem() {
        string name = readLine("Enter item name: ");
        if (nameExists(menu.root, toLower(name))) {
            cout << name << " is already on the menu." << endl;
            return;
        }
        string category = readLine("Enter category: ");
        double price = readAmount("Enter price: Rs.", 1, 1000000);
        menu.insert(MenuItem(nextID++, name, category, price));
    }

    void toggleAvailability() {
        viewAllItems();
        int id = readInt("Enter item ID to change: ", 1, 1000000);
        MenuItem* item = menu.findByID(id);
        if (item == NULL) {
            cout << "Item not found." << endl;
            return;
        }
        item->available = !item->available;
        cout << item->name << " is now " << (item->available ? "Available" : "Unavailable") << endl;
    }

    // Recipes are keyed by lower-case dish name, so "biryani" finds "Biryani"
    void addRecipeStep(const string& dishName, const string& step) {
        recipes[toLower(dishName)].insertAtTail(step);
    }

    bool removeRecipeStep(const string& dishName, const string& step) {
        if (!recipeExists(dishName)) return false;
        return recipes[toLower(dishName)].deleteByStep(step);
    }

    void viewRecipeSteps(const string& dishName) {
        if (recipeExists(dishName)) {
            recipes[toLower(dishName)].displayAll(dishName);
        } else {
            cout << "No recipe found for " << dishName << ". Please ask Admin to add it." << endl;
        }
    }

    bool recipeExists(const string& dishName) {
        unordered_map<string, SinglyLinkedList>::iterator it = recipes.find(toLower(dishName));
        return it != recipes.end() && it->second.getSize() > 0;
    }

    void removeItem() {
        int id = readInt("Enter item ID to remove: ", 1, 1000000);
        menu.deleteItem(id);
    }

    void viewAllItems() {
        menu.displaySortedByPrice();
    }

    void viewByPriceRange() {
        double minP = readAmount("Enter min price: Rs.", 0, 1000000);
        double maxP = readAmount("Enter max price: Rs.", 0, 1000000);
        if (minP > maxP) swap(minP, maxP);
        menu.displayByPriceRange(minP, maxP);
    }

    MenuItem* getItemByID(int id) {
        return menu.findByID(id);
    }

    void showMenu() {
        printHeader("MENU MANAGEMENT");
        cout << "1. Add Menu Item" << endl;
        cout << "2. Remove Menu Item" << endl;
        cout << "3. View All Items (Sorted by Price)" << endl;
        cout << "4. Search by Price Range" << endl;
        cout << "5. Mark Item Available / Unavailable" << endl;
        cout << "0. Back" << endl;
        printLine();
    }

    void run() {
        int choice;
        do {
            showMenu();
            choice = readChoice();
            if (choice == 1) addItem();
            else if (choice == 2) removeItem();
            else if (choice == 3) viewAllItems();
            else if (choice == 4) viewByPriceRange();
            else if (choice == 5) toggleAvailability();
            else if (choice != 0) cout << "Invalid choice." << endl;
        } while (choice != 0);
    }
};

#endif