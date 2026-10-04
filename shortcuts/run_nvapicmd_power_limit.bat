@echo off
call "%~dp0_ensure_admin.bat" "%~f0" %*
if %errorLevel% NEQ 0 exit /b %errorLevel%

pushd "%~dp0"

:: Configuration
set "GPU_ID=1"
set "POWER_LIMIT=100"

echo [*] Setting GPU %GPU_ID% power limit to %POWER_LIMIT%%%...
..\nvapi-cmd.exe -power %GPU_ID% %POWER_LIMIT%

if %ERRORLEVEL% NEQ 0 (
    echo [!] ERROR: Failed to set power limit.
    pause
    popd
    exit /b 1
)

echo [+] SUCCESS: Power limit set successfully!
timeout /t 3 >nul
popd
exit /b 0
