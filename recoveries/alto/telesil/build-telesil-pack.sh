#!/usr/bin/env bash
# Usage: ./build-telesil-pack.sh [telesil.dsk44]

set -euo pipefail
export LC_ALL=C

readonly ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$ROOT/../shared/diablo44.sh"
trap 'rm -rf "$WORK"' EXIT

readonly PACK="${1:-telesil.dsk44}"
readonly PACK_SHA256="52da88260de41cab00aa52bda45e25b0a99daec3d9869a232dfdc94c69be5072"
readonly PICTURES_URL="https://xeroxparcarchive.computerhistory.org/indigo/telesil/Pictures.dm!1"
readonly PICTURES_SHA256="6dfd2b7c7c1f206643988ccf94f8e772cf0ac64d5415647949b743bd2a618a45"
readonly OURS="RectangleDefs.mesa SchedDefs.mesa IdleDefs.mesa OldPupDefs.mesa Rectangles.mesa IdleKeys.mesa OldPup.mesa TeleSil.config"

extract_mesa6_files() {
  local name
  "$ROOT/../mesa-6/build-mesa6-pack.sh" "$WORK/mesa6.dsk44"
  while read -r name; do
    "$WORK/par-diablo44" -1 "$WORK/mesa6.dsk44" -e "$name." "$WORK/$name" >> "$WORK/par.log"
  done < "$ROOT/mesa6-files"
}

adapt_source() {
  local source="$1" name="$(basename "$1")"
  if [ "$name" = "TeleSilPup.mesa" ]; then
    sed 's/PupDefs/OldPupDefs/g' "$source" > "$WORK/renamed"
    mv "$WORK/renamed" "$source"
  fi
  patch_source "$source" "$ROOT/patches/$name.patch"
}

insert_telesil_files() {
  local url name sha256
  while read -r url name sha256; do
    download "$url" "$WORK/$name" "$sha256"
    adapt_source "$WORK/$name"
    insert "$WORK/$name"
  done < "$ROOT/telesil-files"
}

insert_pictures() {
  local name
  download "$PICTURES_URL" "$WORK/Pictures.dm" "$PICTURES_SHA256"
  while read -r name; do
    "$ROOT/extract-from-dump.py" "$WORK/Pictures.dm" "$name" "$WORK/$name"
    insert "$WORK/$name"
  done < "$ROOT/picture-files"
}

insert_ours() {
  local name
  for name in $OURS; do
    insert_text "$ROOT/ours/$name"
  done
  insert_text "$ROOT/compile-telesil.cm"
}

build_diablo44_tools
format_pack_with_os "$WORK/pack"
extract_mesa6_files
insert_listed "$ROOT/mesa6-files"
insert_telesil_files
insert_pictures
insert_ours
deliver_pack "$WORK/pack" "$PACK_SHA256" "$PACK"
