#ifndef FOODITEM_H
#define FOODITEM_H

#include <string>
#include <iostream>

using namespace std;

/**
 * Base Class - FoodItem
 * Stores basic details like food name and calories
 */
class FoodItem {
protected:
    string name;
    double calories;

public:
    // Constructor
    FoodItem(string n = "", double c = 0) : name(n), calories(c) {}

    // Virtual Destructor
    virtual ~FoodItem() {}

    // Getters
    double getCalories() const { return calories; }
    string getName() const { return name; }

    // Display method
    virtual void display() const {
        cout << "Food: " << name << " | Calories: " << calories << " kcal" << endl;
    }
};

#endif
