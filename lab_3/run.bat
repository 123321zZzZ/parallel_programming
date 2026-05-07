@echo off
chcp 65001 >nul
echo ============================================================
echo   Build and Run Lab Work #3
echo   Matrix Multiplication MPI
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

echo [2/4] Run MPI experiments...
echo.
set MPIEXEC=mpiexec
if exist "C:\Program Files\Microsoft MPI\Bin\mpiexec.exe" set MPIEXEC=C:\Program Files\Microsoft MPI\Bin\mpiexec.exe

if exist data\results.csv del data\results.csv
echo Size,Processes,Time_ms,Operations>data\results.csv

for %%P in (1 2 4 8) do (
    echo ------------------------------------------------------------
    echo MPI processes: %%P
    echo ------------------------------------------------------------
    "%MPIEXEC%" -n %%P build\Release\matrix_mult.exe
    if errorlevel 1 (
        echo ERROR: MPI run failed for %%P processes!
        pause
        exit /b 1
    )
    echo.
)

echo [3/4] Verification...
echo.
set PYTHONIOENCODING=utf-8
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
