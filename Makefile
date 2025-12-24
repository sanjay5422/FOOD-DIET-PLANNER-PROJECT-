# Smart Diet Planner - Makefile
# Compile and build the project on Linux/Mac

# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
LDFLAGS = 

# Target executable
TARGET = diet_planner
SOURCES = main.cpp
HEADERS = FoodItem.h Meal.h User.h
OBJECTS = $(SOURCES:.cpp=.o)

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "Build successful! Run with: ./$(TARGET)"

# Compile source files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $<

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "Cleaned build artifacts"

# Run the program
run: $(TARGET)
	./$(TARGET)

# Full rebuild
rebuild: clean all

# Help
help:
	@echo "Available targets:"
	@echo "  make all      - Build the project (default)"
	@echo "  make run      - Build and run the project"
	@echo "  make clean    - Remove build artifacts"
	@echo "  make rebuild  - Clean and build"
	@echo "  make help     - Show this help message"

.PHONY: all clean run rebuild help
