@echo off
setlocal enabledelayedexpansion
set "PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;C:\Program Files\doxygen\bin;C:\Program Files\OpenCppCoverage;%PATH%"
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
cmake -Wno-dev "%~dp0" > nul
cmake --build . --config Debug > nul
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
cmake -Wno-dev -DBUILD_TESTING=ON -Dgtest_force_shared_crt=ON "%~dp0" > nul
cmake --build . --config Debug > nul
ctest -C Debug --output-on-failure
goto :done

:docs
cd /d "%~dp0"
doxygen Doxyfile
if exist documentation\html\index.html start "" "documentation\html\index.html"
goto :done

:coverage
if not exist "C:\Temp\PPOIS_LAB1_build" mkdir "C:\Temp\PPOIS_LAB1_build"
cd /d "C:\Temp\PPOIS_LAB1_build"
cmake -Wno-dev -DBUILD_TESTING=ON -Dgtest_force_shared_crt=ON "%~dp0" > nul
cmake --build . --config Debug > nul
if exist coverage_report rmdir /s /q coverage_report
mkdir coverage_report
set "IDX=0"
set "MERGE_ARGS="
for %%f in (Debug\*Tests*.exe Debug\*test*.exe) do (
    set /a IDX+=1
    OpenCppCoverage.exe --quiet --sources="%~dp0src" --sources="%~dp0include" --export_type=binary:coverage_report\cov_!IDX!.bin -- "%%f" > nul
    set "MERGE_ARGS=!MERGE_ARGS! --input_coverage=coverage_report\cov_!IDX!.bin"
)
OpenCppCoverage.exe --quiet !MERGE_ARGS! --export_type=html:coverage_report\html
if exist coverage_report\html\index.html start "" "coverage_report\html\index.html"
goto :done

:done
echo.
pause