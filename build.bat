@echo off
REM Smart Diet Planner - Build Script for Windows

echo Building Smart Diet Planner Project...
echo.

REM Check if cl.exe (Visual C++) is available
where cl.exe >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    echo Using Visual C++ Compiler (cl.exe)
    cl /std:c++17 /EHsc main.cpp /Fo:build\ /Fe:diet_planner.exe
    if %ERRORLEVEL% EQU 0 (
        echo.
        echo ✓ Build successful! Executable: diet_planner.exe
        echo.
        echo To run the program:
        echo   .\diet_planner.exe
    ) else (
        echo ✗ Build failed with Visual C++
        exit /b 1
    )
) else (
    echo Checking for g++ compiler...
    where g++ >nul 2>nul
    if %ERRORLEVEL% EQU 0 (
        echo Using MinGW (g++)
        g++ -std=c++17 -Wall -o diet_planner main.cpp
        if %ERRORLEVEL% EQU 0 (
            echo.
            echo ✓ Build successful! Executable: diet_planner.exe
            echo.
            echo To run the program:
            echo   .\diet_planner.exe
        ) else (
            echo ✗ Build failed with g++
            exit /b 1
        )
    ) else (
        echo ✗ No C++ compiler found!
        echo.
        echo Please install one of the following:
        echo   1. Visual C++ Build Tools (Microsoft)
        echo   2. MinGW-w64 (GNU Compiler Collection)
        echo   3. Use Visual Studio IDE
        exit /b 1
    )
)
