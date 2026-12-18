#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
FAILURES=0

trap 'rm -rf "${FAKES}"' EXIT

assertEquals() {
   local expected="$1" actual="$2" test="$3"
   if [ "${actual}" == "${expected}" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   expected: ${expected}"
      echo "   actual:   ${actual}"
      FAILURES=$((FAILURES + 1))
   fi
}

RESTRICTED="${FAKES}/restricted"
mkdir -p "${RESTRICTED}/screenshots" "${FAKES}/empty"
touch "${RESTRICTED}/screenshots/xmsmall.png" "${RESTRICTED}/screenshots/games.png" "${RESTRICTED}/screenshots/notes.txt"

assertEquals '["screenshots/games.png","screenshots/xmsmall.png"]' "$("${ROOT}/tools/list-screenshots.sh" "${RESTRICTED}")" \
   "list-screenshots.sh lists the PNGs of restricted/screenshots/ as a JSON array, sorted, as the runs name them: relative to restricted/"
assertEquals '[]' "$("${ROOT}/tools/list-screenshots.sh" "${FAKES}/empty")" \
   "list-screenshots.sh lists no screenshot when restricted/ has no screenshots/"

[ "${FAILURES}" -eq 0 ]
