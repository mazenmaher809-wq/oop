#!/bin/bash

echo "Building Emergency Case Management System..."
echo

# Check if build directory exists, create if not
if [ ! -d "build" ]; then
    echo "Creating build directory..."
    mkdir build
fi

cd build

# Check if CMake is available
if ! command -v cmake &> /dev/null; then
    echo "ERROR: CMake is not installed or not in PATH"
    echo "Please install CMake from https://cmake.org/download/"
    exit 1
fi

# Configure with CMake
echo "Configuring project with CMake..."
cmake ..
if [ $? -ne 0 ]; then
    echo "ERROR: CMake configuration failed"
    exit 1
fi

# Build the project
echo "Building project..."
cmake --build .
if [ $? -ne 0 ]; then
    echo "ERROR: Build failed"
    exit 1
fi

echo
echo "Build completed successfully!"
echo "Executable location: build/bin/emergency_system"
echo
echo "To run the application:"
echo "  cd build/bin"
echo "  ./emergency_system"
echo
