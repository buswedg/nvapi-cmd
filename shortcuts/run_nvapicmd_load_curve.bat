@echo off
call "%~dp0_ensure_admin.bat" "%~f0" %*
if %errorLevel% NEQ 0 exit /b %errorLevel%

pushd "%~dp0"
set "GPU_ID=1"
set "DEFAULT_CSV=..\curves\default.csv"

if not exist "%DEFAULT_CSV%" (
    echo [!] ERROR: %DEFAULT_CSV% not found!
    echo [!] Run run_nvapicmd_dump_curve.bat first to initialize it.
    pause
    popd
    exit /b 1
)

echo [*] Loading and setting curve for GPU %GPU_ID% from %DEFAULT_CSV%...
..\nvapi-cmd.exe -curve %GPU_ID% 1 "%DEFAULT_CSV%"

if %ERRORLEVEL% NEQ 0 (
    echo [!] ERROR: Failed to load curve.
    pause
    popd
    exit /b 1
)

echo [+] SUCCESS: Curve loaded successfully!
timeout /t 3 >nul
popd
exit /b 0
