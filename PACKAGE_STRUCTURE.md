# Project Structure
project-root/
│
├── main.cpp                      # Main program with menu system
├── FoodItem.h                    # Base class header
├── Meal.h                        # Derived class header
├── User.h                        # User class header
├── diet_planner.cpp              # Original single-file version
│
├── database_schema.sql           # SQLite database schema
│
├── build.bat                     # Windows build script
├── build.sh                      # Linux/Mac build script
├── Makefile                      # Unix make configuration
│
├── README.md                     # Project documentation
├── TEST_CASES.md                 # Test cases and examples
├── PACKAGE_STRUCTURE.md          # This file
│
├── data/
│   ├── diet_plan.txt            # Generated output file
│   └── diet_planner.db          # SQLite database (generated)
│
├── docs/
│   ├── CLASS_DIAGRAM.txt        # UML class diagram
│   ├── DESIGN_PATTERNS.md       # Design patterns used
│   └── ENHANCEMENTS.md          # Possible improvements
│
└── .gitignore                    # Git ignore file
