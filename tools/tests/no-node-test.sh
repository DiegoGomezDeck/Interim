#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAILURES=0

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

scriptsMakefilesAndImagesNaming() {
   find "${ROOT}" \( -path "${ROOT}/.git" -o -path "${ROOT}/build" -o -path "${ROOT}/resources" -o -path "${ROOT}/tools/tests" \) -prune \
      -o -type f \( -name '*.sh' -o -name 'Makefile' -o -name '*.mk' -o -name 'Dockerfile' \) -exec grep -n -w "$@" {} + || true
}

assertEquals "" "$(scriptsMakefilesAndImagesNaming -e node -e nodejs -e npm -e npx -e playwright -e playwright-core)" \
   "no script, Makefile or Dockerfile of the repository runs node, npm or Playwright"

assertEquals "" "$(find "${ROOT}/Emscripten/test" -name '*.js' | sed "s|${ROOT}/||")" \
   "the browser tests keep no JavaScript runner: every check, and the unit tests of its runner, is C++"

[ "${FAILURES}" -eq 0 ]
