@echo off
setlocal enabledelayedexpansion
set "PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;C:\Program Files\doxygen\bin;%PATH%"
cd /d "%~dp0"

if "%1"=="run" goto :run
if "%1"=="test" goto :test
if "%1"=="docs" goto :docs

:menu
echo.
echo === LAB 3 BANKING SYSTEM MANAGEMENT ===
echo 1. Run Banking System CLI
echo 2. Run Unit Tests
echo 3. Generate Doxygen Docs
echo 0. Exit
set /p choice="Select an option (0-3): "
if "%choice%"=="1" goto :run
if "%choice%"=="2" goto :test
if "%choice%"=="3" goto :docs
exit /b 0

:run
if not exist "C:\Temp\PPOIS_LAB3_build" mkdir "C:\Temp\PPOIS_LAB3_build"
cd /d "C:\Temp\PPOIS_LAB3_build"
cmake "%~dp0" > nul
cmake --build . > nul
set "APP_EXE="
for %%f in (Debug\*.exe *.exe) do (
    echo %%~nf | findstr /i "test compiler CMake" >nul
    if errorlevel 1 (
        set "APP_EXE=%%f"
        goto :found_app
    )
)
:found_app
if defined APP_EXE (
    "!APP_EXE!"
) else (
    echo [ERROR] CLI executable not found.
)
goto :done

:test
if not exist "C:\Temp\PPOIS_LAB3_build" mkdir "C:\Temp\PPOIS_LAB3_build"
cd /d "C:\Temp\PPOIS_LAB3_build"
cmake "%~dp0" > nul
cmake --build . > nul
ctest -C Debug --output-on-failure
goto :done

:docs
cd /d "%~dp0"
doxygen Doxyfile
if exist documentation\html\index.html (
    start "" "documentation\html\index.html"
) else if exist docs\html\index.html (
    start "" "docs\html\index.html"
)
goto :done

:done
echo.
pause