@echo off
echo ========================================
echo    Enhanced CPU Scheduling Simulator
echo ========================================
echo.
echo Compiling with enhanced features...
g++ -std=c++17 -Wall -Wextra -O2 -o cpu_scheduler_enhanced.exe src/main.cpp
if %errorlevel% equ 0 (
    echo.
    echo ✅ Compilation successful!
    echo.
    echo 🚀 Features included:
    echo   • Colorful interface with emojis
    echo   • Enhanced input validation
    echo   • Gantt chart visualization
    echo   • Detailed performance metrics
    echo   • File I/O support
    echo   • Settings configuration
    echo   • Comprehensive logging
    echo.
    echo Run the program with: cpu_scheduler_enhanced.exe
    echo.
) else (
    echo.
    echo ❌ Compilation failed!
    echo.
    pause
)
