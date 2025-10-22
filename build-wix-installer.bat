@echo off
REM Build WiX MSI installer for WFP_IPSEC
REM Copyright 2025 - Licensed under Apache 2.0

echo ==========================================
echo WFP_IPSEC WiX Installer Build Script
echo ==========================================
echo.

REM Set WiX Toolset path
set WIX_PATH=C:\Program Files\WiX Toolset v6.0\bin

REM Check if WiX is installed
if not exist "%WIX_PATH%\wix.exe" (
    echo ERROR: WiX Toolset not found at "%WIX_PATH%"
    echo.
    echo Please install WiX Toolset from:
    echo https://wixtoolset.org/releases/
    echo.
    echo Or update WIX_PATH in this script if installed elsewhere
    echo.
    pause
    exit /b 1
)

REM Add WiX to PATH for this session
set PATH=%WIX_PATH%;%PATH%

echo WiX Toolset found
echo.

REM Check if binaries are built
echo Checking for compiled binaries...
if not exist "build\x64\bin\Release\server_x64.exe" (
    echo ERROR: x64 server binary not found
    echo Please run build-x64.bat first to build Release binaries
    pause
    exit /b 1
)

if not exist "build\x64\bin\Release\client_x64.exe" (
    echo ERROR: x64 client binary not found
    echo Please run build-x64.bat first to build Release binaries
    pause
    exit /b 1
)

echo Binaries found
echo.

REM Clean previous build artifacts
if exist "Product.wixobj" del /Q "Product.wixobj"
if exist "WFP_IPSEC.msi" del /Q "WFP_IPSEC.msi"
if exist "WFP_IPSEC.wixpdb" del /Q "WFP_IPSEC.wixpdb"

echo Building WiX installer...
echo.

REM Build MSI using WiX v6 (single step)
echo Building MSI package...
wix.exe build Product.wxs ^
    -d SolutionDir="%CD%" ^
    -ext WixToolset.UI.wixext ^
    -ext WixToolset.Util.wixext ^
    -ext WixToolset.Firewall.wixext ^
    -arch x64 ^
    -out WFP_IPSEC.msi

if errorlevel 1 (
    echo.
    echo ERROR: WiX build failed
    pause
    exit /b 1
)

echo.
echo ==========================================
echo WiX Installer built successfully!
echo ==========================================
echo.
echo Output: WFP_IPSEC.msi
echo.

REM Display file size
if exist "WFP_IPSEC.msi" (
    for %%F in (WFP_IPSEC.msi) do (
        echo File: %%F
        echo Size: %%~zF bytes
        set /a "SIZE_MB=%%~zF / 1048576"
    )
    echo Size: %SIZE_MB% MB (approx)
)

echo.
echo To install:
echo 1. Right-click WFP_IPSEC.msi
echo 2. Select "Install" or "Run as administrator"
echo 3. Follow the installation wizard
echo.
echo Features available during installation:
echo - Server Application
echo - Client Application
echo - Documentation (always installed)
echo - Source Code (optional)
echo - Firewall Configuration (optional)
echo.
pause
