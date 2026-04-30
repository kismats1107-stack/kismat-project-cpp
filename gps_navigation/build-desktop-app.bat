@echo off
REM GPS Navigation Simulator - Desktop App Build Script
REM Builds the C++ SFML application for Windows

echo ============================================
echo GPS Navigation Simulator - Desktop App
echo Building...
echo ============================================
echo.

REM Check if CMake is installed
where cmake >nul 2>nul
if errorlevel 1 (
  echo Error: CMake not found. Please install CMake.
  echo Download from: https://cmake.org/download/
  pause
  exit /b 1
)

REM Check if SFML is installed
if not exist "C:\SFML" (
  echo Warning: SFML not found at C:\SFML
  echo Please install SFML 2.5 or update the CMakeLists.txt with your SFML path.
  echo Download from: https://www.sfml-dev.org/download.php
  echo.
)

echo Creating build directory...
if not exist "build" mkdir build
cd build

echo.
echo Running CMake configuration...
cmake .. -G "Visual Studio 16 2019" -A x64

if errorlevel 1 (
  echo.
  echo CMake configuration failed. Check your SFML installation and CMakeLists.txt.
  pause
  exit /b 1
)

echo.
echo Building project...
cmake --build . --config Release

if errorlevel 1 (
  echo.
  echo Build failed. Check the error messages above.
  pause
  exit /b 1
)

echo.
echo ============================================
echo Build successful!
echo ============================================
echo.
echo Running the desktop app...
echo Release\gps_sim.exe
echo.

Release\gps_sim.exe

pause
