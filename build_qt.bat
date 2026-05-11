@echo off
echo Building Emergency Management System with Qt GUI...
echo.

REM Check if build directory exists, create if not
if not exist "build_qt" (
    echo Creating build directory...
    mkdir build_qt
)

cd build_qt

REM Check if CMake is available
cmake --version >nul 2>&1
if %errorlevel% neq 0 (
    echo ERROR: CMake is not installed or not in PATH
    echo Please install CMake from https://cmake.org/download/
    pause
    exit /b 1
)

REM Check if Qt6 is available
where qmake >nul 2>&1
if %errorlevel% neq 0 (
    echo WARNING: qmake not found in PATH
    echo Make sure Qt6 is installed and in your PATH
    echo.
)

REM Configure with CMake using Qt CMakeLists
echo Configuring project with CMake (Qt version)...
cmake -f ../CMakeLists_qt.txt ..
if %errorlevel% neq 0 (
    echo ERROR: CMake configuration failed
    echo.
    echo Possible solutions:
    echo 1. Make sure Qt6 is installed
    echo 2. Check that Qt6 is in your PATH
    echo 3. Verify CMake can find Qt6 components
    echo.
    pause
    exit /b 1
)

REM Build the project
echo Building project...
cmake --build . --config Release
if %errorlevel% neq 0 (
    echo ERROR: Build failed
    pause
    exit /b 1
)

echo.
echo Build completed successfully!
echo Executable location: build_qt\bin\emergency_system_gui.exe
echo.
echo To run the application:
echo   cd build_qt\bin
echo   emergency_system_gui.exe
echo.
pause
