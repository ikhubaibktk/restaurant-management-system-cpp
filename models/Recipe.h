#ifndef RECIPE_H
#define RECIPE_H

#include <iostream>
using namespace std;

class Recipe {
public:
    int recipeID;
    string dishName;
    string steps[20];
    int stepCount;

    Recipe() {
        recipeID = 0;
        dishName = "";
        stepCount = 0;
    }

    Recipe(int recipeID, string dishName) {
        this->recipeID = recipeID;
        this->dishName = dishName;
        this->stepCount = 0;
    }

    void addStep(string step) {
        if (stepCount < 20) {
            steps[stepCount] = step;
            stepCount++;
        }
    }

    void display() {
        cout << "Recipe: " << dishName << " (ID: " << recipeID << ")" << endl;
        for (int i = 0; i < stepCount; i++) {
            cout << "  Step " << (i + 1) << ": " << steps[i] << endl;
        }
    }
};

#endif