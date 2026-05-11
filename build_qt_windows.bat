@echo off
echo ========================================
echo Building Emergency Management System
echo ========================================
echo.

REM Check if build directory exists
if not exist "build_qt" (
    echo Creating build directory...
    mkdir build_qt
)

cd build_qt

REM Check if CMake is available
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: CMake is not installed or not in PATH
    echo Please install CMake from: https://cmake.org/download/
    pause
    exit /b 1
)

REM Check if Qt is available
qmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo WARNING: Qt not found in PATH
    echo Make sure Qt6 is installed and in your PATH
    echo.
)

echo Configuring project with CMake...
cmake -f ../CMakeLists_qt.txt ..
if %errorlevel% neq 0 (
    echo ERROR: CMake configuration failed
    echo.
    echo Possible solutions:
    echo 1. Make sure Qt6 is installed
    echo 2. Make sure Qt6 is in PATH
    echo 3. Check folder permissions
    pause
    exit /b 1
)

echo Building project...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build completed successfully!
echo.
echo Executable location: build_qt\bin\emergency_system_gui.exe
echo.
echo To run the application:
echo   cd build_qt\bin
echo   emergency_system_gui.exe
echo ========================================
pause
