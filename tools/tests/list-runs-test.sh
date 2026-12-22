#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"

trap 'rm -rf "${FAKES}"' EXIT

RUNS="${FAKES}/runs"
mkdir -p "${RUNS}" "${FAKES}/empty"
touch "${RUNS}/xmsmall.json" "${RUNS}/st80-maststlk.json" "${RUNS}/games.json" "${RUNS}/index.json" "${RUNS}/README"

assertEquals '["games.json","st80-maststlk.json","xmsmall.json"]' "$("${ROOT}/tools/list-runs.sh" "${RUNS}")" \
   "list-runs.sh lists the run files of a folder as a JSON array, sorted, for the launcher: not its index.json nor other files"
assertEquals '[]' "$("${ROOT}/tools/list-runs.sh" "${FAKES}/empty")" \
   "list-runs.sh lists no run of a folder with none"

[ "${FAILURES}" -eq 0 ]
