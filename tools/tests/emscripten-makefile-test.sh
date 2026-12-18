#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
BUILD="${FAKES}/build"
FAILURES=0

trap 'rm -rf "${FAKES}"' EXIT

planMake() {
   make -n -B -s -C "${ROOT}/Emscripten" BUILD_DIR="${BUILD}" "$@" > "${FAKES}/plan" 2>&1 || echo "exit $?" >> "${FAKES}/plan"
}

linkCommands() {
   grep -v -e ' -c ' -e '^mkdir ' -e '^cp ' -e '^echo ' "${FAKES}/plan" | sed 's/ *$//' || true
}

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

assertPlanned() {
   local pattern="$1" test="$2"
   assertEquals "${pattern}" "$(linkCommands | grep -o -e "${pattern}" | head -1)" "${test}"
}

planMake MODE=release tests
assertPlanned "-o ${BUILD}/test/AltoAlanEmscriptenUnitTests.js" \
   "tests links the host's doctest suite as a browser test program, for run-tests.js"
assertEquals "" "$(grep -w node "${FAKES}/plan" || true)" \
   "tests runs no node"
assertEquals "-sMIN_CHROME_VERSION=95 -sMIN_FIREFOX_VERSION=100 -sMIN_SAFARI_VERSION=150200" \
   "$(linkCommands | grep -o -E -e '-sMIN_[A-Z]+_VERSION=[0-9]+' | sort -u | tr '\n' ' ' | sed 's/ $//')" \
   "tests links for Safari 15.2, Chrome 95 and Firefox 100, the first with WebAssembly exception handling"

planMake MODE=release unit-test PLATFORM=native
assertEquals "${BUILD}/unit-native/AltoAlanEmscriptenUnitTests" "$(linkCommands | tail -1)" \
   "unit-test PLATFORM=native builds the host's doctest suite with clang++ and runs it"

planMake MODE=release unit-test
assertEquals "*** The wasm unit tests run in Chrome: ./test-wasm.sh (unit-test needs PLATFORM=native).  Stop.
exit 2" "$(grep -e '\*\*\*' -e '^exit' "${FAKES}/plan" | sed 's/^.*\*\*\*/***/')" \
   "unit-test without PLATFORM=native says the wasm unit tests run in Chrome, with ./test-wasm.sh"

[ "${FAILURES}" -eq 0 ]
