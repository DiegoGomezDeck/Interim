#!/usr/bin/env bash
# Usage: ./build-scavenger-packs.sh [folder]

set -euo pipefail

readonly ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
readonly FOLDER="${1:-.}"
readonly WORK="$(mktemp -d)"
readonly ALTO_FILES_COMMIT="04de73a891b9ff0d2f9b8d4824d3349e50c86ca5"
readonly FOUND_PACK_URL="https://raw.githubusercontent.com/hsnaves/alto_files/$ALTO_FILES_COMMIT/disks/bad/mazeWar.dsk"
readonly FOUND_PACK_SHA256="75fc825eb61ca724745563602d16c6be36672bb23a08a4165fb8d7c4f310a578"
readonly EXECUTIVE_URL="https://xeroxalto.computerhistory.org/_cd8_/alto/executive.run!12"
readonly EXECUTIVE_SHA256="44a9935c72e84927af37961a93fb6545c5c682d99b5defe1ee0ba09c85338265"
readonly DAMAGED_PACK_SHA256="359b4a7fd2ea115896963b52bc8a9c65131517c2f47575990236b4d2d9acf2a3"
readonly EXECUTIVE_SECTOR="85"
readonly FIRST_WORD_IN_EXECUTIVE="10752"
readonly WRONG_WORDS="19"

trap 'rm -rf "$WORK"' EXIT

download() {
  curl -f -s -S -L --retry 3 -o "$2" "$1"
}

verify() {
  if [ "$(shasum -a 256 "$1" | cut -d ' ' -f 1)" != "$2" ]; then
    echo "$1 does not have the expected sha256 $2" >&2
    return 1
  fi
}

download "$FOUND_PACK_URL" "$WORK/found.dsk"
verify "$WORK/found.dsk" "$FOUND_PACK_SHA256"
download "$EXECUTIVE_URL" "$WORK/executive.run"
verify "$WORK/executive.run" "$EXECUTIVE_SHA256"
"$ROOT/../stanford-disk/repair-pack-sector" "$WORK/found.dsk" "$WORK/damaged.dsk" "$EXECUTIVE_SECTOR" \
  "$WORK/executive.run" "$FIRST_WORD_IN_EXECUTIVE" "$WRONG_WORDS"
verify "$WORK/damaged.dsk" "$DAMAGED_PACK_SHA256"
"$ROOT/../boot-files/build-boot-files-pack.sh" "$FOLDER/alto-boots.dsk44"
cp "$WORK/damaged.dsk" "$FOLDER/damaged.dsk"
echo "built $FOLDER/damaged.dsk"
