@echo off
REM Build script for MAC-Telnet on Windows
REM This script automatically detects your compiler and builds the project

setlocal enabledelayedexpansion

echo ========================================
echo MAC-Telnet Windows Build Script
echo ========================================
echo.

REM Check if CMake is installed
where cmake >nul 2>nul
if %ERRORLEVEL% neq 0 (
    echo ERROR: CMake not found in PATH
    echo Please install CMake from https://cmake.org/download/
    echo.
    pause
    exit /b 1
)

REM Detect OpenSSL installation
set OPENSSL_ROOT=
if exist "C:\Program Files\OpenSSL-Win64" (
    set OPENSSL_ROOT=C:\Program Files\OpenSSL-Win64
) else if exist "C:\Program Files (x86)\OpenSSL-Win32" (
    set OPENSSL_ROOT=C:\Program Files (x86)\OpenSSL-Win32
) else if exist "C:\OpenSSL-Win64" (
    set OPENSSL_ROOT=C:\OpenSSL-Win64
) else if exist "C:\OpenSSL-Win32" (
    set OPENSSL_ROOT=C:\OpenSSL-Win32
)

if "%OPENSSL_ROOT%"=="" (
    echo WARNING: OpenSSL not found in standard locations
    echo Please install OpenSSL from https://slproweb.com/products/Win32OpenSSL.html
    echo Or set OPENSSL_ROOT_DIR environment variable
    echo.
    set /p OPENSSL_ROOT="Enter OpenSSL installation path (or press Enter to continue): "
)

if not "%OPENSSL_ROOT%"=="" (
    echo Using OpenSSL from: %OPENSSL_ROOT%
    echo.
)

REM Detect compiler
set GENERATOR=
set COMPILER=

REM Check for Visual Studio 2022
where cl.exe >nul 2>nul
if %ERRORLEVEL% equ 0 (
    cl.exe 2>&1 | findstr /C:"Version 19.3" >nul
    if !ERRORLEVEL! equ 0 (
        set GENERATOR=Visual Studio 17 2022
        set COMPILER=Visual Studio 2022
    )
)

REM Check for Visual Studio 2019
if "%GENERATOR%"=="" (
    where cl.exe >nul 2>nul
    if !ERRORLEVEL! equ 0 (
        cl.exe 2>&1 | findstr /C:"Version 19.2" >nul
        if !ERRORLEVEL! equ 0 (
            set GENERATOR=Visual Studio 16 2019
            set COMPILER=Visual Studio 2019
        )
    )
)

REM Check for MinGW
if "%GENERATOR%"=="" (
    where mingw32-make.exe >nul 2>nul
    if !ERRORLEVEL! equ 0 (
        set GENERATOR=MinGW Makefiles
        set COMPILER=MinGW
    )
)

REM Check for generic make
if "%GENERATOR%"=="" (
    where make.exe >nul 2>nul
    if !ERRORLEVEL! equ 0 (
        set GENERATOR=Unix Makefiles
        set COMPILER=GCC/Clang
    )
)

if "%GENERATOR%"=="" (
    echo ERROR: No suitable compiler found
    echo.
    echo Please install one of the following:
    echo   - Visual Studio 2019 or later
    echo   - MinGW-w64
    echo.
    pause
    exit /b 1
)

echo Detected compiler: %COMPILER%
echo Using generator: %GENERATOR%
echo.

REM Create build directory
if not exist build mkdir build
cd build

REM Configure with CMake
echo Configuring project...
echo.

set CMAKE_ARGS=-G "%GENERATOR%"

if not "%OPENSSL_ROOT%"=="" (
    set CMAKE_ARGS=!CMAKE_ARGS! -DOPENSSL_ROOT_DIR="%OPENSSL_ROOT%"
)

REM Add architecture for Visual Studio
if "%COMPILER:~0,13%"=="Visual Studio" (
    set CMAKE_ARGS=!CMAKE_ARGS! -A x64
)

REM Set build type for non-Visual Studio
if not "%COMPILER:~0,13%"=="Visual Studio" (
    set CMAKE_ARGS=!CMAKE_ARGS! -DCMAKE_BUILD_TYPE=Release
)

echo Running: cmake .. %CMAKE_ARGS%
echo.
cmake .. %CMAKE_ARGS%

if %ERRORLEVEL% neq 0 (
    echo.
    echo ERROR: CMake configuration failed
    echo.
    cd ..
    pause
    exit /b 1
)

echo.
echo Building project...
echo.

if "%COMPILER:~0,13%"=="Visual Studio" (
    cmake --build . --config Release
    set BUILD_DIR=Release
) else (
    cmake --build .
    set BUILD_DIR=.
)

if %ERRORLEVEL% neq 0 (
    echo.
    echo ERROR: Build failed
    echo.
    cd ..
    pause
    exit /b 1
)

echo.
echo ========================================
echo Build completed successfully!
echo ========================================
echo.

REM Create bin directory and copy executables
cd ..
if not exist bin mkdir bin

if exist build\%BUILD_DIR%\mactelnet.exe (
    copy build\%BUILD_DIR%\*.exe bin\ >nul 2>nul
    echo Executables copied to bin\ directory:
    echo.
    dir /b bin\*.exe
    echo.
) else (
    echo WARNING: Executables not found in expected location
    echo Please check the build\ directory manually
    echo.
)

echo Build directory: %CD%\build
echo Executables directory: %CD%\bin
echo.

REM Check for OpenSSL DLLs
if not "%OPENSSL_ROOT%"=="" (
    if exist "%OPENSSL_ROOT%\bin" (
        echo.
        echo NOTE: You may need to copy OpenSSL DLLs or add them to PATH:
        echo %OPENSSL_ROOT%\bin
        echo.
        set /p COPY_DLLS="Copy OpenSSL DLLs to bin directory? (y/n): "
        if /i "!COPY_DLLS!"=="y" (
            if exist "%OPENSSL_ROOT%\bin\libcrypto-3-x64.dll" (
                copy "%OPENSSL_ROOT%\bin\libcrypto-3-x64.dll" bin\ >nul 2>nul
                copy "%OPENSSL_ROOT%\bin\libssl-3-x64.dll" bin\ >nul 2>nul
                echo DLLs copied successfully
            ) else if exist "%OPENSSL_ROOT%\bin\libcrypto-1_1-x64.dll" (
                copy "%OPENSSL_ROOT%\bin\libcrypto-1_1-x64.dll" bin\ >nul 2>nul
                copy "%OPENSSL_ROOT%\bin\libssl-1_1-x64.dll" bin\ >nul 2>nul
                echo DLLs copied successfully
            )
        )
    )
)

echo.
echo To run the programs, navigate to the bin directory:
echo   cd bin
echo   mactelnet.exe -h
echo.
pause
