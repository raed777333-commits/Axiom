# AxiomUE5 on Windows

## Requirements
- Windows 10/11
- Unreal Engine 5.7.x installed (Epic Games Launcher)
- Visual Studio 2022 with:
  - Desktop development with C++
  - Game development with C++
  - Windows 10/11 SDK

## Clone and Build
1. Clone this repo on your Windows PC.
2. Open `cmd` or PowerShell in `AxiomUE5/scripts`.
3. Generate project files:
   - `generate_project_files_windows.bat`
4. Build editor target:
   - `build_editor_windows.bat`
5. Run editor:
   - `run_editor_windows.bat`

## One-Command Start (Recommended)
From `AxiomUE5/scripts`:

```bat
bootstrap_windows.bat
```

This will generate project files, build, and open the editor.

## UE Root Detection
- Scripts auto-detect Unreal Engine under common install paths.
- Optional override:
  - `set UE_ROOT=D:\Path\To\UE_5.7`

## Updating Existing Clone (No Re-Clone Needed)
From your existing repo folder:

```powershell
git pull origin main
```

Then rerun build if code changed:

```powershell
cd AxiomUE5\scripts
.\build_editor_windows.bat
.\run_editor_windows.bat
```

## Notes
- This project uses C++ classes under `Source/AxiomUE5`.
- Generated folders (`Binaries`, `Intermediate`, `Saved`, `DerivedDataCache`) are intentionally excluded from git.
- If generation/build fails, open the `.uproject` from Unreal Editor once and retry the scripts.
- If Unreal says modules are missing, choose `Yes` to build; this is expected on fresh machines.
- If auto-detection fails, run:
  - `where /r "C:\Program Files\Epic Games" GenerateProjectFiles.bat`
  - then set `UE_ROOT` to the `UE_x.x` folder that contains that file.
