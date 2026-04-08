@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64

cd /d D:\github\Motor_Test_APP\GmtTestToolWrokspace\LibSmuNet\capi

echo == Step 1: Generate import lib ==
lib /nologo /def:libsmu.def /machine:x64 /out:libsmu.lib
if errorlevel 1 exit /b 1

echo == Step 2: Compile ==
cl /nologo /EHsc /O2 /MD /std:c++17 /I"D:\github\libsmu\include" /DSMU_CAPI_EXPORTS /c smu_capi.cpp /Fo:smu_capi.obj
if errorlevel 1 exit /b 1

echo == Step 3: Link ==
link /nologo /DLL /OUT:smu_capi.dll /IMPLIB:smu_capi_imp.lib smu_capi.obj libsmu.lib
if errorlevel 1 exit /b 1

echo == Step 4: Copy ==
if not exist "..\..\GmtTestToolV2\lib\native" mkdir "..\..\GmtTestToolV2\lib\native"
copy /Y smu_capi.dll "..\..\GmtTestToolV2\lib\native\"
copy /Y "C:\Program Files\Analog Devices\libsmu\libsmu.dll" "..\..\GmtTestToolV2\lib\native\"
copy /Y "C:\Program Files\Analog Devices\libsmu\libusb-1.0.dll" "..\..\GmtTestToolV2\lib\native\"

echo == DONE ==
dir smu_capi.dll
