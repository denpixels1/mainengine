@echo off
cd /d "%~dp0"
cmake -S . -B build
if errorlevel 1 goto failed
cmake --build build --config Release
if errorlevel 1 goto failed
start "" "build\bin\MainEngine.exe"
exit /b 0
:failed
echo Build failed. Install Visual Studio 2022 with Desktop development with C++ and CMake.
pause
