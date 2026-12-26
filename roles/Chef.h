#ifndef CHEF_H
#define CHEF_H

#include <iostream>
#include "../systems/KitchenSystem.h"
#include "../utils/Helpers.h"
using namespace std;

struct Chef {
    KitchenSystem& kitchenSystem;

    Chef(KitchenSystem& kitchen) : kitchenSystem(kitchen) {
    }

    void showMenu() {
        kitchenSystem.showMenu();
    }

    void run() {
        kitchenSystem.run();
    }
};

#endif