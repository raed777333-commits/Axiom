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
3. If Unreal is not in `C:\Program Files\Epic Games\UE_5.7`, set:
   - `set UE_ROOT=D:\Path\To\UE_5.7`
4. Generate project files:
   - `generate_project_files_windows.bat`
5. Build editor target:
   - `build_editor_windows.bat`
6. Run editor:
   - `run_editor_windows.bat`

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
