#include "User.h"
#include <iostream>
#include <iomanip>

using namespace std;

void displayMenu() {
    cout << "\n===== Smart Diet Planner =====" << endl;
    cout << "1. Add New User and Diet Plan" << endl;
    cout << "2. View Multiple Users Data" << endl;
    cout << "3. Exit" << endl;
    cout << "==============================" << endl;
    cout << "Enter your choice (1-3): ";
}

int main() {
    cout << setw(40) << setfill('=') << "=" << setfill(' ') << endl;
    cout << setw(20) << "Smart Diet Planner" << endl;
    cout << setw(40) << setfill('=') << "=" << setfill(' ') << endl << endl;

    int choice;
    bool running = true;

    while (running) {
        displayMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                string name, goal;
                int age;

                cout << "\n--- New User Registration ---" << endl;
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

                if (n > 0) {
                    for (int i = 0; i < n; i++) {
                        string food, type;
                        double cal;
                        
                        cout << "\n[Meal " << (i + 1) << "/" << n << "]" << endl;
                        cout << "Enter Meal Type (Breakfast/Lunch/Dinner/Snack): ";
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
                    user.saveToFile("diet_plan.txt");
                    cout << "✅ Diet Plan saved successfully!\n";
                } else {
                    cout << "No meals added. Please try again.\n";
                }
                break;
            }

            case 2: {
                cout << "\n--- Viewing Saved Diet Plans ---" << endl;
                ifstream fin("diet_plan.txt");
                
                if (fin.is_open()) {
                    string line;
                    cout << "\n";
                    while (getline(fin, line)) {
                        cout << line << endl;
                    }
                    fin.close();
                } else {
                    cout << "No diet plans saved yet. Please add a user first.\n";
                }
                break;
            }

            case 3: {
                cout << "\n✅ Thank you for using Smart Diet Planner!" << endl;
                cout << "Your diet plans have been saved in 'diet_plan.txt'\n";
                running = false;
                break;
            }

            default:
                cout << "❌ Invalid choice! Please enter 1, 2, or 3.\n";
        }
    }

    return 0;
}
