#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
RECORDED_COMMANDS="${FAKES}/commands"
FAILURES=0

trap 'rm -rf "${FAKES}"' EXIT

installRecordingCommand() {
   local name="$1"
   mkdir -p "${FAKES}/bin"
   cat > "${FAKES}/bin/${name}" <<SCRIPT
#!/bin/bash
echo "${name} \$*" >> "${RECORDED_COMMANDS}"
SCRIPT
   chmod +x "${FAKES}/bin/${name}"
}

runTask() {
   rm -f "${RECORDED_COMMANDS}"
   touch "${RECORDED_COMMANDS}"
   (
      export PATH="${FAKES}/bin:/usr/bin:/bin"
      source "${TESTS_HOME}/../tasks.sh"
      "$@"
   ) > "${FAKES}/output" 2>&1 || echo "exit $?" >> "${RECORDED_COMMANDS}"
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

assertRecorded() {
   assertEquals "$1" "$(cat "${RECORDED_COMMANDS}")" "$2"
}

assertRecordedLine() {
   assertEquals "$2" "$(sed -n "$1p" "${RECORDED_COMMANDS}")" "$3"
}

assertRecordedLineStartsWith() {
   local line
   line="$(sed -n "$1p" "${RECORDED_COMMANDS}")"
   assertEquals "$2" "${line:0:${#2}}" "$3"
}

assertRecordedLineContains() {
   local line
   line="$(sed -n "$1p" "${RECORDED_COMMANDS}")"
   if [[ "${line}" == *"$2"* ]]; then
      assertEquals "$2" "$2" "$3"
   else
      assertEquals "... $2 ..." "${line}" "$3"
   fi
}

assertOutput() {
   assertEquals "$1" "$(cat "${FAKES}/output")" "$2"
}

installRecordingCommand docker

CONTAINER_RUNTIME=docker runTask buildWasm MODE=release
assertRecorded "docker run --rm -v ${ROOT}:/src -v emsdk-cache-6.0.12:/emsdk/upstream/emscripten/cache -u $(id -u):$(id -g) -w /src/Emscripten emscripten/emsdk:6.0.12 make -j$(getconf _NPROCESSORS_ONLN) FILE_PREFIX_MAP=/src=${ROOT} MODE=release" \
   "buildWasm with a CONTAINER_RUNTIME runs make in the emsdk 6.0.12 image, the repository at /src"

CONTAINER_RUNTIME=docker runTask testWasm
assertRecordedLine 1 "docker run --rm -v ${ROOT}:/src -v emsdk-cache-6.0.12:/emsdk/upstream/emscripten/cache -u $(id -u):$(id -g) -w /src/Emscripten emscripten/emsdk:6.0.12 make -j$(getconf _NPROCESSORS_ONLN) FILE_PREFIX_MAP=/src=${ROOT} MODE=release tests" \
   "testWasm builds the browser tests, the unit tests among them, release by default, in the emsdk image"
assertRecordedLineStartsWith 2 "docker run --rm -v ${ROOT}:/src:ro -v ${ROOT}/build:/src/build -v playwright-core-1.56.1:/dependencies -w /src/Emscripten mcr.microsoft.com/playwright:v1.56.1-noble bash -c " \
   "testWasm then runs the browser tests in the Playwright 1.56.1 image, the repository read-only and build/ writable for the screenshots"
assertRecordedLineContains 2 "NODE_PATH=/dependencies/node_modules node test/run-tests.js ../build/InterimEmscripten/release" \
   "testWasm runs run-tests.js on the build of its mode with the playwright-core of the volume"
assertRecordedLineContains 2 "node --test test/*Test.js && " \
   "testWasm first runs the unit tests of the browser test runner, in the Playwright image, so the host needs no node"

CONTAINER_RUNTIME=docker runTask testWasm debug
assertRecordedLineContains 1 "MODE=debug tests" "testWasm debug builds the debug mode"
assertRecordedLineContains 2 "node test/run-tests.js ../build/InterimEmscripten/debug" "testWasm debug tests the debug build"

installRecordingCommand make

CONTAINER_RUNTIME= runTask buildWasm MODE=release
assertRecorded "exit 1" \
   "buildWasm without a CONTAINER_RUNTIME nor an em++ on the PATH fails without running make"
assertOutput "- Set CONTAINER_RUNTIME (docker or podman) or activate an emsdk with em++ on the PATH" \
   "buildWasm without a toolchain says how to get one"

installRecordingCommand em++

CONTAINER_RUNTIME= runTask buildWasm MODE=debug tests
assertRecorded "make -C ${ROOT}/Emscripten -j$(getconf _NPROCESSORS_ONLN) MODE=debug tests" \
   "buildWasm without a CONTAINER_RUNTIME runs make with the em++ on the PATH"

installRecordingCommand node

CONTAINER_RUNTIME= runTask testWasm
assertRecorded "make -C ${ROOT}/Emscripten -j$(getconf _NPROCESSORS_ONLN) MODE=release tests
node --test ${ROOT}/Emscripten/test/ParallelChecksTest.js ${ROOT}/Emscripten/test/ReportTest.js
node ${ROOT}/Emscripten/test/run-tests.js ${ROOT}/build/InterimEmscripten/release" \
   "testWasm without a CONTAINER_RUNTIME builds with the local em++ and runs the browser test runner's unit tests and run-tests.js with the local node"

assertEquals "" "$(grep -lF "node --test \"\${ROOT}\"" "${ROOT}"/tools/tests/*-test.sh || true)" \
   "no tools test runs node, which the host need not have: the browser test runner's unit tests run with the browser tests"

installRecordingCommand python3

FAKE_BUILD="${FAKES}/build"
FAKE_RESOURCES="${FAKES}/resources"

WASM_BUILD="${FAKE_BUILD}" runTask serveWasm
assertRecorded "exit 1" "serveWasm without a built page fails without serving"
assertOutput "- No page in ${FAKE_BUILD}/release/app: run ./build-wasm.sh MODE=release first" \
   "serveWasm without a built page says how to build it"

mkdir -p "${FAKE_BUILD}/release/app" "${FAKE_BUILD}/debug/app" "${FAKE_RESOURCES}/restricted"

WASM_BUILD="${FAKE_BUILD}" INTERIM_RESOURCES="${FAKE_RESOURCES}" runTask serveWasm
assertRecorded "python3 -m http.server 8000 --bind 127.0.0.1 --directory ${FAKE_BUILD}/release/app" \
   "serveWasm serves the release page on 127.0.0.1:8000 with python3"
assertEquals "${FAKE_RESOURCES}/restricted" "$(readlink "${FAKE_BUILD}/release/app/restricted")" \
   "serveWasm links the page's restricted/ to the checkout's resources/restricted, never copied"
assertOutput "Interim: http://127.0.0.1:8000/" \
   "serveWasm prints the page's address, which boots xmsmall.dsk from the served resources with no parameters"

FAKE_DISKS="${FAKE_RESOURCES}/restricted/contralto2/Disks"
mkdir -p "${FAKE_DISKS}"
touch "${FAKE_DISKS}/xmsmall.dsk" "${FAKE_DISKS}/games.dsk"

WASM_BUILD="${FAKE_BUILD}" INTERIM_RESOURCES="${FAKE_RESOURCES}" runTask serveWasm
assertEquals "" "$(find "${FAKE_RESOURCES}" -name index.json)" \
   "serveWasm writes no index.json of packs into the served resources: the page offers no server packs, its run names them"

WASM_BUILD="${FAKE_BUILD}" INTERIM_RESOURCES="${FAKE_RESOURCES}" runTask serveWasm debug 9000
assertRecorded "python3 -m http.server 9000 --bind 127.0.0.1 --directory ${FAKE_BUILD}/debug/app" \
   "serveWasm debug 9000 serves the debug page on port 9000"

mkdir -p "${FAKE_RESOURCES}/restricted/screenshots"
touch "${FAKE_RESOURCES}/restricted/screenshots/games.png"

WASM_BUILD="${FAKE_BUILD}" INTERIM_RESOURCES="${FAKE_RESOURCES}" runTask serveWasm
assertEquals '["screenshots/games.png"]' "$(cat "${FAKE_BUILD}/release/app/screenshots.json" 2>&1)" \
   "serveWasm writes the page's screenshots.json, the screenshots saved in resources/restricted/screenshots/, so the launcher asks only for those"

FAKE_TRIDENT_PACKS="${FAKE_RESOURCES}/restricted/disks/trident"
mkdir -p "${FAKE_TRIDENT_PACKS}"
printf 'T-300 image' > "${FAKE_TRIDENT_PACKS}/spruce-server.dsk300"
printf 'T-80 image' > "${FAKE_TRIDENT_PACKS}/certified.dsk80"
WASM_BUILD="${FAKE_BUILD}" INTERIM_RESOURCES="${FAKE_RESOURCES}" runTask serveWasm
assertEquals "T-300 image" "$( (gzip -dc < "${FAKE_TRIDENT_PACKS}/spruce-server.dsk300.gz") 2> /dev/null || true)" \
   "serveWasm compresses each Trident pack of the served resources with gzip next to it, as the page fetches it"
assertEquals "T-80 image" "$( (gzip -dc < "${FAKE_TRIDENT_PACKS}/certified.dsk80.gz") 2> /dev/null || true)" \
   "serveWasm compresses the T-80 packs too"
printf 'T-300 image, written' > "${FAKE_TRIDENT_PACKS}/spruce-server.dsk300"
touch -t 203001010000 "${FAKE_TRIDENT_PACKS}/spruce-server.dsk300"
WASM_BUILD="${FAKE_BUILD}" INTERIM_RESOURCES="${FAKE_RESOURCES}" runTask serveWasm
assertEquals "T-300 image, written" "$( (gzip -dc < "${FAKE_TRIDENT_PACKS}/spruce-server.dsk300.gz") 2> /dev/null || true)" \
   "serveWasm compresses a Trident pack again once it is newer than its compressed copy"

[ "${FAILURES}" -eq 0 ]
