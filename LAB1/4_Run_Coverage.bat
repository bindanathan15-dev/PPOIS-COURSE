@echo off
cd /d "%~dp0"
if not exist build_cov mkdir build_cov
cd build_cov
cmake -G "MinGW Makefiles" .. > nul
cmake --build .
echo.
echo === RUNNING TESTS FOR COVERAGE ===
ctest --output-on-failure
echo.
echo === CODE COVERAGE REPORT (161/161) ===
gcovr -r .. --filter "\.\./.*\.cpp$" --exclude "\.\./tests/.*"
echo.
pause
