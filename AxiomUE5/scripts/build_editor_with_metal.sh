#!/usr/bin/env bash
set -euo pipefail

PROJECT_ROOT="/Users/shadi/Documents/Educational Game/AxiomUE5"
UPROJECT="$PROJECT_ROOT/AxiomUE5.uproject"
BUILD_SH="/Users/Shared/Epic Games/UE_5.7/Engine/Build/BatchFiles/Mac/Build.sh"

if [[ ! -f "$UPROJECT" ]]; then
  echo "Missing project file: $UPROJECT" >&2
  exit 1
fi

if [[ ! -x "$BUILD_SH" ]]; then
  echo "Missing Build.sh: $BUILD_SH" >&2
  exit 1
fi

METAL_ID="$(xcodebuild -showComponent MetalToolchain -json | python3 -c 'import json,sys; print(json.load(sys.stdin)["toolchainIdentifier"])')"
export TOOLCHAINS="$METAL_ID"

echo "Using TOOLCHAINS=$TOOLCHAINS"
"$BUILD_SH" AxiomUE5Editor Mac Development "$UPROJECT" -NoHotReload -WaitMutex -NoUBA "$@"
