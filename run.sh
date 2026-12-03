#!/usr/bin/env bash
#kom ihåg chmod +x run.sh
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
EXE=""

# Different paths/casing depending on generator or CMake target name
if [ -f "$SCRIPT_DIR/build/assetManager" ]; then
    EXE="$SCRIPT_DIR/build/assetManager"
elif [ -f "$SCRIPT_DIR/build/AssetManager" ]; then
    EXE="$SCRIPT_DIR/build/AssetManager"
elif [ -f "$SCRIPT_DIR/build/Debug/assetManager" ]; then
    EXE="$SCRIPT_DIR/build/Debug/assetManager"
elif [ -f "$SCRIPT_DIR/build/Debug/AssetManager" ]; then
    EXE="$SCRIPT_DIR/build/Debug/AssetManager"
fi

if [ -z "$EXE" ]; then
    echo "executable file didn't exist, build first" >&2
    exit 1
fi

"$EXE"