@echo off
setlocal
rem Let Windows PowerShell load its own built-in modules when launched from pwsh.
set "PSModulePath="
powershell.exe -NoProfile -ExecutionPolicy RemoteSigned -File "%~dp0Start-Local3D.ps1" -Race Select
if errorlevel 1 pause
