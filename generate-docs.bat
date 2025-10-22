@echo off
REM Documentation generation script using Doxygen
REM Copyright 2025 - Licensed under Apache 2.0

echo ==========================================
echo WFP_IPSEC Documentation Generator
echo ==========================================
echo.

REM Check if Doxygen is installed
where doxygen >nul 2>&1
if errorlevel 1 (
    echo ERROR: Doxygen not found in PATH
    echo.
    echo Please install Doxygen from https://www.doxygen.nl/download.html
    echo Or ensure it is added to your system PATH
    echo.
    pause
    exit /b 1
)

REM Display Doxygen version
echo Doxygen found:
doxygen --version
echo.

REM Check if Doxyfile exists
if not exist "Doxyfile" (
    echo ERROR: Doxyfile not found
    echo Please ensure you are running this script from the project root
    pause
    exit /b 1
)

echo Generating documentation...
echo.

REM Generate documentation
doxygen Doxyfile

if errorlevel 1 (
    echo.
    echo ERROR: Documentation generation failed
    pause
    exit /b 1
)

echo.
echo ==========================================
echo Documentation generated successfully!
echo ==========================================
echo.
echo Output location: docs\html\index.html
echo.

REM Check if we can open the documentation
if exist "docs\html\index.html" (
    echo Opening documentation in browser...
    start docs\html\index.html
) else (
    echo Warning: Documentation index file not found
)

echo.
pause
