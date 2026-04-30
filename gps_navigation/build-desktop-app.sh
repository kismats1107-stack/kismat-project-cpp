#!/bin/bash
# GPS Navigation Simulator - Desktop App Build Script (macOS/Linux)
# Builds the C++ SFML application

echo "============================================"
echo "GPS Navigation Simulator - Desktop App"
echo "Building..."
echo "============================================"
echo ""

# Check if CMake is installed
if ! command -v cmake &> /dev/null; then
  echo "Error: CMake not found."
  echo "Install with: brew install cmake (macOS) or apt-get install cmake (Linux)"
  exit 1
fi

# Check if C++ compiler is available
if ! command -v clang++ &> /dev/null && ! command -v g++ &> /dev/null; then
  echo "Error: C++ compiler not found."
  echo "Install build tools: xcode-select --install (macOS) or apt-get install build-essential (Linux)"
  exit 1
fi

# Check if SFML is available
if ! pkg-config --exists sfml-all 2>/dev/null; then
  echo "Warning: SFML not found via pkg-config."
  echo "Install with: brew install sfml (macOS) or apt-get install libsfml-dev (Linux)"
fi

echo "Creating build directory..."
mkdir -p build
cd build

echo ""
echo "Running CMake configuration..."
cmake .. -DCMAKE_BUILD_TYPE=Release

if [ $? -ne 0 ]; then
  echo ""
  echo "CMake configuration failed. Check your SFML installation."
  exit 1
fi

echo ""
echo "Building project..."
cmake --build . --config Release

if [ $? -ne 0 ]; then
  echo ""
  echo "Build failed. Check the error messages above."
  exit 1
fi

echo ""
echo "============================================"
echo "Build successful!"
echo "============================================"
echo ""
echo "Running the desktop app..."
echo ""

./gps_sim
