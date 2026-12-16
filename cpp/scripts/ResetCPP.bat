@echo off

REM Remove generated C++ build and Premake files.

setlocal

set "SCRIPT_DIR=%~dp0"
pushd "%SCRIPT_DIR%.." || exit /b 1

echo.
echo =========================================
echo Resetting Project C++
echo =========================================
echo.

if exist "bin" (
    echo Removing Binaries...
    rmdir /S /Q "bin"
)

if exist "bin-int" (
    echo Removing Intermediate...
    rmdir /S /Q "bin-int"
)

if exist "build" (
    echo Removing Generated Build Files...
    rmdir /S /Q "build"
)

if exist "Makefile" (
    echo Removing Generated Makefile...
    del /Q "Makefile"
)

if exist "Pintor.sln" (
    echo Removing Pintor.sln...
    del /Q "Pintor.sln"
)

echo.
echo Project reset complete.

popd
if "%~1" NEQ "nopause" pause
