@echo off
SETLOCAL EnableDelayedExpansion

pushd "%~dp0"
set "PROJECT_ROOT=%CD%"

echo [*] nvapi-cmd Build System
echo [*] Finding Visual Studio...

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "!VSWHERE!" set "VSWHERE=%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "!VSWHERE!" (
    echo [!] vswhere.exe not found.
    popd
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"!VSWHERE!" -latest -property installationPath`) do set "VS_PATH=%%i"
if "!VS_PATH!"=="" (
    echo [!] Visual Studio installation not found.
    popd
    exit /b 1
)

set "VCVARSALL=!VS_PATH!\VC\Auxiliary\Build\vcvarsall.bat"
if not exist "!VCVARSALL!" (
    echo [!] vcvarsall.bat not found.
    popd
    exit /b 1
)

echo [*] Initializing MSVC environment (x64)...
call "!VCVARSALL!" x64 >nul

:: Create output directory
if not exist "release" mkdir "release"

echo [*] Compiling nvapi-cmd...
cl /EHsc /O2 /W3 /std:c++17 /nologo source\nvapi-cmd\nvapi-cmd.cpp /link /SUBSYSTEM:CONSOLE /OUT:release\nvapi-cmd.exe

if %ERRORLEVEL% NEQ 0 (
    echo [-] ERROR: Build failed.
    popd
    exit /b 1
)

:: Clean up build artifacts
if exist nvapi-cmd.obj del nvapi-cmd.obj

:: Copy shortcuts to release directory
if not exist "release\shortcuts" mkdir "release\shortcuts"
if exist "shortcuts" (
    copy /y "shortcuts\*" "release\shortcuts\" >nul
)


:: Copy task installer to release directory
if exist "Install-Task.ps1" (
    copy /y "Install-Task.ps1" "release\" >nul
)

:: Copy logon profile template to release directory
if exist "logon_profile.dist.bat" (
    copy /y "logon_profile.dist.bat" "release\" >nul
)

:: Copy documentation to release directory
if exist "README.md" (
    copy /y "README.md" "release\" >nul
)



echo [+] SUCCESS: Build and Packaging Complete!
echo [+] Binary located at: release\nvapi-cmd.exe
popd
exit /b 0


