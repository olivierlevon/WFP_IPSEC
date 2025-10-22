@echo off
REM Build script for all architectures
REM Copyright 2025 - Licensed under Apache 2.0

echo ==========================================
echo WFP_IPSEC Build Script - All Architectures
echo ==========================================
echo.
echo This script will build for x86, x64, and ARM64
echo.

REM Check if CMake is available
cmake --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: CMake is not found in PATH
    echo Please install CMake 3.15 or later
    pause
    exit /b 1
)

echo Building x64...
call build-x64.bat
if errorlevel 1 (
    echo ERROR: x64 build failed
    pause
    exit /b 1
)

echo.
echo Building x86...
call build-x86.bat
if errorlevel 1 (
    echo ERROR: x86 build failed
    pause
    exit /b 1
)

echo.
echo Building ARM64...
call build-arm64.bat
if errorlevel 1 (
    echo WARNING: ARM64 build failed (this is normal if ARM64 tools are not installed)
)

echo.
echo ==========================================
echo All builds completed!
echo ==========================================
echo.
pause
