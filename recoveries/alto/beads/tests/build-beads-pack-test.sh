#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SANDBOX="$(mktemp -d)"
EXPECTED="ad114d4040b9805dfd73e330b7e556758396fe34a62d4ba40db1241b49ceef4a"

trap 'rm -rf "${SANDBOX}"' EXIT

"${ROOT}/build-beads-pack.sh" "${SANDBOX}/beads.dsk44"
BUILT="$(shasum -a 256 "${SANDBOX}/beads.dsk44" | cut -d ' ' -f 1)"
if [ "${BUILT}" != "${EXPECTED}" ]; then
   echo "FAILED: build-beads-pack builds a pack with sha256 ${BUILT}, not ${EXPECTED}"
   exit 1
fi
echo "ok: build-beads-pack downloads what it needs and builds the same pack every time"
