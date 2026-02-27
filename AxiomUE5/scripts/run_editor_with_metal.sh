#!/usr/bin/env bash
set -euo pipefail

PROJECT_ROOT="/Users/shadi/Documents/Educational Game/AxiomUE5"
UPROJECT="$PROJECT_ROOT/AxiomUE5.uproject"
UE_EDITOR="/Users/Shared/Epic Games/UE_5.7/Engine/Binaries/Mac/UnrealEditor"

if [[ ! -f "$UPROJECT" ]]; then
  echo "Missing project file: $UPROJECT" >&2
  exit 1
fi

if [[ ! -x "$UE_EDITOR" ]]; then
  echo "Missing UnrealEditor binary: $UE_EDITOR" >&2
  exit 1
fi

METAL_ID="$(xcodebuild -showComponent MetalToolchain -json | python3 -c 'import json,sys; print(json.load(sys.stdin)["toolchainIdentifier"])')"
export TOOLCHAINS="$METAL_ID"

echo "Using TOOLCHAINS=$TOOLCHAINS"
exec "$UE_EDITOR" "$UPROJECT" "$@"
