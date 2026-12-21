#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
FAILURES=0

trap 'rm -rf "${FAKES}"' EXIT

planMake() {
   make -n -B -s -C "${ROOT}/cpp/InterimTests" "$@" build > "${FAKES}/plan" 2>&1 || echo "exit $?" >> "${FAKES}/plan"
}

compileCommands() {
   grep -e ' -c ' "${FAKES}/plan" || true
}

linkCommand() {
   grep -e ' -o [^ ]*/InterimTests *$' "${FAKES}/plan" || true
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

planMake MODE=release
assertEquals "-flto" "$(linkCommand | grep -o -w -e '-flto' | head -1)" \
   "release links the unit tests with link-time optimization"
assertEquals "0" "$(compileCommands | grep -c -v -w -e '-flto' || true)" \
   "release compiles every source with link-time optimization"

planMake MODE=debug
assertEquals "" "$(grep -w -e '-flto' "${FAKES}/plan" || true)" \
   "debug neither compiles nor links with link-time optimization"

planMake PLATFORM=wasm
assertEquals "1" "$(grep -c -x -e 'exit 2' "${FAKES}/plan" || true)" \
   "make PLATFORM=wasm in cpp/InterimTests fails"
assertEquals "1" "$(grep -c -F -e './test-wasm.sh' "${FAKES}/plan" || true)" \
   "make PLATFORM=wasm in cpp/InterimTests points to ./test-wasm.sh, which runs the wasm unit tests in Chrome"
assertEquals "" "$(grep -n -w -e 'node' "${ROOT}/cpp/InterimTests/Makefile" "${ROOT}/cpp/InterimTests/README.md" "${ROOT}/Emscripten/Makefile" || true)" \
   "no target of cpp/InterimTests or of Emscripten runs the unit tests in node, and the README offers none"

[ "${FAILURES}" -eq 0 ]
