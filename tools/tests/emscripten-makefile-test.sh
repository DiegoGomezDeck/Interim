#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
BUILD="${FAKES}/build"

trap 'rm -rf "${FAKES}"' EXIT

planMake() {
   make -n -B -s -C "${ROOT}/Emscripten" BUILD_DIR="${BUILD}" "$@" > "${FAKES}/plan" 2>&1 || echo "exit $?" >> "${FAKES}/plan"
}

linkCommands() {
   grep -v -e ' -c ' -e '^mkdir ' -e '^cp ' -e '^echo ' "${FAKES}/plan" | sed 's/ *$//' || true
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
assertEquals "0" "$(emCommands | grep -e ' -c [^ ]*cpp/Interim[A-Z]*[a-z]*/' | grep -v -e ' -c [^ ]*cpp/InterimTests/' | countMatching 'InterimTests')" \
   "tests compiles the library that the page links with no folder of the tests to include from"
assertEquals "" "$(grep -w node "${FAKES}/plan" || true)" \
   "tests runs no node"
assertEquals "0" "$(emCommands | grep -v -E -e '(^| )-fwasm-exceptions( |$)' | wc -l | tr -d ' ')" \
   "tests compiles and links the page, the browser test programs and the doctest suite with -fwasm-exceptions"
assertEquals "0" "$(emCommands | countMatching '(^| )-fexceptions( |$)')" \
   "tests never compiles or links with -fexceptions, Emscripten's exceptions in JavaScript"
assertEquals "-sMIN_CHROME_VERSION=95 -sMIN_FIREFOX_VERSION=100 -sMIN_SAFARI_VERSION=150200" \
   "$(linkCommands | grep -o -E -e '-sMIN_[A-Z]+_VERSION=[0-9]+' | sort -u | tr '\n' ' ' | sed 's/ $//')" \
   "tests links for Safari 15.2, Chrome 95 and Firefox 100, the first with WebAssembly exception handling"
assertEquals "0" "$(emCommands | grep -v -E -e '(^| )-flto( |$)' | wc -l | tr -d ' ')" \
   "release compiles and links the page, the browser test programs and the doctest suite with link-time optimization"

planMake MODE=debug tests
assertEquals "0" "$(emCommands | countMatching '(^| )-flto( |$)')" \
   "debug never compiles or links with link-time optimization"

make -n -B -s -C "${ROOT}/Emscripten" WASM_BUILD="${BUILD}" MODE=release app > "${FAKES}/plan" 2>&1
assertPlanned "-o ${BUILD}/release/app/InterimAppEmscripten.js" \
   "app links the page in the folder of its mode in WASM_BUILD"

planMake MODE=release app
assertEquals "cp ../resources/runs/xmsmall.json ${BUILD}/app/runs/xmsmall.json" "$(grep -e '^cp .*runs/xmsmall.json' "${FAKES}/plan")" \
   "app copies the run files of resources/runs/, as the page's runs/"
assertEquals "../tools/list-runs.sh ../resources/runs > ${BUILD}/app/runs/index.json" "$(grep -e 'list-runs.sh .*runs/index.json' "${FAKES}/plan")" \
   "app lists the run files in runs/index.json, for the launcher, with tools/list-runs.sh"
assertEquals "cp ../resources/rooms/music-xmsmall.json ${BUILD}/app/rooms/music-xmsmall.json" "$(grep -e '^cp .*rooms/music-xmsmall.json' "${FAKES}/plan")" \
   "app copies the room files of resources/rooms/, as the page's rooms/"
assertEquals "../tools/list-runs.sh ../resources/rooms > ${BUILD}/app/rooms/index.json" "$(grep -e 'list-runs.sh .*rooms/index.json' "${FAKES}/plan")" \
   "app lists the room files in rooms/index.json, for the launcher, with tools/list-runs.sh, which lists the .json files of a folder"

assertEquals "cp ../resources/help/rooms/music-xmsmall.html ${BUILD}/app/help/rooms/music-xmsmall.html" "$(grep -e '^cp .*help/rooms/music-xmsmall.html' "${FAKES}/plan")" \
   "app copies the help texts of resources/help/, as the page's help/"

makeRunAndRoomLists() {
   make -s -C "${ROOT}/Emscripten" MODE=release BUILD_DIR="${BUILD}" RUNS_DIR="${FAKES}/runs" ROOMS_DIR="${FAKES}/rooms" \
      "${BUILD}/app/runs/index.json" "${BUILD}/app/rooms/index.json"
}

mkdir -p "${FAKES}/runs" "${FAKES}/rooms" "${BUILD}/app/runs" "${BUILD}/app/rooms"
touch "${FAKES}/runs/games.json" "${FAKES}/runs/gone.json" "${FAKES}/rooms/two.json" "${FAKES}/rooms/gone.json"
makeRunAndRoomLists
cp "${FAKES}"/runs/*.json "${BUILD}/app/runs/"
cp "${FAKES}"/rooms/*.json "${BUILD}/app/rooms/"
rm "${FAKES}/runs/gone.json" "${FAKES}/rooms/gone.json"
makeRunAndRoomLists
assertEquals "games.json index.json two.json index.json" "$(cd "${BUILD}/app" && echo $(ls runs) $(ls -r rooms))" \
   "app deletes the runs and rooms of a previous build that no longer exist, and keeps the others"
assertEquals '["games.json"] ["two.json"]' "$(cat "${BUILD}/app/runs/index.json") $(cat "${BUILD}/app/rooms/index.json")" \
   "app lists the runs and rooms again once one no longer exists"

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
