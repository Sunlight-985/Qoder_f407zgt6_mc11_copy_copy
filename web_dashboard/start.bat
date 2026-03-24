@echo off
chcp 65001 >nul
echo ============================================
echo STM32 Servo Control - Web Dashboard
echo ============================================
echo.

echo Checking Python environment...
python --version >nul 2>&1
if %errorlevel% neq 0 (
    echo [ERROR] Python not detected
    echo.
    echo Please install Python first:
    echo https://www.python.org/downloads/
    echo.
    echo Or open index.html directly in Chrome/Edge browser
    echo.
    pause
    exit /b 1
)

echo [OK] Python detected
python --version
echo.

echo Starting HTTP server...
echo Access URL: http://localhost:8000
echo.
echo Press Ctrl+C to stop server
echo.

cd "%~dp0"
python -m http.server 8000

pause
