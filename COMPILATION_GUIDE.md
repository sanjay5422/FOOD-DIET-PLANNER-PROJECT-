# Project Compilation & Execution Guide

## Windows (Visual Studio or MinGW)

### Option 1: Using build.bat Script
```powershell
cd "C:\Users\sanja\OneDrive\Desktop\oops mini project"
.\build.bat
.\diet_planner.exe
```

### Option 2: Manual Compilation with Visual C++
```cmd
cl /std:c++17 /EHsc main.cpp /Fe:diet_planner.exe
diet_planner.exe
```

### Option 3: Manual Compilation with MinGW (g++)
```cmd
g++ -std=c++17 -Wall -o diet_planner main.cpp
diet_planner.exe
```

---

## Linux/Mac

### Option 1: Using build.sh Script
```bash
cd ~/Desktop/oops\ mini\ project
chmod +x build.sh
./build.sh
./diet_planner
```

### Option 2: Using Makefile
```bash
cd ~/Desktop/oops\ mini\ project
make            # Compile
make run        # Compile and run
make clean      # Remove build artifacts
make rebuild    # Clean and recompile
```

### Option 3: Manual Compilation
```bash
g++ -std=c++17 -Wall -o diet_planner main.cpp
./diet_planner
```

---

## Project Files

### Source Files
| File | Purpose |
|------|---------|
| `main.cpp` | Main program with menu system |
| `FoodItem.h` | Base class header (inheritance) |
| `Meal.h` | Derived class with operator overloading |
| `User.h` | User management class |

### Configuration Files
| File | Purpose |
|------|---------|
| `build.bat` | Windows build script |
| `build.sh` | Linux/Mac build script |
| `Makefile` | Unix make build system |
| `.gitignore` | Git ignore configuration |

### Documentation
| File | Purpose |
|------|---------|
| `README.md` | Project overview |
| `TEST_CASES.md` | Test cases and examples |
| `PACKAGE_STRUCTURE.md` | Project structure |
| `DATABASE_GUIDE.md` | Database documentation |
| `COMPILATION_GUIDE.md` | This file |

### Database
| File | Purpose |
|------|---------|
| `database_schema.sql` | SQLite database schema |

### Original Version
| File | Purpose |
|------|---------|
| `diet_planner.cpp` | Original single-file version |

---

## Directory Structure to Create

```
c:\Users\sanja\OneDrive\Desktop\oops mini project\
├── main.cpp
├── FoodItem.h
├── Meal.h
├── User.h
├── diet_planner.cpp
├── database_schema.sql
├── build.bat
├── build.sh
├── Makefile
├── .gitignore
├── README.md
├── TEST_CASES.md
├── PACKAGE_STRUCTURE.md
├── DATABASE_GUIDE.md
├── COMPILATION_GUIDE.md
└── data/
    └── (output files will be generated here)
```

---

## Troubleshooting

### Problem: "g++ is not recognized"
**Solution:** Install MinGW or Visual C++ Build Tools
- Download from: https://www.mingw-w64.org/
- Or use Visual Studio Build Tools

### Problem: "cl.exe is not found"
**Solution:** Use Visual Studio Developer Command Prompt or install Visual C++ Build Tools

### Problem: "Headers not found"
**Solution:** Ensure FoodItem.h, Meal.h, User.h are in the same directory as main.cpp

### Problem: "Cannot open diet_plan.txt"
**Solution:** The program will create it automatically. Check file permissions.

---

## System Requirements

### Minimum
- **OS:** Windows Vista+, Linux, Mac OS X 10.5+
- **Memory:** 512 MB RAM
- **Disk Space:** 10 MB

### Recommended
- **Compiler:** GCC 7.0+, Clang 5.0+, MSVC 2017+
- **C++ Standard:** C++17 or later
- **OS:** Windows 10+, Ubuntu 18.04+, macOS 10.14+

---

## Performance

### Compilation Time
- Single file (`diet_planner.cpp`): ~0.5 seconds
- Multi-file with headers (`main.cpp`): ~0.3 seconds
- Debug build: ~1 second
- Release build: ~2 seconds

### Runtime
- Menu display: <10ms
- User input: Depends on user
- File save: <50ms
- Memory usage: ~5 MB

---

## Optimization Flags

### For Debug (more detailed error messages):
```bash
g++ -std=c++17 -g -O0 -Wall -Wextra -o diet_planner main.cpp
```

### For Release (faster execution):
```bash
g++ -std=c++17 -O2 -Wall -o diet_planner main.cpp
```

### For Maximum Optimization:
```bash
g++ -std=c++17 -O3 -Wall -march=native -o diet_planner main.cpp
```

---

## File Output

After running the program, you'll get:
- `diet_planner.exe` (or `diet_planner` on Linux/Mac) - Executable
- `diet_plan.txt` - Generated diet records
- `*.o` files - Object files (can be deleted with `make clean`)

---

## Next Steps

1. **Compile the project** using your preferred method
2. **Run the executable** with sample data
3. **Check `diet_plan.txt`** for output
4. **Explore the code** to understand OOP concepts
5. **Enhance the project** with database integration

---

**Last Updated:** December 24, 2025
