#!/bin/bash
# Smart Diet Planner - Build Script for Linux/Mac

echo "Building Smart Diet Planner Project..."
echo ""

# Check for g++
if command -v g++ &> /dev/null; then
    echo "Using g++ compiler"
    g++ -std=c++17 -Wall -o diet_planner main.cpp
    
    if [ $? -eq 0 ]; then
        echo ""
        echo "✓ Build successful! Executable: diet_planner"
        echo ""
        echo "To run the program:"
        echo "  ./diet_planner"
    else
        echo "✗ Build failed!"
        exit 1
    fi
else
    echo "✗ g++ compiler not found!"
    echo ""
    echo "Please install g++:"
    echo "  Ubuntu/Debian: sudo apt-get install build-essential"
    echo "  macOS: brew install gcc"
    exit 1
fi
