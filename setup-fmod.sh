#!/usr/bin/env bash
# Extracts native Linux FMOD shared libraries from the official FMOD Studio for Unreal 5.7 Linux zip.
# Run once after cloning.
set -euo pipefail

if [ $# -ne 1 ] || [ ! -f "$1" ]; then
  echo "Usage: $0 <fmodstudio-ue5.7-linux.zip>" >&2
  exit 2
fi

ZIP=$1
ROOT=$(cd "$(dirname "$(readlink -f "$0")")" && pwd)
DST="$ROOT/Plugins/FMODStudio/Binaries/Linux"
LIBS=(libfmod.so libfmodL.so libfmodstudio.so libfmodstudioL.so libfmod_haptics.so libresonanceaudio.so)

TMP=$(mktemp -d)
trap 'rm -rf "$TMP"' EXIT

unzip -q "$ZIP" -d "$TMP"
mkdir -p "$DST"

copied=0
for lib in "${LIBS[@]}"; do
  src=$(find "$TMP" -path "*/Binaries/Linux/$lib" -print -quit)
  if [ -n "$src" ]; then
    cp -f "$src" "$DST/$lib"
    copied=$((copied + 1))
  fi
done

if [ "$copied" -eq 0 ]; then
  echo "No Linux FMOD libraries found in $ZIP" >&2
  exit 1
fi
echo "[OK] Extracted $copied native Linux FMOD libraries to $DST"
