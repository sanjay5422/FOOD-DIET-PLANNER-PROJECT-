#ifndef MEAL_H
#define MEAL_H

#include "FoodItem.h"
#include <string>

using namespace std;

/**
 * Derived Class - Meal
 * Inherits from FoodItem
 * Adds meal type and operator overloading for calories
 */
class Meal : public FoodItem {
private:
    string mealType; // Breakfast, Lunch, Dinner, Snack

public:
    // Constructor
    Meal(string n = "", double c = 0, string type = "") 
        : FoodItem(n, c), mealType(type) {}

    // Getters
    string getMealType() const { return mealType; }
    void setMealType(string type) { mealType = type; }

    // Operator Overloading for + (to add calories)
    Meal operator+(const Meal &m) const {
        Meal total;
        total.calories = this->calories + m.calories;
        total.name = "Combined Meals";
        total.mealType = "Mixed";
        return total;
    }

    // Operator Overloading for += 
    Meal& operator+=(const Meal &m) {
        this->calories += m.calories;
        return *this;
    }

    // Display method (overridden)
    void display() const override {
        cout << "[" << mealType << "] " << name << " - " << calories << " kcal" << endl;
    }
};

#endif
