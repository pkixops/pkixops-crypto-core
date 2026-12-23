@echo off
REM Windows — CMake로 seedcore를 빌드하고 target\classes\native\windows-x86_64\ 로 복사한다.
setlocal

set NATIVE_DIR=%~dp0
set PROJECT_DIR=%NATIVE_DIR%..
set BUILD_DIR=%NATIVE_DIR%build
set OUT_DIR=%PROJECT_DIR%\target\classes\native\windows-x86_64

if not exist "%BUILD_DIR%" mkdir "%BUILD_DIR%"
if not exist "%OUT_DIR%" mkdir "%OUT_DIR%"

cmake -S "%NATIVE_DIR%" -B "%BUILD_DIR%" -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 exit /b 1

cmake --build "%BUILD_DIR%" --config Release
if errorlevel 1 exit /b 1

copy /Y "%BUILD_DIR%\Release\seedcore.dll" "%OUT_DIR%\seedcore.dll"
if errorlevel 1 copy /Y "%BUILD_DIR%\seedcore.dll" "%OUT_DIR%\seedcore.dll"

echo Native library built: %OUT_DIR%\seedcore.dll
endlocal
