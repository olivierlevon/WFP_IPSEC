@echo off
REM Build installer using NSIS
REM Copyright 2025 - Licensed under Apache 2.0

echo ==========================================
echo WFP_IPSEC Installer Build Script
echo ==========================================
echo.

REM Check if NSIS is installed
set NSIS_PATH=C:\Program Files (x86)\NSIS\makensis.exe
if not exist "%NSIS_PATH%" (
    echo ERROR: NSIS not found at %NSIS_PATH%
    echo.
    echo Please install NSIS from https://nsis.sourceforge.io/
    echo.
    pause
    exit /b 1
)

REM Check if binaries are built
echo Checking for compiled binaries...
if not exist "build\x64\bin\Release\server_x64.exe" (
    echo ERROR: x64 binaries not found
    echo Please run build-x64.bat first
    pause
    exit /b 1
)

if not exist "build\x86\bin\Release\server_x86.exe" (
    echo WARNING: x86 binaries not found
    echo Run build-x86.bat if you want to include x86 support
    timeout /t 5
)

echo.
echo Building installer...
echo.

REM Run NSIS compiler
"%NSIS_PATH%" installer.nsi

if errorlevel 1 (
    echo.
    echo ERROR: Installer build failed
    pause
    exit /b 1
)

echo.
echo ==========================================
echo Installer built successfully!
echo ==========================================
echo.
echo Output: WFP_IPSEC_Setup_1.0.0.exe
echo.

REM List installer file
if exist "WFP_IPSEC_Setup_*.exe" (
    for %%F in (WFP_IPSEC_Setup_*.exe) do (
        echo File: %%F
        echo Size: %%~zF bytes
    )
)

echo.
pause
