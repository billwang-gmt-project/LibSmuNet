@echo off
REM ═══════════════════════════════════════════════════════════
REM  LibSmuNet Build Script
REM  Builds the C++/CLI wrapper for libsmu (ADALM1000 M1K)
REM ═══════════════════════════════════════════════════════════

setlocal enabledelayedexpansion

REM ── Prerequisites ──
REM  1. Visual Studio 2022 with C++/CLI support
REM  2. CMake (already installed: C:\Program Files\CMake\bin\cmake.exe)
REM  3. vcpkg with libsmu and libusb installed
REM
REM  vcpkg setup:
REM    git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
REM    cd C:\vcpkg && bootstrap-vcpkg.bat
REM    vcpkg install libsmu:x64-windows libusb:x64-windows

set VCPKG_ROOT=C:\vcpkg
set BUILD_DIR=%~dp0build
set VS_GENERATOR="Visual Studio 17 2022"

if not exist "%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" (
    echo [ERROR] vcpkg not found at %VCPKG_ROOT%
    echo Please install vcpkg or set VCPKG_ROOT environment variable.
    exit /b 1
)

echo.
echo ══ Step 1: Configure CMake ══
if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
cmake -S "%~dp0" -B "%BUILD_DIR%" ^
    -G %VS_GENERATOR% -A x64 ^
    -DCMAKE_TOOLCHAIN_FILE="%VCPKG_ROOT%\scripts\buildsystems\vcpkg.cmake" ^
    -DVCPKG_TARGET_TRIPLET=x64-windows

if errorlevel 1 (
    echo [ERROR] CMake configure failed
    exit /b 1
)

echo.
echo ══ Step 2: Build ══
cmake --build "%BUILD_DIR%" --config Release

if errorlevel 1 (
    echo [ERROR] Build failed
    exit /b 1
)

echo.
echo ══ Step 3: Copy output to GmtTestToolV2 ══
set OUTPUT_DIR=%~dp0..\GmtTestToolV2\lib\native
if not exist "%OUTPUT_DIR%" mkdir "%OUTPUT_DIR%"
copy /Y "%BUILD_DIR%\Release\LibSmuNet.dll" "%OUTPUT_DIR%\"
if exist "%BUILD_DIR%\Release\smu.dll" copy /Y "%BUILD_DIR%\Release\smu.dll" "%OUTPUT_DIR%\"
if exist "%BUILD_DIR%\Release\libusb-1.0.dll" copy /Y "%BUILD_DIR%\Release\libusb-1.0.dll" "%OUTPUT_DIR%\"

echo.
echo ══ Build complete ══
echo   LibSmuNet.dll copied to: %OUTPUT_DIR%
echo.
echo To enable in GmtTestToolV2:
echo   dotnet build -p:DefineConstants=HAS_LIBSMU
echo.

endlocal
