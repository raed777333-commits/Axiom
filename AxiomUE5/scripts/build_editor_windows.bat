@echo off
setlocal

set "SCRIPT_DIR=%~dp0"
set "PROJECT_ROOT=%SCRIPT_DIR%.."
for %%I in ("%PROJECT_ROOT%") do set "PROJECT_ROOT=%%~fI"
set "UPROJECT=%PROJECT_ROOT%\AxiomUE5.uproject"

call "%SCRIPT_DIR%detect_ue_root_windows.bat"
if errorlevel 1 (
  exit /b 1
)

set "BUILD_BAT=%UE_ROOT%\Engine\Build\BatchFiles\Build.bat"

if not exist "%UPROJECT%" (
  echo Missing project file: %UPROJECT%
  exit /b 1
)

if not exist "%BUILD_BAT%" (
  echo Missing Build.bat: %BUILD_BAT%
  echo UE_ROOT resolved to: %UE_ROOT%
  echo Set UE_ROOT manually to your Unreal install path and try again.
  exit /b 1
)

echo Using UE_ROOT=%UE_ROOT%
call "%BUILD_BAT%" AxiomUE5Editor Win64 Development "%UPROJECT%" -NoHotReload -WaitMutex
exit /b %ERRORLEVEL%
