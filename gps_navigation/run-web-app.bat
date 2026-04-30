@echo off
REM GPS Navigation Simulator - Web App Launcher
REM Opens the web dashboard in your default browser and serves it locally

echo ============================================
echo GPS Navigation Simulator - Web App
echo ============================================
echo.
echo Starting local web server...
echo.

cd /d "%~dp0web"

REM Try Python 3 first
python -m http.server 8000 2>nul
if errorlevel 1 (
  REM Try Python 2
  python -m SimpleHTTPServer 8000 2>nul
  if errorlevel 1 (
    echo Error: Python not found. Please install Python to run the web server.
    echo Download from: https://www.python.org/downloads/
    pause
    exit /b 1
  )
)

echo.
echo Web app running at: http://localhost:8000
echo Press Ctrl+C to stop the server.
pause
