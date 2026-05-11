#!/bin/bash

echo "Building Emergency Management System with Qt GUI..."
echo

# Check if build directory exists, create if not
if [ ! -d "build_qt" ]; then
    echo "Creating build directory..."
    mkdir build_qt
fi

cd build_qt

# Check if CMake is available
if ! command -v cmake &> /dev/null; then
    echo "ERROR: CMake is not installed or not in PATH"
    echo "Please install CMake from https://cmake.org/download/"
    exit 1
fi

# Check if Qt6 is available
if ! command -v qmake6 &> /dev/null && ! command -v qmake &> /dev/null; then
    echo "WARNING: qmake not found in PATH"
    echo "Make sure Qt6 is installed and in your PATH"
    echo
fi

# Configure with CMake using Qt CMakeLists
echo "Configuring project with CMake (Qt version)..."
cmake -f ../CMakeLists_qt.txt ..
if [ $? -ne 0 ]; then
    echo "ERROR: CMake configuration failed"
    echo
    echo "Possible solutions:"
    echo "1. Make sure Qt6 is installed"
    echo "2. Check that Qt6 is in your PATH"
    echo "3. Verify CMake can find Qt6 components"
    echo
    exit 1
fi

# Build the project
echo "Building project..."
cmake --build . --config Release
if [ $? -ne 0 ]; then
    echo "ERROR: Build failed"
    exit 1
fi

echo
echo "Build completed successfully!"
echo "Executable location: build_qt/bin/emergency_system_gui"
echo
echo "To run the application:"
echo "  cd build_qt/bin"
echo "  ./emergency_system_gui"
echo
