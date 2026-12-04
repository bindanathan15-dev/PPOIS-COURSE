@echo off
set "PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;C:\Program Files\doxygen\bin;%PATH%"
cd /d "%~dp0"

if "%1"=="run" goto :run
if "%1"=="test" goto :test
if "%1"=="docs" goto :docs
if "%1"=="coverage" goto :coverage

:menu
echo.
echo === LAB 1 MANAGEMENT SCRIPT ===
echo 1. Run Main Program
echo 2. Run Unit Tests
echo 3. Generate Doxygen Docs
echo 4. Run Code Coverage
echo 0. Exit
set /p choice="Select an option (0-4): "
if "%choice%"=="1" goto :run
if "%choice%"=="2" goto :test
if "%choice%"=="3" goto :docs
if "%choice%"=="4" goto :coverage
exit /b 0

:run
if not exist "C:\Temp\PPOIS_LAB1_build" mkdir "C:\Temp\PPOIS_LAB1_build"
cd /d "C:\Temp\PPOIS_LAB1_build"
cmake "%~dp0" > nul
cmake --build . > nul
for /r %%f in (*.exe) do (
    echo %%~nf | findstr /i /v "test compiler cmake" > nul && (
        "%%f"
        goto :done
    )
)
goto :done

:test
if not exist "C:\Temp\PPOIS_LAB1_build" mkdir "C:\Temp\PPOIS_LAB1_build"
cd /d "C:\Temp\PPOIS_LAB1_build"
cmake "%~dp0" > nul
cmake --build . > nul
ctest -C Debug --output-on-failure
goto :done

:docs
cd /d "%~dp0"
doxygen Doxyfile
if exist documentation\html\index.html start "" "documentation\html\index.html"
goto :done

:coverage
if not exist "C:\Temp\PPOIS_LAB1_build_cov" mkdir "C:\Temp\PPOIS_LAB1_build_cov"
cd /d "C:\Temp\PPOIS_LAB1_build_cov"
cmake -G "MinGW Makefiles" "%~dp0" > nul
cmake --build . > nul
ctest --output-on-failure
gcovr -r "%~dp0" --filter ".*src/.*"
goto :done

:done
echo.
pause
