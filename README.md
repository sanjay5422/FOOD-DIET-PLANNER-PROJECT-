# Smart Diet Planner - OOP Mini Project

## Project Details
- **Name:** SANJAY K
- **Register Number:** 711524BCS151
- **Department:** CSE (Computer Science and Engineering)
- **Section:** A

## Problem Statement
Create a Smart Diet Planner with inheritance, operator overloading for calories, and file handling for user diets.

## Project Architecture

### Classes

#### 1. **FoodItem (Base Class)**
- Stores basic details: food name and calories
- Methods:
  - `getCalories()` - Returns calorie value
  - `getName()` - Returns food name
  - `display()` - Displays food item details

#### 2. **Meal (Derived Class)**
- Inherits from `FoodItem`
- Additional attribute: `mealType` (Breakfast/Lunch/Dinner/Snack)
- **Operator Overloading:** `+` operator to sum calories
  - Example: `meal1 + meal2` returns combined calories
- Overridden `display()` method

#### 3. **User (Composition Class)**
- Stores user details:
  - Name
  - Age
  - Fitness goal (Weight Loss, Muscle Gain, etc.)
- Contains vector of `Meal` objects
- Methods:
  - `addMeal()` - Add meal to daily intake
  - `calculateTotalCalories()` - Sums all meal calories
  - `displayDiet()` - Shows complete diet summary
  - `saveToFile()` - Saves diet to `diet_plan.txt`

## Key Features

✅ **Inheritance** - Meal class inherits from FoodItem
✅ **Operator Overloading** - '+' operator for combining meal calories
✅ **File Handling** - Saves diet plans to `diet_plan.txt`
✅ **Vector Usage** - Dynamic meal storage
✅ **User-Friendly Interface** - Interactive input/output

## How to Compile and Run

### Using g++ (MinGW on Windows):
```bash
g++ -o diet_planner diet_planner.cpp
diet_planner.exe
```

### Using Visual C++ (Visual Studio):
```bash
cl diet_planner.cpp
diet_planner.exe
```

## Sample Execution

```
===== Smart Diet Planner =====
Enter your name: Sanjay
Enter your age: 20
Enter your fitness goal (e.g., Weight Loss / Muscle Gain): Muscle Gain

How many food items did you eat today? 3

Enter Meal Type (Breakfast/Lunch/Dinner/Snack): Breakfast
Enter Food Name: Oatmeal with Honey
Enter Calories: 350

Enter Meal Type (Breakfast/Lunch/Dinner/Snack): Lunch
Enter Food Name: Grilled Chicken with Rice
Enter Calories: 650

Enter Meal Type (Breakfast/Lunch/Dinner/Snack): Snack
Enter Food Name: Protein Bar
Enter Calories: 250

--- Diet Summary for Sanjay ---
Age: 20 | Goal: Muscle Gain

Meals of the Day:
[Breakfast] Oatmeal with Honey - 350 kcal
[Lunch] Grilled Chicken with Rice - 650 kcal
[Snack] Protein Bar - 250 kcal

Total Calories: 1250 kcal

✅ Diet Plan saved successfully in 'diet_plan.txt'
```

## Output File (diet_plan.txt)
The program generates a `diet_plan.txt` file with:
- User information (name, age, goal)
- All meals consumed
- Total calorie count
- Separator for multiple entries

## Concepts Implemented

| Concept | Implementation |
|---------|-----------------|
| **Inheritance** | Meal inherits from FoodItem |
| **Operator Overloading** | Meal::operator+() for calorie sum |
| **Encapsulation** | Private/Protected members with public methods |
| **Composition** | User contains vector of Meals |
| **File I/O** | ofstream for saving diet plans |
| **Vectors** | STL vector for dynamic meal storage |
| **Const Correctness** | Const member functions for display |

## Compilation Notes
- Requires C++11 or later
- Uses standard library: `<iostream>`, `<vector>`, `<fstream>`, `<string>`
- No external dependencies required

---

**Created for:** OOP Mini Project Assessment
**Language:** C++
**Date:** December 2025
