#include <iostream>
#include <vector>
#include <fstream>
#include <string>
using namespace std;

// Base Class
class FoodItem {
protected:
    string name;
    double calories;
public:
    FoodItem(string n = "", double c = 0) : name(n), calories(c) {}
    double getCalories() const { return calories; }
    string getName() const { return name; }

    void display() const {
        cout << "Food: " << name << " | Calories: " << calories << " kcal" << endl;
    }
};

// Derived Class
class Meal : public FoodItem {
    string mealType; // Breakfast, Lunch, etc.
public:
    Meal(string n = "", double c = 0, string type = "") : FoodItem(n, c), mealType(type) {}

    // Operator Overloading for + (to add calories)
    Meal operator+(const Meal &m) {
        Meal total;
        total.calories = this->calories + m.calories;
        total.name = "Combined Meals";
        total.mealType = "Mixed";
        return total;
    }

    void display() const {
        cout << "[" << mealType << "] " << name << " - " << calories << " kcal" << endl;
    }
};

// Class for User (Composition)
class User {
    string userName;
    int age;
    string goal; // e.g., "Weight Loss", "Muscle Gain"
    vector<Meal> meals;
public:
    User(string name, int a, string g) : userName(name), age(a), goal(g) {}

    void addMeal(const Meal &m) {
        meals.push_back(m);
    }

    double calculateTotalCalories() const {
        double total = 0;
        for (const auto &m : meals)
            total += m.getCalories();
        return total;
    }

    void displayDiet() const {
        cout << "\n--- Diet Summary for " << userName << " ---" << endl;
        cout << "Age: " << age << " | Goal: " << goal << endl;
        cout << "\nMeals of the Day:" << endl;
        for (const auto &m : meals)
            m.display();

        cout << "\nTotal Calories: " << calculateTotalCalories() << " kcal" << endl;
    }

    void saveToFile() const {
        ofstream fout("diet_plan.txt", ios::app);
        fout << "User: " << userName << "\nAge: " << age << "\nGoal: " << goal << endl;
        fout << "Meals:\n";
        for (const auto &m : meals)
            fout << "  - " << m.getName() << " (" << m.getCalories() << " kcal)\n";
        fout << "Total Calories: " << calculateTotalCalories() << " kcal\n";
        fout << "-----------------------------------------\n";
        fout.close();
    }
};

// Main Function
int main() {
    cout << "===== Smart Diet Planner =====\n";

    string name, goal;
    int age;

    cout << "Enter your name: ";
    getline(cin, name);
    cout << "Enter your age: ";
    cin >> age;
    cin.ignore();
    cout << "Enter your fitness goal (e.g., Weight Loss / Muscle Gain): ";
    getline(cin, goal);

    User user(name, age, goal);

    int n;
    cout << "\nHow many food items did you eat today? ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        string food, type;
        double cal;
        cout << "\nEnter Meal Type (Breakfast/Lunch/Dinner/Snack): ";
        getline(cin, type);
        cout << "Enter Food Name: ";
        getline(cin, food);
        cout << "Enter Calories: ";
        cin >> cal;
        cin.ignore();

        Meal m(food, cal, type);
        user.addMeal(m);
    }

    user.displayDiet();
    user.saveToFile();

    cout << "\n✅ Diet Plan saved successfully in 'diet_plan.txt'\n";
    return 0;
}
