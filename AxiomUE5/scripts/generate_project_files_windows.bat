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

set "GEN_BAT=%UE_ROOT%\Engine\Build\BatchFiles\GenerateProjectFiles.bat"

if not exist "%UPROJECT%" (
  echo Missing project file: %UPROJECT%
  exit /b 1
)

if not exist "%GEN_BAT%" (
  echo Missing GenerateProjectFiles.bat: %GEN_BAT%
  echo UE_ROOT resolved to: %UE_ROOT%
  echo Set UE_ROOT manually to your Unreal install path and try again.
  exit /b 1
)

echo Using UE_ROOT=%UE_ROOT%
call "%GEN_BAT%" -project="%UPROJECT%" -game -engine
exit /b %ERRORLEVEL%
