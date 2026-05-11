@echo off
echo ========================================
echo Automatic CMake Installation
echo ========================================
echo.

echo Downloading CMake...
powershell -Command "Invoke-WebRequest -Uri 'https://github.com/Kitware/CMake/releases/download/v3.27.7/cmake-3.27.7-windows-x86_64.msi' -OutFile 'cmake-installer.msi'"

echo.
echo Installing CMake...
start /wait cmake-installer.msi /quiet ADD_CMAKE_TO_PATH=1

echo.
echo Wait for installation to complete...
timeout /t 10

echo.
echo Verifying installation...
cmake --version
if %errorlevel% equ 0 (
    echo.
    echo ✅ CMake installed successfully!
    echo.
    echo Now you can run: build_qt_windows.bat
) else (
    echo.
    echo ❌ CMake installation failed
    echo.
    echo Please install manually from: https://cmake.org/download/
)

echo.
pause
