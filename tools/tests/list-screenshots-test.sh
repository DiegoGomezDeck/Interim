#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"

trap 'rm -rf "${FAKES}"' EXIT

RESTRICTED="${FAKES}/restricted"
mkdir -p "${RESTRICTED}/screenshots" "${FAKES}/empty"
touch "${RESTRICTED}/screenshots/xmsmall.png" "${RESTRICTED}/screenshots/games.png" "${RESTRICTED}/screenshots/notes.txt"

assertEquals '["screenshots/games.png","screenshots/xmsmall.png"]' "$("${ROOT}/tools/list-screenshots.sh" "${RESTRICTED}")" \
   "list-screenshots.sh lists the PNGs of restricted/screenshots/ as a JSON array, sorted, as the runs name them: relative to restricted/"
assertEquals '[]' "$("${ROOT}/tools/list-screenshots.sh" "${FAKES}/empty")" \
   "list-screenshots.sh lists no screenshot when restricted/ has no screenshots/"

[ "${FAILURES}" -eq 0 ]
