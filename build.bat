@echo off
rem Configure and build with CMake + Ninja using the IAR Arm toolchain (Cortex-M3).
rem Optional: set IAR_ARM_TOOLKIT_DIR=<IAR install>\arm to select a different IAR version.
setlocal
cd /d "%~dp0"

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_TOOLCHAIN_FILE=cmake/iar-arm-cortex-m3.cmake || exit /b 1
cmake --build build || exit /b 1

echo Output: %~dp0build\hello_world.out
endlocal
