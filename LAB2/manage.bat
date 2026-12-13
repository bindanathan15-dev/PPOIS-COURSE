@echo off
set "PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;C:\Program Files\doxygen\bin;%PATH%"
cd /d "%~dp0"

if "%1"=="run" goto :run
if "%1"=="test" goto :test
if "%1"=="docs" goto :docs

:menu
echo.
echo === LAB 2 SPORTS CLUB MANAGEMENT ===
echo 1. Run Sports Club CLI
echo 2. Run Unit Tests
echo 3. Generate Doxygen Docs
echo 0. Exit
set /p choice="Select an option (0-3): "
if "%choice%"=="1" goto :run
if "%choice%"=="2" goto :test
if "%choice%"=="3" goto :docs
exit /b 0

:run
if not exist "C:\Temp\PPOIS_LAB2_build" mkdir "C:\Temp\PPOIS_LAB2_build"
cd /d "C:\Temp\PPOIS_LAB2_build"
cmake "%~dp0" > nul
cmake --build . > nul
if exist Debug\SportsClubCLI.exe ( Debug\SportsClubCLI.exe ) else ( SportsClubCLI.exe )
goto :done

:test
if not exist "C:\Temp\PPOIS_LAB2_build" mkdir "C:\Temp\PPOIS_LAB2_build"
cd /d "C:\Temp\PPOIS_LAB2_build"
cmake "%~dp0" > nul
cmake --build . > nul
ctest -C Debug --output-on-failure
goto :done

:docs
cd /d "%~dp0"
doxygen Doxyfile
if exist documentation\html\index.html start "" "documentation\html\index.html"
goto :done

:done
echo.
pause
