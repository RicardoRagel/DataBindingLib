@echo off
REM Script to configure the project using portable MinGW
REM Steps:
REM 1. Run this script: .\configure.bat
REM 2. Compile the project: cd build && cmake --build .
REM 3. Run the project: .\DataBindingLib.exe

set PATH=..\mingw32\bin;%PATH%

echo Using compiler from: ..\mingw32\bin
gcc --version

if not exist build mkdir build
cd build
cmake -G "MinGW Makefiles" -DCMAKE_TOOLCHAIN_FILE=../toolchain.cmake ..
cd ..
