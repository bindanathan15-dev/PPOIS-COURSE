@echo off
set "PATH=C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin;%PATH%"
cd /d "%~dp0"
if not exist build mkdir build
cd build
cmake .. > nul
cmake --build .
echo.
echo === RUNNING UNIT TESTS ===
ctest -C Debug --output-on-failure
echo.
pause
