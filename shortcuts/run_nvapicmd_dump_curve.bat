@echo off
call "%~dp0_ensure_admin.bat" "%~f0" %*
if %errorLevel% NEQ 0 exit /b %errorLevel%

pushd "%~dp0"
set "GPU_ID=1"
set "CURVES_DIR=..\curves"
set "CURRENT_CSV=%CURVES_DIR%\current.csv"
set "DEFAULT_CSV=%CURVES_DIR%\default.csv"

echo [*] Ensuring curves directory exists at %CURVES_DIR%...
if not exist "%CURVES_DIR%" mkdir "%CURVES_DIR%"

echo [*] Dumping current voltage/frequency curve for GPU %GPU_ID% to %CURRENT_CSV%...
..\nvapi-cmd.exe -curve %GPU_ID% -1 "%CURRENT_CSV%"

if %ERRORLEVEL% NEQ 0 (
    echo [!] ERROR: Failed to dump curve.
    pause
    popd
    exit /b 1
)

if not exist "%DEFAULT_CSV%" (
    echo [*] Creating %DEFAULT_CSV% from current curve...
    copy /y "%CURRENT_CSV%" "%DEFAULT_CSV%" >nul
)

echo [+] SUCCESS: Curve saved! You can edit %DEFAULT_CSV% to customize your curve.
timeout /t 5 >nul
popd
exit /b 0
