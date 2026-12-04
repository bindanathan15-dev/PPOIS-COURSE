@echo off
set "PATH=C:\Program Files\doxygen\bin;%PATH%"
cd /d "%~dp0"
echo === GENERATING DOXYGEN DOCUMENTATION ===
doxygen Doxyfile
if exist documentation\html\index.html (
    start "" "documentation\html\index.html"
) else if exist docs\html\index.html (
    start "" "docs\html\index.html"
) else if exist html\index.html (
    start "" "html\index.html"
)
echo.
pause
