#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SANDBOX="$(mktemp -d)"
EXPECTED="2544c912366acf6fea451b5af94d18cfcfc035ac5168e2645a38737815dcc27f"

trap 'rm -rf "${SANDBOX}"' EXIT

"${ROOT}/build-bounce-pack.sh" "${SANDBOX}/bounce.dsk"
BUILT="$(shasum -a 256 "${SANDBOX}/bounce.dsk" | cut -d ' ' -f 1)"
if [ "${BUILT}" != "${EXPECTED}" ]; then
   echo "FAILED: build-bounce-pack builds a pack with sha256 ${BUILT}, not ${EXPECTED}"
   exit 1
fi
echo "ok: build-bounce-pack downloads what it needs and builds the same pack every time"
