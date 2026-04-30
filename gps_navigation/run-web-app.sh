#!/bin/bash
# GPS Navigation Simulator - Web App Launcher (macOS/Linux)
# Opens the web dashboard in your default browser and serves it locally

echo "============================================"
echo "GPS Navigation Simulator - Web App"
echo "============================================"
echo ""
echo "Starting local web server..."
echo ""

cd "$(dirname "$0")/web"

if command -v python3 &> /dev/null; then
  python3 -m http.server 8000
elif command -v python &> /dev/null; then
  python -m http.server 8000
else
  echo "Error: Python not found. Please install Python 3."
  exit 1
fi

echo ""
echo "Web app running at: http://localhost:8000"
echo "Press Ctrl+C to stop the server."
