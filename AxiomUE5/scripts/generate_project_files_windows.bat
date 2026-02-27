@echo off
setlocal

set "SCRIPT_DIR=%~dp0"
set "PROJECT_ROOT=%SCRIPT_DIR%.."
for %%I in ("%PROJECT_ROOT%") do set "PROJECT_ROOT=%%~fI"
set "UPROJECT=%PROJECT_ROOT%\AxiomUE5.uproject"

if not defined UE_ROOT set "UE_ROOT=C:\Program Files\Epic Games\UE_5.7"
set "GEN_BAT=%UE_ROOT%\Engine\Build\BatchFiles\GenerateProjectFiles.bat"

if not exist "%UPROJECT%" (
  echo Missing project file: %UPROJECT%
  exit /b 1
)

if not exist "%GEN_BAT%" (
  echo Missing GenerateProjectFiles.bat: %GEN_BAT%
  echo Set UE_ROOT to your Unreal install path and try again.
  exit /b 1
)

call "%GEN_BAT%" -project="%UPROJECT%" -game -engine
exit /b %ERRORLEVEL%
