#!/usr/bin/env bash
# Usage: tools/fetch-demo.sh list | <run or room>

set -euo pipefail

source "$(dirname "${BASH_SOURCE[0]}")/fetch-resources.sh"
source "$ROOT/tools/run-files.sh"

readonly INSTALLED="$RESOURCES/restricted"
readonly DEMO_DOWNLOAD="$CACHE/demo-download"
readonly SIZE_OF_EVERYTHING="about 2 GB and a few minutes"

raw_files_of() {
  local url="${1%.git}" commit="$2"
  echo "${url/github.com/raw.githubusercontent.com}/$commit"
}

readonly ALTO_FILES_RAW="$(raw_files_of "$ALTO_FILES_URL" "$ALTO_FILES_COMMIT")"
readonly CONTRALTO2_RAW="$(raw_files_of "$CONTRALTO2_URL" "$CONTRALTO2_COMMIT")"

file_of_demo() {
  local file
  for file in "$RESOURCES/runs/$1.json" "$RESOURCES/rooms/$1.json"; do
    if [ -e "$file" ]; then
      echo "$file"
    fi
  done
}

files_of_demo() {
  local file="$1"
  proms
  packPaths "$file" | LC_ALL=C sort -u
}

proms() {
  sed -n 's|^[^ ]*  restricted/\(contralto2/ROM/.*\)|\1|p' "$MANIFEST"
}

pinned_digest() {
  awk -v path="restricted/$1" '$2 == path { print $1 }' "$MANIFEST"
}

is_installed() {
  local path="$1"
  local digest
  digest="$(pinned_digest "$path")"
  [ -e "$INSTALLED/$path" ] && { [ -z "$digest" ] || has_digest 256 "$digest" "$INSTALLED/$path"; }
}

missing_files() {
  local path
  while read -r path; do
    if ! is_installed "$path"; then
      echo "$path"
    fi
  done
}

is_made_on_an_alto() {
  [ -z "$(pinned_digest "$1")" ] && ! is_built_from_archives "$1"
}

is_built_from_archives() {
  local name="$(basename "$1")"
  if [[ "$1" == disks/diablo/repaired/* ]]; then
    grep -q "/$name " "$PACK_REPAIRS"
    return
  fi
  grep -qE "(^| )$name( |\$)" "$ROOT"/tools/chm-* "$ROOT"/tools/*-pack/pack "$ROOT"/tools/*-pack/packs
}

script_that_makes() {
  local name="$(basename "$1")"
  echo "./build-${name%.*}-pack.sh"
}

why_not_alone() {
  local path="$1"
  local name="$(basename "$path")"
  if is_made_on_an_alto "$path"; then
    echo "$name is made on an emulated Alto, by $(script_that_makes "$path") after ./fetch-resources.sh"
  elif is_built_from_archives "$path"; then
    echo "$name is built from whole archives"
  fi
}

reasons_not_alone() {
  local path
  while read -r path; do
    why_not_alone "$path"
  done
}

origins_of() {
  local path="$1"
  local name="$(basename "$path")"
  case "$path" in
    contralto2/ROM/*) echo "$CONTRALTO2_RAW/ContraltoLib/ROM/${path#contralto2/ROM/}" ;;
    contralto2/Disks/*) echo "$CONTRALTO2_RAW/Contralto/Disks/$name" ;;
    disks/trident/*) echo "$CONTRALTO2_RAW/Contralto/Disks/${name%.dsk300}-t300.zip" ;;
    disks/diablo/repaired/*) echo "$ALTO_FILES_RAW/disks/fixed/$name" ;;
    *)
      awk -v name="$name" '$2 == name { print $1 }' "$GITHUB_DISKS"
      echo "$ALTO_FILES_RAW/disks/good/${name/-alto-files/}"
      echo "$ALTO_FILES_RAW/disks/other/good/$name"
      echo "$ALTO_FILES_RAW/bitsavers/disk_images/$name.Z"
      echo "$ALTO_FILES_RAW/bitsavers/disk_images/lcm/${name%.dsk}.zip"
      ;;
  esac
}

unpack() {
  local url="$1" file="$2"
  case "$url" in
    *.Z) uncompress -c < "$file" ;;
    *.zip) unzip -p "$file" ;;
    *) cat "$file" ;;
  esac
}

fetch_file() {
  local path="$1"
  local target="$INSTALLED/$path"
  local url digest
  digest="$(pinned_digest "$path")"
  mkdir -p "$(dirname "$target")"
  for url in $(origins_of "$path"); do
    if download_verified "$url" "$DEMO_DOWNLOAD" true 2> /dev/null \
      && unpack "$url" "$DEMO_DOWNLOAD" > "$target.part" \
      && has_digest 256 "$digest" "$target.part"; then
      mv "$target.part" "$target"
      rm -f "$DEMO_DOWNLOAD"
      log "downloaded $path"
      return
    fi
    rm -f "$target.part" "$DEMO_DOWNLOAD" "$DEMO_DOWNLOAD.part"
  done
  return 1
}

fetch_files() {
  local demo="$1"
  local path
  while read -r path; do
    if ! fetch_file "$path"; then
      log "could not get $path: run ./fetch-resources.sh $demo again" >&2
      return 1
    fi
  done
}

fetch_demo() {
  local demo="$1"
  local file missing reasons
  file="$(file_of_demo "$demo")"
  if [ -z "$file" ]; then
    log "there is no demo $demo: ./fetch-resources.sh list shows them all" >&2
    return 1
  fi
  missing="$(files_of_demo "$file" | missing_files)"
  if [ -n "$missing" ]; then
    reasons="$(reasons_not_alone <<< "$missing")"
    if [ -n "$reasons" ]; then
      log "$demo cannot be fetched alone" >&2
      log_lines <<< "$reasons" >&2
      log "run ./fetch-resources.sh, which gets every demo: $SIZE_OF_EVERYTHING" >&2
      return 1
    fi
    fetch_files "$demo" <<< "$missing" || return 1
  fi
  log "$demo is ready: build and serve the web page with ./build-wasm.sh and ./serve-wasm.sh, or build the iOS app"
}

title_of_demo() {
  local file="$1"
  local title
  title="$(valuesOf name "$file" | sed -n 1p)"
  echo "${title% ($(basename "$file" .json))}"
}

scripts_of_demo() {
  local path
  packPaths "$1" | LC_ALL=C sort -u | while read -r path; do
    if is_made_on_an_alto "$path"; then
      script_that_makes "$path"
    fi
  done
}

packs_not_alone() {
  local path
  packPaths <(cat "$@") | LC_ALL=C sort -u | while read -r path; do
    if [ -n "$(why_not_alone "$path")" ]; then
      echo "$path"
    fi
  done
}

is_fetched_alone() {
  local file="$1" not_alone="$2"
  [ -z "$(packPaths "$file" | grep -xF "$not_alone")" ]
}

list_demo() {
  printf '  %-25s %s\n' "$(basename "$1" .json)" "$2"
}

list_demos_alone() {
  local not_alone="$1" file
  shift
  for file in "$@"; do
    if is_fetched_alone "$file" "$not_alone"; then
      list_demo "$file" "$(title_of_demo "$file")"
    fi
  done
}

list_other_demos() {
  local not_alone="$1" file script
  shift
  for file in "$@"; do
    if ! is_fetched_alone "$file" "$not_alone"; then
      script="$(scripts_of_demo "$file")"
      list_demo "$file" "$(title_of_demo "$file")${script:+ (and then $script)}"
    fi
  done
}

list_demos() {
  local not_alone
  not_alone="$(packs_not_alone "$RESOURCES"/runs/*.json "$RESOURCES"/rooms/*.json)"
  echo "Runs, of one Alto, that ./fetch-resources.sh <name> gets alone:"
  list_demos_alone "$not_alone" "$RESOURCES"/runs/*.json
  echo
  echo "Rooms, of several Altos, that ./fetch-resources.sh <name> gets alone:"
  list_demos_alone "$not_alone" "$RESOURCES"/rooms/*.json
  echo
  echo "Demos that come with all the others, with ./fetch-resources.sh, $SIZE_OF_EVERYTHING:"
  list_other_demos "$not_alone" "$RESOURCES"/runs/*.json "$RESOURCES"/rooms/*.json
}

if [ "$1" = list ]; then
  list_demos
else
  fetch_demo "$1"
fi
