@echo off
setlocal

set "SCRIPT_DIR=%~dp0"
pushd "%SCRIPT_DIR%"

call "%SCRIPT_DIR%generate_project_files_windows.bat"
if errorlevel 1 (
  popd
  exit /b 1
)

call "%SCRIPT_DIR%build_editor_windows.bat"
if errorlevel 1 (
  popd
  exit /b 1
)

call "%SCRIPT_DIR%run_editor_windows.bat"
set "RESULT=%ERRORLEVEL%"
popd
exit /b %RESULT%
