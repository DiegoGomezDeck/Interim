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

emCommands() {
   grep '^em++ ' "${FAKES}/plan" || true
}

compiledSources() {
   grep -o -E -e ' -c [^ ]+' "${FAKES}/plan" || true
}

countMatching() {
   local pattern="$1"
   grep -c -E -e "${pattern}" || true
}

assertPlanned() {
   local pattern="$1" test="$2"
   assertEquals "${pattern}" "$(linkCommands | grep -o -e "${pattern}" | head -1)" "${test}"
}

planMake MODE=release tests
assertPlanned "-o ${BUILD}/test/InterimEmscriptenUnitTests.js" \
   "tests links the host's doctest suite as a browser test program, for the browser tests"
assertEquals "" "$(compiledSources | sort | uniq -d)" \
   "tests compiles each source once: the doctest suite links the library that the page links"
assertEquals "" "$(grep -w node "${FAKES}/plan" || true)" \
   "tests runs no node"
assertEquals "0" "$(emCommands | grep -v -E -e '(^| )-fwasm-exceptions( |$)' | wc -l | tr -d ' ')" \
   "tests compiles and links the page, the browser test programs and the doctest suite with -fwasm-exceptions"
assertEquals "0" "$(emCommands | countMatching '(^| )-fexceptions( |$)')" \
   "tests never compiles or links with -fexceptions, Emscripten's exceptions in JavaScript"
assertEquals "-sMIN_CHROME_VERSION=95 -sMIN_FIREFOX_VERSION=100 -sMIN_SAFARI_VERSION=150200" \
   "$(linkCommands | grep -o -E -e '-sMIN_[A-Z]+_VERSION=[0-9]+' | sort -u | tr '\n' ' ' | sed 's/ $//')" \
   "tests links for Safari 15.2, Chrome 95 and Firefox 100, the first with WebAssembly exception handling"

planMake MODE=release app
assertEquals "cp InterimAppEmscripten/html/runs/xmsmall.json ${BUILD}/app/runs/xmsmall.json" "$(grep -e '^cp .*runs/xmsmall.json' "${FAKES}/plan")" \
   "app copies the page's folders too, as its runs/"
assertEquals "../tools/list-runs.sh InterimAppEmscripten/html/runs > ${BUILD}/app/runs/index.json" "$(grep -e 'list-runs.sh .*runs/index.json' "${FAKES}/plan")" \
   "app lists the page's run files in runs/index.json, for the launcher, with tools/list-runs.sh"
assertEquals "cp InterimAppEmscripten/html/rooms/music-xmsmall.json ${BUILD}/app/rooms/music-xmsmall.json" "$(grep -e '^cp .*rooms/music-xmsmall.json' "${FAKES}/plan")" \
   "app copies the page's room files, as its rooms/"
assertEquals "../tools/list-runs.sh InterimAppEmscripten/html/rooms > ${BUILD}/app/rooms/index.json" "$(grep -e 'list-runs.sh .*rooms/index.json' "${FAKES}/plan")" \
   "app lists the page's room files in rooms/index.json, for the launcher, with tools/list-runs.sh, which lists the .json files of a folder"

planMake MODE=release unit-test PLATFORM=native
assertEquals "${BUILD}/unit-native/InterimEmscriptenUnitTests" "$(linkCommands | tail -1)" \
   "unit-test PLATFORM=native builds the host's doctest suite with clang++ and runs it"
assertEquals "0" "$(countMatching 'wasm-exceptions' < "${FAKES}/plan")" \
   "unit-test PLATFORM=native keeps clang++'s native C++ exceptions"

planMake MODE=release unit-test
assertEquals "*** The wasm unit tests run in Chrome: ./test-wasm.sh (unit-test needs PLATFORM=native).  Stop.
exit 2" "$(grep -e '\*\*\*' -e '^exit' "${FAKES}/plan" | sed 's/^.*\*\*\*/***/')" \
   "unit-test without PLATFORM=native says the wasm unit tests run in Chrome, with ./test-wasm.sh"

[ "${FAILURES}" -eq 0 ]
