#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"

trap 'rm -rf "${FAKES}"' EXIT

RESOURCES="${FAKES}/resources"
mkdir -p "${RESOURCES}/screenshots" "${FAKES}/empty"
touch "${RESOURCES}/screenshots/xmsmall.png" "${RESOURCES}/screenshots/games.png" "${RESOURCES}/screenshots/notes.txt"

assertEquals '["screenshots/games.png","screenshots/xmsmall.png"]' "$("${ROOT}/tools/list-screenshots.sh" "${RESOURCES}")" \
   "list-screenshots.sh lists the PNGs of resources/screenshots/ as a JSON array, sorted, as the runs name them: relative to resources/"
assertEquals '[]' "$("${ROOT}/tools/list-screenshots.sh" "${FAKES}/empty")" \
   "list-screenshots.sh lists no screenshot when resources/ has no screenshots/"

[ "${FAILURES}" -eq 0 ]
