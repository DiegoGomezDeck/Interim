#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"

trap 'rm -rf "${FAKES}"' EXIT

RESTRICTED="${FAKES}/restricted"
mkdir -p "${RESTRICTED}/snapshots" "${RESTRICTED}/disks" "${FAKES}/empty"
touch "${RESTRICTED}/snapshots/trek.snapshot" "${RESTRICTED}/snapshots/time-server.snapshot" "${RESTRICTED}/snapshots/notes.txt" "${RESTRICTED}/disks/other.snapshot"

assertEquals '["snapshots/time-server.snapshot","snapshots/trek.snapshot"]' "$("${ROOT}/tools/list-restricted.sh" "${RESTRICTED}" 'snapshots/*.snapshot')" \
   "list-restricted.sh lists the files of restricted/ of a pattern as a JSON array, sorted, as the runs and the rooms name them: relative to restricted/"
assertEquals '[]' "$("${ROOT}/tools/list-restricted.sh" "${FAKES}/empty" 'snapshots/*.snapshot')" \
   "list-restricted.sh lists no file when restricted/ has none of the pattern"

[ "${FAILURES}" -eq 0 ]
