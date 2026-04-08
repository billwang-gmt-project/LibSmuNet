@echo off
REM ═══════════════════════════════════════════════════════════
REM  Build smu_capi.dll — C wrapper for libsmu C++ API
REM  Requires: Visual Studio 2022 with C++ workload
REM ═══════════════════════════════════════════════════════════

setlocal

set "VCVARS=C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat"
if not exist "%VCVARS%" (
    echo [ERROR] vcvarsall.bat not found
    exit /b 1
)
call "%VCVARS%" x64

set LIBSMU_DIR=C:\Program Files\Analog Devices\libsmu
set LIBSMU_INCLUDE=D:\github\libsmu\include
set SRC=%~dp0
set OUT=%SRC%..\..\GmtTestToolV2\lib\native

echo.
echo == Step 1: Generate import library from libsmu.dll ==

REM Extract all exports and create .def file
echo LIBRARY libsmu.dll> "%SRC%libsmu.def"
echo EXPORTS>> "%SRC%libsmu.def"
dumpbin /exports "%LIBSMU_DIR%\libsmu.dll" | findstr /R "^  *[0-9][0-9]*  *[0-9A-Fa-f]" | for /f "tokens=4" %%a in ('findstr /R "^  *[0-9]"') do echo %%a>> "%SRC%libsmu.def"

REM Actually, use a Python one-liner to parse dumpbin output properly
python -c "import subprocess,re; out=subprocess.check_output(['dumpbin','/exports',r'C:\Program Files\Analog Devices\libsmu\libsmu.dll'],text=True); names=[m.group(1) for m in re.finditer(r'^\s+\d+\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+(\S+)',out,re.M)]; f=open(r'%SRC%libsmu.def','w'); f.write('LIBRARY libsmu.dll\nEXPORTS\n'); f.write('\n'.join(names)); f.close(); print(f'Exported {len(names)} symbols')"

lib /nologo /def:"%SRC%libsmu.def" /machine:x64 /out:"%SRC%libsmu.lib"

if not exist "%SRC%libsmu.lib" (
    echo [ERROR] Failed to generate import library
    exit /b 1
)

echo.
echo == Step 2: Compile smu_capi.cpp ==

cl /nologo /EHsc /O2 /MD /std:c++17 ^
    /I"%LIBSMU_INCLUDE%" ^
    /DSMU_CAPI_EXPORTS ^
    /c "%SRC%smu_capi.cpp" ^
    /Fo"%SRC%smu_capi.obj"

if errorlevel 1 (
    echo [ERROR] Compilation failed
    exit /b 1
)

echo.
echo == Step 3: Link smu_capi.dll ==

link /nologo /DLL ^
    /OUT:"%SRC%smu_capi.dll" ^
    /IMPLIB:"%SRC%smu_capi_imp.lib" ^
    "%SRC%smu_capi.obj" ^
    "%SRC%libsmu.lib"

if errorlevel 1 (
    echo [ERROR] Link failed
    exit /b 1
)

echo.
echo == Step 4: Copy outputs ==

if not exist "%OUT%" mkdir "%OUT%"
copy /Y "%SRC%smu_capi.dll" "%OUT%\"
copy /Y "%LIBSMU_DIR%\libsmu.dll" "%OUT%\"
copy /Y "%LIBSMU_DIR%\libusb-1.0.dll" "%OUT%\"

echo.
echo == Done ==
echo   Output: %OUT%\smu_capi.dll
echo.

endlocal
