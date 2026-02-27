# Project Axiom Workspace

## Current Primary Runtime
- Unreal Engine project: `/Users/shadi/Documents/Educational Game/AxiomUE5/AxiomUE5.uproject`

## Notes
- Root-level `index.html`, `game.js`, and `styles.css` are an earlier local movement harness and are no longer the primary implementation target.
- Active implementation path is UE5 C++.

## UE5 Commands
- Build editor target with Metal toolchain:
  - `/Users/shadi/Documents/Educational Game/AxiomUE5/scripts/build_editor_with_metal.sh`
- Run editor with Metal toolchain:
  - `/Users/shadi/Documents/Educational Game/AxiomUE5/scripts/run_editor_with_metal.sh`

## UE5 Editor Notes
- If `Window -> World Settings` is not visible in your layout, use toolbar `Settings -> World Settings`.
- If a level is empty/untitled, `AxiomGameMode` now auto-spawns a minimal playable scene at runtime (floor, player start, base lighting, sky/fog).

## Windows PC
- Windows quickstart:
  - `/Users/shadi/Documents/Educational Game/AxiomUE5/README_WINDOWS.md`
- Windows scripts:
  - `/Users/shadi/Documents/Educational Game/AxiomUE5/scripts/generate_project_files_windows.bat`
  - `/Users/shadi/Documents/Educational Game/AxiomUE5/scripts/build_editor_windows.bat`
  - `/Users/shadi/Documents/Educational Game/AxiomUE5/scripts/run_editor_windows.bat`
  - `/Users/shadi/Documents/Educational Game/AxiomUE5/scripts/bootstrap_windows.bat`

## Coordination CLI
- Verify: `python3 /Users/shadi/Documents/Educational\ Game/coordination/scripts/orchestrator_stub.py verify`
- Report: `python3 /Users/shadi/Documents/Educational\ Game/coordination/scripts/orchestrator_stub.py report`
- Sync master snapshot: `python3 /Users/shadi/Documents/Educational\ Game/coordination/scripts/orchestrator_stub.py sync`
