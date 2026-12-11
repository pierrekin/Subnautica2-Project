#!/usr/bin/env bash
# Copies FMOD banks from the local Subnautica 2 install (GameInstallDirectory.txt) into the project.
# Run once after cloning and again after game updates.
set -euo pipefail

ROOT=$(cd "$(dirname "$(readlink -f "$0")")" && pwd)
GAME_FILE="$ROOT/GameInstallDirectory.txt"

if [ ! -f "$GAME_FILE" ]; then
  echo "GameInstallDirectory.txt not found at $GAME_FILE" >&2
  exit 1
fi

SN2_PATH=$(grep -v '^[[:space:]]*$' "$GAME_FILE" | grep -v '^[[:space:]]*;' | head -n 1 | tr -d '\r' | sed 's/^[[:space:]]*//;s/[[:space:]]*$//')
if [ -z "$SN2_PATH" ] || [ ! -d "$SN2_PATH" ]; then
  echo "Subnautica 2 install not found at '$SN2_PATH'. Check GameInstallDirectory.txt." >&2
  exit 1
fi

BANK_SRC="$SN2_PATH/Content/FMOD/Desktop"
BANK_DST="$ROOT/Content/FMOD/Desktop"

if [ ! -d "$BANK_SRC" ]; then
  echo "FMOD banks not found at $BANK_SRC" >&2
  exit 1
fi

mkdir -p "$BANK_DST"

removed=0
for existing in "$BANK_DST"/*.bank; do
  [ -e "$existing" ] || continue
  base=$(basename "$existing")
  if [ ! -e "$BANK_SRC/$base" ]; then
    echo "  - removing stale bank $base"
    rm -f "$existing"
    removed=$((removed + 1))
  fi
done

copied=0
for src in "$BANK_SRC"/*; do
  [ -f "$src" ] || continue
  cp -f "$src" "$BANK_DST/$(basename "$src")"
  copied=$((copied + 1))
done

echo "[OK] FMOD banks copied from $BANK_SRC ($copied copied, $removed stale removed)"
