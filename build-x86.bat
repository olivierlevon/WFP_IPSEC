@echo off
REM Build script for x86 (32-bit) architecture
REM Copyright 2025 - Licensed under Apache 2.0

echo ==========================================
echo WFP_IPSEC Build Script - x86
echo ==========================================
echo.

REM Check if CMake is available
cmake --version >nul 2>&1
if errorlevel 1 (
    echo ERROR: CMake is not found in PATH
    echo Please install CMake 3.15 or later
    pause
    exit /b 1
)

REM Create build directory
set BUILD_DIR=build\x86
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"

echo Building for x86 (32-bit) architecture...
echo.

REM Configure with CMake
cd "%BUILD_DIR%"
cmake ..\.. -G "Visual Studio 17 2022" -A Win32
if errorlevel 1 (
    echo.
    echo ERROR: CMake configuration failed
    cd ..\..
    pause
    exit /b 1
)

REM Build Release configuration
echo.
echo Building Release configuration...
cmake --build . --config Release
if errorlevel 1 (
    echo.
    echo ERROR: Build failed
    cd ..\..
    pause
    exit /b 1
)

REM Build Debug configuration
echo.
echo Building Debug configuration...
cmake --build . --config Debug
if errorlevel 1 (
    echo.
    echo WARNING: Debug build failed (continuing...)
)

cd ..\..

echo.
echo ==========================================
echo Build completed successfully!
echo ==========================================
echo.
echo Binaries are located in:
echo   Release: %BUILD_DIR%\bin\Release\
echo   Debug:   %BUILD_DIR%\bin\Debug\
echo.
echo To run the server (as Administrator):
echo   %BUILD_DIR%\bin\Release\server_x86.exe
echo.
echo To run the client:
echo   %BUILD_DIR%\bin\Release\client_x86.exe
echo.
pause
