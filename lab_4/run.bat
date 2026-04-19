@echo off
chcp 65001 >nul
echo ============================================================
echo   Build and Run Lab Work #4
echo   Matrix Multiplication CUDA
echo ============================================================
echo.

cd /d %~dp0

echo [1/3] Build project...
if exist build\CMakeCache.txt rmdir /s /q build
if not exist build mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
if errorlevel 1 (
    echo ERROR: CMake configuration failed!
    cd ..
    pause
    exit /b 1
)
cmake --build . --config Release
if errorlevel 1 (
    echo ERROR: Build failed!
    cd ..
    pause
    exit /b 1
)
cd ..
echo Build completed!
echo.

echo [2/3] Run CUDA experiments...
echo.
build\Release\matrix_mult.exe
if errorlevel 1 (
    echo ERROR: Program failed!
    pause
    exit /b 1
)
echo.

echo [3/3] Verification...
echo.
python verify.py
if errorlevel 1 (
    echo WARNING: Verification failed!
)
echo.

echo ============================================================
echo   Done!
echo ============================================================
pause
