@echo off
:: This script is run by the NvapiCmd-LogOn-Run scheduled task at logon.
:: Feel free to edit this file to customize your startup configuration.

pushd "%~dp0"

echo [*] Applying Logon Profile...

if exist "curves\default.csv" (
    nvapi-cmd.exe -power 1 100 -core 1 0 0 -mem 1 0 0 -curve 1 1 curves\default.csv -log 0
) else (
    echo [!] curves\default.csv not found. Applying default power and clock settings only...
    nvapi-cmd.exe -power 1 100 -core 1 0 0 -mem 1 0 0 -log 0
)

popd
