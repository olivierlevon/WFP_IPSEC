@echo off
REM Test script for WFP_IPSEC - Runs DEBUG build on localhost
REM Copyright 2025 - Licensed under Apache 2.0

setlocal enabledelayedexpansion

echo ==========================================
echo WFP_IPSEC Localhost Test (Debug Build)
echo ==========================================
echo.

REM Use Debug build
set BUILD_TYPE=Debug
set ARCH=x64

REM Try CMake build output first
set BUILD_DIR=build\%ARCH%\bin\%BUILD_TYPE%
set SERVER_EXE=%BUILD_DIR%\server_%ARCH%.exe
set CLIENT_EXE=%BUILD_DIR%\client_%ARCH%.exe

REM Check if CMake build exists, otherwise try Visual Studio build
if not exist "%SERVER_EXE%" (
    set BUILD_DIR=bin\%ARCH%\%BUILD_TYPE%
    set SERVER_EXE=%BUILD_DIR%\server.exe
    set CLIENT_EXE=%BUILD_DIR%\client.exe
)

REM Check if binaries exist
if not exist "%SERVER_EXE%" (
    echo ERROR: Server executable not found!
    echo Tried:
    echo   - build\%ARCH%\bin\%BUILD_TYPE%\server_%ARCH%.exe ^(CMake build^)
    echo   - bin\%ARCH%\%BUILD_TYPE%\server.exe ^(Visual Studio build^)
    echo Please build the project first using build-x64.bat or Visual Studio
    pause
    exit /b 1
)

if not exist "%CLIENT_EXE%" (
    echo ERROR: Client executable not found!
    echo Tried:
    echo   - build\%ARCH%\bin\%BUILD_TYPE%\client_%ARCH%.exe ^(CMake build^)
    echo   - bin\%ARCH%\%BUILD_TYPE%\client.exe ^(Visual Studio build^)
    echo Please build the project first using build-x64.bat or Visual Studio
    pause
    exit /b 1
)

REM Check for admin privileges
net session >nul 2>&1
if %errorlevel% neq 0 (
    echo.
    echo WARNING: This script is not running with administrator privileges.
    echo The server requires administrator privileges for IPsec configuration.
    echo.
    echo Right-click this script and select "Run as administrator" for full functionality.
    echo.
    echo Press any key to continue without admin privileges ^(server will run in insecure mode^)...
    pause >nul
    echo.
)

REM Default test port
set TEST_PORT=12345

echo Starting DEBUG server on port %TEST_PORT%...
echo Server will run in a new window.
echo.

REM Start server in a new window
start "WFP_IPSEC Server [DEBUG] (localhost:%TEST_PORT%)" "%SERVER_EXE%" %TEST_PORT%

REM Wait for server to initialize
echo Waiting for server to start...
timeout /t 3 /nobreak >nul

echo.
echo Starting DEBUG client connecting to localhost:%TEST_PORT%...
echo Client will run in a new window.
echo.

REM Start client in a new window
start "WFP_IPSEC Client [DEBUG] (connecting to localhost:%TEST_PORT%)" "%CLIENT_EXE%" 127.0.0.1 %TEST_PORT%

echo.
echo ==========================================
echo Test Setup Complete (DEBUG BUILD)
echo ==========================================
echo.
echo Two windows have been opened:
echo   1. Server listening on port %TEST_PORT% [DEBUG]
echo   2. Client connecting to localhost:%TEST_PORT% [DEBUG]
echo.
echo DEBUG build includes:
echo   - Debug symbols for Visual Studio debugger
echo   - No optimizations for easier debugging
echo   - Additional runtime checks
echo.
echo You can now attach a debugger to either process or test normally.
echo.
echo To stop the test:
echo   - Type "quit" or "exit" in the client window
echo   - Press Ctrl+C in the server window
echo.
echo ==========================================
echo.

pause
