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

set "UE_EDITOR=%UE_ROOT%\Engine\Binaries\Win64\UnrealEditor.exe"

if not exist "%UPROJECT%" (
  echo Missing project file: %UPROJECT%
  exit /b 1
)

if not exist "%UE_EDITOR%" (
  echo Missing UnrealEditor.exe: %UE_EDITOR%
  echo UE_ROOT resolved to: %UE_ROOT%
  echo Set UE_ROOT manually to your Unreal install path and try again.
  exit /b 1
)

echo Using UE_ROOT=%UE_ROOT%
"%UE_EDITOR%" "%UPROJECT%" %*
exit /b %ERRORLEVEL%
