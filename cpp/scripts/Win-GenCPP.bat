@echo off
setlocal

set "SCRIPT_DIR=%~dp0"
pushd "%SCRIPT_DIR%.." || exit /b 1

set "PREMAKE=vendor\bin\premake\premake5.exe"
if not exist "%PREMAKE%" (
    where premake5.exe >nul 2>nul
    if errorlevel 1 (
        echo error: Premake 5 was not found.
        echo Run python scripts\install_premake5.py or add premake5.exe to PATH.
        popd
        pause
        exit /b 1
    )
    set "PREMAKE=premake5.exe"
)

call "%PREMAKE%" vs2022
set "RESULT=%ERRORLEVEL%"
popd

if not "%RESULT%"=="0" (
    echo Premake project generation failed with exit code %RESULT%.
)
pause
exit /b %RESULT%