#!/usr/bin/env bash
# Usage: ./build-bounce-pack.sh [bounce.dsk]

set -euo pipefail

readonly ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$ROOT/../shared/diablo31.sh"
trap 'rm -rf "$WORK"' EXIT

readonly PACK="${1:-bounce.dsk}"
readonly PACK_SHA256="2544c912366acf6fea451b5af94d18cfcfc035ac5168e2645a38737815dcc27f"

copy_bcpl_pack "$WORK/pack"
insert_text "$WORK/pack" "$ROOT/listing/bounce.c" bounce.c
insert_downloads "$WORK/pack" "$ROOT/parc-files"
insert_text "$WORK/pack" "$ROOT/ours/procglue.c" procglue.c
insert_text "$WORK/pack" "$ROOT/compile-bounce.cm" compile-bounce.cm
deliver_pack "$WORK/pack" "$PACK_SHA256" "$PACK"
