@echo off
cd /d "%~dp0"
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
g++ -std=c++17 -Wall -Wextra -pedantic -static train.cpp main.cpp file.cpp -o trains.exe
if errorlevel 1 pause
