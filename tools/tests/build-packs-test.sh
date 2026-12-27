#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"

trap 'rm -rf "${SANDBOX}"' EXIT

packBuilders() {
   grep -hoE '^build[A-Za-z]+Pack$' "${ROOT}"/build-*-pack.sh
}

buildPacksWhere() {
   local failing="$1"
   (
      source "${ROOT}/tools/tasks.sh"
      for builder in $(packBuilders); do
         eval "${builder}() { echo ${builder}; [ ${builder} != '${failing}' ]; }"
      done
      buildPacks
   ) > "${SANDBOX}/output" 2>&1 && echo built || echo failed
}

assertEquals "built" "$(buildPacksWhere none)" "buildPacks builds every pack"
assertEquals "$(packBuilders | sort)" "$(grep '^build' "${SANDBOX}/output" | sort)" \
   "buildPacks builds the packs of all the build-*-pack.sh scripts, once each"
assertEquals "- Every pack is ready" "$(tail -n 1 "${SANDBOX}/output")" "buildPacks says at the end that every pack is ready"

assertEquals "failed" "$(buildPacksWhere buildTexPack)" "buildPacks fails when a pack does"
assertEquals "$(packBuilders | sort)" "$(grep '^build' "${SANDBOX}/output" | sort)" "buildPacks goes on with the other packs when one fails"
assertEquals "- These packs failed: tex. Run ./build-packs.sh again to make only those" "$(tail -n 1 "${SANDBOX}/output")" \
   "buildPacks names at the end the packs that failed"

assertEquals "buildPacks" "$(tail -n 1 "${ROOT}/build-packs.sh" 2> /dev/null)" "build-packs.sh builds the packs"

[ "${FAILURES}" -eq 0 ]
