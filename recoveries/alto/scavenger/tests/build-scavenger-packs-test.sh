#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SANDBOX="$(mktemp -d)"

trap 'rm -rf "${SANDBOX}"' EXIT

assert_sha256() {
   local built
   built="$(shasum -a 256 "${SANDBOX}/$1" | cut -d ' ' -f 1)"
   if [ "${built}" != "$2" ]; then
      echo "FAILED: build-scavenger-packs builds $1 with sha256 ${built}, not $2"
      exit 1
   fi
   echo "ok: build-scavenger-packs builds $1"
}

"${ROOT}/build-scavenger-packs.sh" "${SANDBOX}"
assert_sha256 alto-boots.dsk44 c84eb5a68aa191c20f78fa84300fb62c4d2b1d0da211fefecf144b634d9c22e7
assert_sha256 damaged.dsk 359b4a7fd2ea115896963b52bc8a9c65131517c2f47575990236b4d2d9acf2a3
