#ifndef BST_H
#define BST_H

#include <iostream>
#include "../models/MenuItem.h"
using namespace std;

struct BSTNode {
    MenuItem item;
    BSTNode* left;
    BSTNode* right;

    BSTNode(MenuItem item) {
        this->item = item;
        left = NULL;
        right = NULL;
    }
};

struct MenuBST {
    BSTNode* root;

    MenuBST() {
        root = NULL;
    }

    ~MenuBST() {
        destroy(root);
    }

    // The tree owns its nodes, so copying is not allowed
    MenuBST(const MenuBST&) = delete;
    MenuBST& operator=(const MenuBST&) = delete;

    void destroy(BSTNode* node) {
        if (node == NULL) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

    // Insert by price
    BSTNode* insert(BSTNode* node, MenuItem item) {
        if (node == NULL) {
            return new BSTNode(item);
        }
        if (item.price < node->item.price) {
            node->left = insert(node->left, item);
        } else {
            node->right = insert(node->right, item);
        }
        return node;
    }

    void insert(MenuItem item) {
        root = insert(root, item);
        cout << "Menu item added: " << item.name << " at Rs." << item.price << endl;
    }

    // Search by ID
    BSTNode* searchByID(BSTNode* node, int id) {
        if (node == NULL) return NULL;
        if (node->item.id == id) return node;
        BSTNode* leftResult = searchByID(node->left, id);
        if (leftResult != NULL) return leftResult;
        return searchByID(node->right, id);
    }

    MenuItem* findByID(int id) {
        BSTNode* found = searchByID(root, id);
        if (found == NULL) return NULL;
        return &found->item;
    }

    // In-order traversal: displays items sorted by price
    void inOrder(BSTNode* node) {
        if (node == NULL) return;
        inOrder(node->left);
        node->item.display();
        inOrder(node->right);
    }

    void displaySortedByPrice() {
        if (root == NULL) {
            cout << "Menu is empty." << endl;
            return;
        }
        cout << "=== Menu (Sorted by Price) ===" << endl;
        inOrder(root);
    }

    // Range query: show items within a price range, returns how many matched
    int rangeQuery(BSTNode* node, double minPrice, double maxPrice) {
        if (node == NULL) return 0;
        int found = 0;
        if (node->item.price > minPrice) {
            found += rangeQuery(node->left, minPrice, maxPrice);
        }
        if (node->item.price >= minPrice && node->item.price <= maxPrice) {
            node->item.display();
            found++;
        }
        // <= because items with an equal price are stored in the right subtree
        if (node->item.price <= maxPrice) {
            found += rangeQuery(node->right, minPrice, maxPrice);
        }
        return found;
    }

    void displayByPriceRange(double minPrice, double maxPrice) {
        if (root == NULL) {
            cout << "Menu is empty." << endl;
            return;
        }
        cout << "=== Menu Items (Rs." << minPrice << " - Rs." << maxPrice << ") ===" << endl;
        if (rangeQuery(root, minPrice, maxPrice) == 0) {
            cout << "No items in this price range." << endl;
        }
    }

    // Delete by ID
    BSTNode* findMin(BSTNode* node) {
        while (node->left != NULL) {
            node = node->left;
        }
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, int id) {
        if (node == NULL) return NULL;
        if (node->item.id == id) {
            if (node->left == NULL) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == NULL) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* minNode = findMin(node->right);
            node->item = minNode->item;
            node->right = deleteNode(node->right, minNode->item.id);
        } else {
            node->left = deleteNode(node->left, id);
            node->right = deleteNode(node->right, id);
        }
        return node;
    }

    void deleteItem(int id) {
        if (findByID(id) == NULL) {
            cout << "Item ID " << id << " not found." << endl;
            return;
        }
        root = deleteNode(root, id);
        cout << "Menu item removed (ID: " << id << ")" << endl;
    }

    // Count total items
    int countNodes(BSTNode* node) {
        if (node == NULL) return 0;
        return 1 + countNodes(node->left) + countNodes(node->right);
    }

    int totalItems() {
        return countNodes(root);
    }
};

#endif