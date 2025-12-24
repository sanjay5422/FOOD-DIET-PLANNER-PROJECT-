# Database Integration Guide

## Overview
The Smart Diet Planner can be enhanced with SQLite database support for persistent data storage. This guide explains the database schema and how to integrate it with the C++ application.

## Database File
- **File Name:** `diet_planner.db`
- **Type:** SQLite 3
- **Location:** `data/diet_planner.db`

## Database Schema

### 1. Users Table
```sql
CREATE TABLE users (
    user_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_name TEXT NOT NULL UNIQUE,
    age INTEGER NOT NULL,
    goal TEXT NOT NULL,
    created_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```
**Purpose:** Store user profiles and fitness goals
**Fields:**
- `user_id`: Unique identifier
- `user_name`: User's name (unique)
- `age`: User's age
- `goal`: Fitness goal (Weight Loss, Muscle Gain, etc.)
- `created_date`: Account creation date
- `updated_date`: Last profile update

---

### 2. Food Items Table
```sql
CREATE TABLE food_items (
    food_id INTEGER PRIMARY KEY AUTOINCREMENT,
    food_name TEXT NOT NULL UNIQUE,
    calories REAL NOT NULL,
    category TEXT,
    created_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
```
**Purpose:** Store food items and their calorie information
**Fields:**
- `food_id`: Unique food identifier
- `food_name`: Name of the food
- `calories`: Calorie value per serving
- `category`: Food category (Breakfast, Lunch, etc.)
- `created_date`: When entry was added

---

### 3. Meals Table
```sql
CREATE TABLE meals (
    meal_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    food_id INTEGER NOT NULL,
    meal_type TEXT NOT NULL CHECK(meal_type IN ('Breakfast', 'Lunch', 'Dinner', 'Snack')),
    meal_date DATE NOT NULL DEFAULT CURRENT_DATE,
    calories REAL NOT NULL,
    created_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(user_id),
    FOREIGN KEY (food_id) REFERENCES food_items(food_id)
);
```
**Purpose:** Track daily meals for each user
**Fields:**
- `meal_id`: Unique meal entry identifier
- `user_id`: Reference to user
- `food_id`: Reference to food item
- `meal_type`: Type of meal (Breakfast/Lunch/Dinner/Snack)
- `meal_date`: Date of consumption
- `calories`: Calorie value
- `created_date`: When record was created

---

### 4. Daily Summary Table
```sql
CREATE TABLE daily_summary (
    summary_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    summary_date DATE NOT NULL,
    total_calories REAL NOT NULL,
    meal_count INTEGER NOT NULL,
    created_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    UNIQUE(user_id, summary_date),
    FOREIGN KEY (user_id) REFERENCES users(user_id)
);
```
**Purpose:** Pre-calculated daily totals for performance
**Fields:**
- `summary_id`: Unique summary identifier
- `user_id`: Reference to user
- `summary_date`: Date of summary
- `total_calories`: Total calories for the day
- `meal_count`: Number of meals that day
- `created_date`: When calculated

---

### 5. Goal History Table
```sql
CREATE TABLE goal_history (
    history_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    old_goal TEXT,
    new_goal TEXT NOT NULL,
    changed_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(user_id)
);
```
**Purpose:** Track goal changes over time
**Fields:**
- `history_id`: Unique history record identifier
- `user_id`: Reference to user
- `old_goal`: Previous goal
- `new_goal`: New goal
- `changed_date`: When change occurred

---

## Creating the Database

### Using SQLite Command Line:
```bash
sqlite3 data/diet_planner.db < database_schema.sql
```

### Using Python:
```python
import sqlite3

conn = sqlite3.connect('data/diet_planner.db')
with open('database_schema.sql', 'r') as f:
    conn.executescript(f.read())
conn.commit()
conn.close()
```

---

## Sample Queries

### Get all meals for a user on a specific date:
```sql
SELECT m.meal_id, m.meal_type, f.food_name, f.calories
FROM meals m
JOIN food_items f ON m.food_id = f.food_id
WHERE m.user_id = 1 AND m.meal_date = '2025-12-24'
ORDER BY m.created_date;
```

### Calculate total daily calories:
```sql
SELECT user_id, meal_date, SUM(calories) as total_calories, COUNT(*) as meal_count
FROM meals
WHERE meal_date = '2025-12-24'
GROUP BY user_id;
```

### Get user diet progress:
```sql
SELECT u.user_id, u.user_name, ds.summary_date, ds.total_calories, ds.meal_count
FROM users u
JOIN daily_summary ds ON u.user_id = ds.user_id
WHERE u.user_name = 'Sanjay'
ORDER BY ds.summary_date DESC
LIMIT 7;
```

### Find favorite meals:
```sql
SELECT f.food_name, COUNT(*) as frequency, AVG(m.calories) as avg_calories
FROM meals m
JOIN food_items f ON m.food_id = f.food_id
GROUP BY m.food_id
ORDER BY frequency DESC;
```

---

## Performance Optimizations

### Indexes Created:
```sql
CREATE INDEX idx_meals_user_id ON meals(user_id);
CREATE INDEX idx_meals_meal_date ON meals(meal_date);
CREATE INDEX idx_daily_summary_user_id ON daily_summary(user_id);
CREATE INDEX idx_daily_summary_date ON daily_summary(summary_date);
```

### Why Indexes?
- Speed up searches by user
- Optimize date-based queries
- Improve daily summary lookups

---

## Future Enhancements

### Additional Tables:
```sql
-- Nutritional Information
CREATE TABLE nutrition (
    nutrition_id INTEGER PRIMARY KEY,
    food_id INTEGER NOT NULL,
    protein REAL,
    carbs REAL,
    fat REAL,
    fiber REAL,
    FOREIGN KEY (food_id) REFERENCES food_items(food_id)
);

-- User Preferences
CREATE TABLE preferences (
    preference_id INTEGER PRIMARY KEY,
    user_id INTEGER NOT NULL,
    preferred_foods TEXT,
    allergies TEXT,
    dietary_restrictions TEXT,
    FOREIGN KEY (user_id) REFERENCES users(user_id)
);
```

---

## Integration with C++

### Using SQLite C++ Wrapper:
Libraries like `sqlite3pp` or `soci` can be used to integrate SQLite with C++:

```cpp
#include <sqlite3.h>

void saveUserToDatabase(const User& user, const string& dbPath) {
    sqlite3 *db;
    char *errMsg = 0;
    
    int rc = sqlite3_open(dbPath.c_str(), &db);
    
    if (rc) {
        cerr << "Cannot open database: " << sqlite3_errmsg(db) << endl;
        return;
    }
    
    // Execute SQL INSERT commands
    // ...
    
    sqlite3_close(db);
}
```

---

## Data Integrity

### Referential Integrity:
- Foreign keys ensure data consistency
- User deletion cascades to related meals
- Food items can be safely updated

### Unique Constraints:
- User names must be unique
- Food names must be unique
- Daily summary has unique (user_id, summary_date) pair

---

**Database Version:** 1.0
**Last Updated:** December 24, 2025
