#ifndef USER_H
#define USER_H

#include "Meal.h"
#include <vector>
#include <fstream>
#include <string>
#include <iostream>

using namespace std;

/**
 * User Class
 * Stores user details and manages meals
 */
class User {
private:
    string userName;
    int age;
    string goal; // Weight Loss, Muscle Gain, etc.
    vector<Meal> meals;

public:
    // Constructor
    User(string name = "", int a = 0, string g = "") 
        : userName(name), age(a), goal(g) {}

    // Getters
    string getUserName() const { return userName; }
    int getAge() const { return age; }
    string getGoal() const { return goal; }
    int getMealCount() const { return meals.size(); }

    // Add meal
    void addMeal(const Meal &m) {
        meals.push_back(m);
    }

    // Calculate total calories
    double calculateTotalCalories() const {
        double total = 0;
        for (const auto &m : meals)
            total += m.getCalories();
        return total;
    }

    // Get all meals
    const vector<Meal>& getMeals() const {
        return meals;
    }

    // Display diet summary
    void displayDiet() const {
        cout << "\n========== Diet Summary ==========" << endl;
        cout << "User: " << userName << endl;
        cout << "Age: " << age << " | Goal: " << goal << endl;
        cout << "\nMeals of the Day:" << endl;
        cout << "---------------------------------" << endl;
        
        for (const auto &m : meals)
            m.display();

        cout << "---------------------------------" << endl;
        cout << "Total Calories: " << calculateTotalCalories() << " kcal" << endl;
        cout << "=================================\n" << endl;
    }

    // Save to file
    void saveToFile(const string &filename = "diet_plan.txt") const {
        ofstream fout(filename, ios::app);
        
        if (!fout.is_open()) {
            cerr << "Error: Could not open file " << filename << endl;
            return;
        }

        fout << "User: " << userName << "\n";
        fout << "Age: " << age << "\n";
        fout << "Goal: " << goal << "\n";
        fout << "Meals:\n";
        
        for (const auto &m : meals) {
            fout << "  - [" << m.getMealType() << "] " 
                 << m.getName() << " (" << m.getCalories() << " kcal)\n";
        }
        
        fout << "Total Calories: " << calculateTotalCalories() << " kcal\n";
        fout << "-----------------------------------------\n\n";
        fout.close();
    }

    // Clear all meals
    void clearMeals() {
        meals.clear();
    }
};

#endif
