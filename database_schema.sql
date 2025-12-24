-- Smart Diet Planner Database Schema
-- SQLite Database for persistent storage

-- Users Table
CREATE TABLE IF NOT EXISTS users (
    user_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_name TEXT NOT NULL UNIQUE,
    age INTEGER NOT NULL,
    goal TEXT NOT NULL,
    created_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    updated_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- FoodItems Table
CREATE TABLE IF NOT EXISTS food_items (
    food_id INTEGER PRIMARY KEY AUTOINCREMENT,
    food_name TEXT NOT NULL UNIQUE,
    calories REAL NOT NULL,
    category TEXT,
    created_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Meals Table (Daily meals for each user)
CREATE TABLE IF NOT EXISTS meals (
    meal_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    food_id INTEGER NOT NULL,
    meal_type TEXT NOT NULL CHECK(meal_type IN ('Breakfast', 'Lunch', 'Dinner', 'Snack')),
    meal_date DATE NOT NULL DEFAULT CURRENT_DATE,
    calories REAL NOT NULL,
    created_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    FOREIGN KEY (food_id) REFERENCES food_items(food_id)
);

-- Daily Summary Table (Pre-calculated totals for performance)
CREATE TABLE IF NOT EXISTS daily_summary (
    summary_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    summary_date DATE NOT NULL,
    total_calories REAL NOT NULL,
    meal_count INTEGER NOT NULL,
    created_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE,
    UNIQUE(user_id, summary_date)
);

-- Goals History Table (Track user goals over time)
CREATE TABLE IF NOT EXISTS goal_history (
    history_id INTEGER PRIMARY KEY AUTOINCREMENT,
    user_id INTEGER NOT NULL,
    old_goal TEXT,
    new_goal TEXT NOT NULL,
    changed_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (user_id) REFERENCES users(user_id) ON DELETE CASCADE
);

-- Indexes for better query performance
CREATE INDEX idx_meals_user_id ON meals(user_id);
CREATE INDEX idx_meals_meal_date ON meals(meal_date);
CREATE INDEX idx_daily_summary_user_id ON daily_summary(user_id);
CREATE INDEX idx_daily_summary_date ON daily_summary(summary_date);

-- Sample Food Items Insert
INSERT INTO food_items (food_name, calories, category) VALUES
('Oatmeal with Honey', 350, 'Breakfast'),
('Boiled Eggs', 150, 'Breakfast'),
('Paneer Scramble', 450, 'Breakfast'),
('Grilled Chicken with Rice', 650, 'Lunch'),
('Grilled Fish with Vegetables', 400, 'Lunch'),
('Chicken Biryani', 800, 'Lunch'),
('Salad', 100, 'Dinner'),
('Mutton Curry with Roti', 700, 'Dinner'),
('Protein Shake', 300, 'Snack'),
('Protein Bar', 250, 'Snack'),
('Apple', 95, 'Snack'),
('Banana', 105, 'Snack')
ON CONFLICT(food_name) DO NOTHING;
