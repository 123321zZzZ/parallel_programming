@echo off
chcp 65001 >nul
echo ============================================================
echo   Build and Run Lab Work #2
echo   Matrix Multiplication OpenMP
echo ============================================================
echo.

cd /d %~dp0

echo [1/4] Build project...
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

echo [2/4] Run program...
echo.
build\Release\matrix_mult.exe
if errorlevel 1 (
    echo ERROR: Program failed!
    pause
    exit /b 1
)
echo.

echo [3/4] Verification...
echo.
python verify.py
if errorlevel 1 (
    echo WARNING: Verification failed!
)
echo.

echo [4/4] Plot results...
echo.
python plot_results.py
if errorlevel 1 (
    echo WARNING: Plot generation failed! Install matplotlib: pip install matplotlib
)
echo.

echo ============================================================
echo   Done!
echo ============================================================
pause
