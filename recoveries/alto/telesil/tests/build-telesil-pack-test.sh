#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SANDBOX="$(mktemp -d)"
EXPECTED="52da88260de41cab00aa52bda45e25b0a99daec3d9869a232dfdc94c69be5072"

trap 'rm -rf "${SANDBOX}"' EXIT

"${ROOT}/build-telesil-pack.sh" "${SANDBOX}/telesil.dsk44"
BUILT="$(shasum -a 256 "${SANDBOX}/telesil.dsk44" | cut -d ' ' -f 1)"
if [ "${BUILT}" != "${EXPECTED}" ]; then
   echo "FAILED: build-telesil-pack builds a pack with sha256 ${BUILT}, not ${EXPECTED}"
   exit 1
fi
echo "ok: build-telesil-pack downloads what it needs and builds the same pack every time"
