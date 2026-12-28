#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SANDBOX="$(mktemp -d)"
EXPECTED="44ef4a7f38178edd7a3400a448b96756dc3206003861225c29ad8127d884abfa"

trap 'rm -rf "${SANDBOX}"' EXIT

"${ROOT}/build-mockingbird-pack.sh" "${SANDBOX}/mockingbird.dsk44"
BUILT="$(shasum -a 256 "${SANDBOX}/mockingbird.dsk44" | cut -d ' ' -f 1)"
if [ "${BUILT}" != "${EXPECTED}" ]; then
   echo "FAILED: build-mockingbird-pack builds a pack with sha256 ${BUILT}, not ${EXPECTED}"
   exit 1
fi
echo "ok: build-mockingbird-pack downloads what it needs and builds the same pack every time"
