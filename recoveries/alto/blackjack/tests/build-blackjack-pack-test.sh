#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SANDBOX="$(mktemp -d)"
EXPECTED="196a012302bc7574b7b2be49f7b592a9a243ddc8c883e0ee2fa2005d770bcea7"

trap 'rm -rf "${SANDBOX}"' EXIT

"${ROOT}/build-blackjack-pack.sh" "${SANDBOX}/blackjack.dsk"
BUILT="$(shasum -a 256 "${SANDBOX}/blackjack.dsk" | cut -d ' ' -f 1)"
if [ "${BUILT}" != "${EXPECTED}" ]; then
   echo "FAILED: build-blackjack-pack builds a pack with sha256 ${BUILT}, not ${EXPECTED}"
   exit 1
fi
echo "ok: build-blackjack-pack downloads what it needs and builds the same pack every time"
