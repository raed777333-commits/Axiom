@echo off

if defined UE_ROOT (
  if exist "%UE_ROOT%\Engine\Build\BatchFiles\GenerateProjectFiles.bat" (
    exit /b 0
  )
)

set "UE_ROOT="

for %%V in (5.7 5.6 5.5 5.4 5.3 5.2 5.1 5.0) do (
  for %%P in (
    "C:\Program Files\Epic Games\UE_%%V"
    "C:\Program Files (x86)\Epic Games\UE_%%V"
    "D:\Epic Games\UE_%%V"
    "D:\Program Files\Epic Games\UE_%%V"
    "E:\Epic Games\UE_%%V"
  ) do (
    if not defined UE_ROOT if exist "%%~fP\Engine\Build\BatchFiles\GenerateProjectFiles.bat" set "UE_ROOT=%%~fP"
  )
)

if not defined UE_ROOT (
  for %%D in (
    "C:\Program Files\Epic Games"
    "C:\Program Files (x86)\Epic Games"
    "D:\Epic Games"
    "D:\Program Files\Epic Games"
    "E:\Epic Games"
  ) do (
    if exist "%%~fD" (
      for /d %%U in ("%%~fD\UE_*") do (
        if not defined UE_ROOT if exist "%%~fU\Engine\Build\BatchFiles\GenerateProjectFiles.bat" set "UE_ROOT=%%~fU"
      )
    )
  )
)

if defined UE_ROOT (
  exit /b 0
)

echo Could not find Unreal Engine install folder automatically.
echo Install UE 5.x via Epic Games Launcher or set UE_ROOT manually.
exit /b 1
