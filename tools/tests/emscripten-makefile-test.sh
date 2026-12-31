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
   grep "$@" -e ' -pthread ' "${FAKES}/plan" | grep -o -E -e ' -c [^ ]+' || true
}

sourcesOfTheFirstBuildOnly() {
   diff <(compiledSources -v | grep -v -e 'cpp/InterimTests/' -e ' test/' | sort) <(compiledSources | sort) || true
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
assertEquals "" "$(compiledSources -v | sort | uniq -d)" \
   "tests compiles each source once: the doctest suite links the library that the page links"
assertPlanned "-o ${BUILD}/app/InterimAppEmscriptenThreads.js" \
   "tests links the page a second time, for the Altos of a room's cable to run each on a thread"
assertEquals "" "$(sourcesOfTheFirstBuildOnly)" \
   "tests compiles every source of the page a second time with -pthread, and no test"
assertEquals "1" "$(linkCommands | grep -e 'InterimAppEmscriptenThreads.js' | countMatching ' -pthread ')" \
   "tests links the page with threads with -pthread"
assertEquals "0" "$(linkCommands | grep -v -e 'InterimAppEmscriptenThreads.js' | countMatching ' -pthread ')" \
   "tests links no other program with -pthread: a browser runs it only in a page isolated from other origins"
assertEquals "0" "$(emCommands | grep -e ' -c [^ ]*cpp/Interim[A-Z]*[a-z]*/' | grep -v -e ' -c [^ ]*cpp/InterimTests/' | countMatching 'InterimTests')" \
   "tests compiles the library that the page links with no folder of the tests to include from"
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
assertEquals "cp ../resources/rooms/two-stations.json ${BUILD}/app/rooms/two-stations.json" "$(grep -e '^cp .*rooms/two-stations.json' "${FAKES}/plan")" \
   "app copies the room files of resources/rooms/, as the page's rooms/"
assertEquals "../tools/list-runs.sh ../resources/rooms > ${BUILD}/app/rooms/index.json" "$(grep -e 'list-runs.sh .*rooms/index.json' "${FAKES}/plan")" \
   "app lists the room files in rooms/index.json, for the launcher, with tools/list-runs.sh, which lists the .json files of a folder"

assertEquals "cp ../resources/help/rooms/two-stations.html ${BUILD}/app/help/rooms/two-stations.html" "$(grep -e '^cp .*help/rooms/two-stations.html' "${FAKES}/plan")" \
   "app copies the help texts of resources/help/, as the page's help/"
assertEquals "cp ../resources/help/encyclopedia/pictures/720.png ${BUILD}/app/encyclopedia/pictures/720.png cp ../resources/help/encyclopedia/pictures/thesis-44.jpg ${BUILD}/app/encyclopedia/pictures/thesis-44.jpg " "$(grep -e '^cp .*pictures/\(720\|thesis-44\)' "${FAKES}/plan" | LC_ALL=C sort | tr '\n' ' ')" \
   "app copies the pictures of the Encyclopedia, as the page's encyclopedia/pictures/"
assertEquals "cp ../resources/screenshots/games.png ${BUILD}/app/screenshots/games.png" "$(grep -e '^cp .*screenshots/games.png' "${FAKES}/plan")" \
   "app copies the screenshots of resources/screenshots/, as the page's screenshots/"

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

makePictures() {
   make -s -C "${ROOT}/Emscripten" MODE=release BUILD_DIR="${BUILD}" RESOURCES_DIR="${FAKES}/resources" pictures
}

picturesOfThePage() {
   (cd "${BUILD}/app" && echo $(ls screenshots backgrounds) && cat screenshots.json)
}

mkdir -p "${FAKES}/resources/screenshots" "${FAKES}/resources/backgrounds"
touch "${FAKES}/resources/screenshots/games.png" "${FAKES}/resources/screenshots/gone.png" "${FAKES}/resources/backgrounds/balloons.png" "${FAKES}/resources/backgrounds/byte.jpg" "${FAKES}/resources/backgrounds/gone.jpg"
makePictures
rm "${FAKES}/resources/screenshots/gone.png" "${FAKES}/resources/backgrounds/gone.jpg"
makePictures
assertEquals 'backgrounds: balloons.png byte.jpg screenshots: games.png
["screenshots/games.png"]' "$(picturesOfThePage)" \
   "app deletes the screenshots and background images of a previous build that no longer exist, and lists the screenshots again"

makeROMs() {
   make -s -C "${ROOT}/Emscripten" MODE=release BUILD_DIR="${BUILD}" RESOURCES_DIR="${FAKES}/resources" roms
}

mkdir -p "${FAKES}/resources/roms/sieve" "${FAKES}/resources/roms/gone"
touch "${FAKES}/resources/roms/sieve/U55" "${FAKES}/resources/roms/sieve/ACSOURCE.OLD" "${FAKES}/resources/roms/sieve/gone" "${FAKES}/resources/roms/gone/U55"
makeROMs || true
rm -r "${FAKES}/resources/roms/sieve/gone" "${FAKES}/resources/roms/gone"
makeROMs || true
assertEquals "roms/sieve/ACSOURCE.OLD roms/sieve/U55" "$(cd "${BUILD}/app" && find roms -type f 2> /dev/null | LC_ALL=C sort | tr '\n' ' ' | sed 's/ $//')" \
   "app copies the ROM images of resources/roms/, as the page's roms/, and deletes those of a previous build that no longer exist"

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
