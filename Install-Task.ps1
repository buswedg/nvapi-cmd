#Requires -RunAsAdministrator

try
{
    $ProjectRoot = $PSScriptRoot
    $TaskName = "Custom\NvapiCmd-LogOn-Run"
    $TargetScript = "$ProjectRoot\logon_profile.bat"

    Write-Host "`nRegistering task: $TaskName" -ForegroundColor Cyan

    # Ensure target script exists
    if (-not (Test-Path $TargetScript)) {
        if (Test-Path "$ProjectRoot\logon_profile.dist.bat") {
            Copy-Item "$ProjectRoot\logon_profile.dist.bat" $TargetScript
            Write-Host "Provisioned logon_profile.bat from template." -ForegroundColor Green
        } else {
            Write-Host "ERROR: Target logon script not found at '$TargetScript'." -ForegroundColor Red
            return
        }
    }


    # 1. Task settings
    $Settings = New-ScheduledTaskSettingsSet `
        -ExecutionTimeLimit ([TimeSpan]::Zero) `
        -AllowStartIfOnBatteries `
        -DontStopIfGoingOnBatteries `
        -StartWhenAvailable `
        -Priority 5

    # 2. Clean up existing task
    Get-ScheduledTask -TaskName $TaskName -ErrorAction SilentlyContinue | Unregister-ScheduledTask -Confirm:$false

    # 3. Create logon trigger (Runs 30 seconds after logon)
    Write-Host "Creating logon trigger..." -ForegroundColor Gray
    $Trigger = New-ScheduledTaskTrigger -AtLogOn -User $env:USERNAME
    $Trigger.Delay = "PT30S"

    # 4. Define action to run the logon_profile.bat script elevated and headlessly
    $ArgList = "--headless cmd.exe /c `"$TargetScript`""
    $Action = New-ScheduledTaskAction -Execute "$env:windir\System32\conhost.exe" -Argument $ArgList


    # 5. Register the scheduled task
    Write-Host "Registering scheduled task: $TaskName" -ForegroundColor Gray
    Register-ScheduledTask -Action $Action -Trigger $Trigger -Settings $Settings -TaskName $TaskName -User $env:USERNAME -RunLevel Highest -Force | Out-Null

    Write-Host "`nSUCCESS: Task registered successfully: $TaskName" -ForegroundColor Green
}
catch
{
    Write-Host "An unexpected error occurred: $_" -ForegroundColor Red
}
