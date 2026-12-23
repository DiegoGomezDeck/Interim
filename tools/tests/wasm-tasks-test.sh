#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
RECORDED_COMMANDS="${FAKES}/commands"

trap 'rm -rf "${FAKES}"' EXIT
unset INTERIM_CONCURRENT_CHECKS INTERIM_RESOURCES INTERIM_WARNINGS_STOP_THE_BUILD

installRecordingCommand() {
   local name="$1"
   mkdir -p "${FAKES}/bin"
   cat > "${FAKES}/bin/${name}" <<SCRIPT
#!/bin/bash
echo "${name} \$*" >> "${RECORDED_COMMANDS}"
[ "${name} \$*" != "\${FAILING_COMMAND:-}" ]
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

goingOnAfter() {
   "$@" || echo "went on after status $?"
}

installRecordingCommand docker

CONTAINER_RUNTIME=docker runTask buildWasm MODE=release
assertRecorded "docker run --rm -v ${ROOT}:/src -v emsdk-cache-6.0.12:/emsdk/upstream/emscripten/cache -u $(id -u):$(id -g) -w /src/Emscripten emscripten/emsdk:6.0.12 make -j$(getconf _NPROCESSORS_ONLN) FILE_PREFIX_MAP=/src=${ROOT} MODE=release" \
   "buildWasm with a CONTAINER_RUNTIME runs make in the emsdk 6.0.12 image, the repository at /src"

CONTAINER_RUNTIME=docker runTask testWasm
assertRecordedLine 1 "docker run --rm -v ${ROOT}:/src -v emsdk-cache-6.0.12:/emsdk/upstream/emscripten/cache -u $(id -u):$(id -g) -w /src/Emscripten emscripten/emsdk:6.0.12 make -j$(getconf _NPROCESSORS_ONLN) FILE_PREFIX_MAP=/src=${ROOT} MODE=release tests" \
   "testWasm builds the browser tests, the unit tests among them, release by default, in the emsdk image"
assertRecordedLine 2 "docker build -q -t interim-browser-tests -" \
   "testWasm builds the image of the browser tests, Chromium, chromedriver and WebKitGTK's driver with no node, from Emscripten/test/runner/Dockerfile"
assertRecordedLine 3 "docker run --rm -v ${ROOT}:/src:ro -v ${ROOT}/build:/src/build -e BROWSER_TESTS_BUILD=/src/build/InterimBrowserTests/container -w /src interim-browser-tests bash -c source tools/tasks.sh && runBrowserTests release" \
   "testWasm then builds and runs the native browser tests in that image, the repository read-only and build/ writable, in a build folder of their own"
assertEquals "3" "$(grep -c "" "${RECORDED_COMMANDS}")" \
   "testWasm runs every browser check in that image: no Playwright image, no node"

CONTAINER_RUNTIME=docker runTask testWasm debug
assertRecordedLineContains 1 "MODE=debug tests" "testWasm debug builds the debug mode"
assertRecordedLineContains 3 "runBrowserTests debug" "testWasm debug runs the native browser tests on the debug build"

INTERIM_CONCURRENT_CHECKS=6 CONTAINER_RUNTIME=docker runTask testWasm
assertRecordedLine 3 "docker run --rm -v ${ROOT}:/src:ro -v ${ROOT}/build:/src/build -e BROWSER_TESTS_BUILD=/src/build/InterimBrowserTests/container -e INTERIM_CONCURRENT_CHECKS=6 -w /src interim-browser-tests bash -c source tools/tasks.sh && runBrowserTests release" \
   "testWasm passes INTERIM_CONCURRENT_CHECKS, when it is set, to the browser tests in the container"

INTERIM_RESOURCES=/somewhere/resources CONTAINER_RUNTIME=docker runTask testWasm
assertRecordedLine 3 "docker run --rm -v ${ROOT}:/src:ro -v ${ROOT}/build:/src/build -e BROWSER_TESTS_BUILD=/src/build/InterimBrowserTests/container -v /somewhere/resources:/resources:ro -e INTERIM_RESOURCES=/resources -w /src interim-browser-tests bash -c source tools/tasks.sh && runBrowserTests release" \
   "testWasm gives the browser tests in the container the resources folder that INTERIM_RESOURCES names, when it is set, read-only"

INTERIM_WARNINGS_STOP_THE_BUILD=yes CONTAINER_RUNTIME=docker runTask testWasm
assertRecordedLineContains 1 " -e INTERIM_WARNINGS_STOP_THE_BUILD=yes " \
   "buildWasm passes INTERIM_WARNINGS_STOP_THE_BUILD, when it is set, to make in the container"
assertRecordedLineContains 3 " -e INTERIM_WARNINGS_STOP_THE_BUILD=yes " \
   "testWasm passes it to the build of the browser tests in the container too"

installRecordingCommand make

CONTAINER_RUNTIME= runTask buildWasm MODE=release
assertRecorded "exit 1" \
   "buildWasm without a CONTAINER_RUNTIME nor an em++ on the PATH fails without running make"
assertOutput "- Set CONTAINER_RUNTIME (docker or podman) or activate an emsdk with em++ on the PATH" \
   "buildWasm without a toolchain says how to get one"

CONTAINER_RUNTIME= runTask goingOnAfter buildWasm
assertEquals "went on after status 1" "$(tail -n 1 "${FAKES}/output")" \
   "buildWasm without a toolchain fails without ending the script that calls it"

installRecordingCommand em++

CONTAINER_RUNTIME= runTask buildWasm MODE=debug tests
assertRecorded "make -C ${ROOT}/Emscripten -j$(getconf _NPROCESSORS_ONLN) WASM_BUILD=${ROOT}/build/InterimEmscripten MODE=debug tests" \
   "buildWasm without a CONTAINER_RUNTIME runs make with the em++ on the PATH"

installRecordingCommand node

FAKE_RUNNER="${FAKES}/runner"
mkdir -p "${FAKE_RUNNER}"
cat > "${FAKE_RUNNER}/interim-browser-tests" <<SCRIPT
#!/bin/bash
echo "interim-browser-tests \$*" >> "${RECORDED_COMMANDS}"
echo "\${INTERIM_RESOURCES:-}" > "${FAKES}/resources-of-the-browser-tests"
SCRIPT
chmod +x "${FAKE_RUNNER}/interim-browser-tests"

CONTAINER_RUNTIME= BROWSER_TESTS_BUILD="${FAKE_RUNNER}" runTask testWasm
assertRecorded "make -C ${ROOT}/Emscripten -j$(getconf _NPROCESSORS_ONLN) WASM_BUILD=${ROOT}/build/InterimEmscripten MODE=release tests
make -C ${ROOT}/Emscripten/test/runner -j$(getconf _NPROCESSORS_ONLN) BUILD_DIR=${FAKE_RUNNER} all unit-test
interim-browser-tests ${ROOT}/build/InterimEmscripten/release" \
   "testWasm without a CONTAINER_RUNTIME builds with the local em++, builds the native browser tests and their unit tests with the local clang++ and runs them, every browser check among them, and runs no node"

WASM_BUILD=/somewhere/wasm CONTAINER_RUNTIME= BROWSER_TESTS_BUILD="${FAKE_RUNNER}" runTask testWasm
assertRecordedLineContains 1 "WASM_BUILD=/somewhere/wasm MODE=release tests" "testWasm builds in the folder that WASM_BUILD names, when it is set"
assertRecordedLine 3 "interim-browser-tests /somewhere/wasm/release" "testWasm tests the build of the folder that WASM_BUILD names, when it is set"

assertEquals "${ROOT}/resources" "$(cat "${FAKES}/resources-of-the-browser-tests")" \
   "testWasm tells the browser tests where the resources are, wherever the build is"

testWasmUnderOr() {
   local status=0
   testWasm "$@" || status=$?
   return "${status}"
}

FAILING_BUILD="make -C ${ROOT}/Emscripten -j$(getconf _NPROCESSORS_ONLN) WASM_BUILD=${ROOT}/build/InterimEmscripten MODE=release tests"
FAILING_COMMAND="${FAILING_BUILD}" CONTAINER_RUNTIME= BROWSER_TESTS_BUILD="${FAKE_RUNNER}" runTask testWasmUnderOr
assertRecorded "${FAILING_BUILD}
exit 1" \
   "testWasm fails and runs no browser test of an earlier build when the wasm build fails, also called where bash ignores set -e"

DEFAULT_RUNNER_BUILD="make -C ${ROOT}/Emscripten/test/runner -j$(getconf _NPROCESSORS_ONLN) BUILD_DIR=${ROOT}/build/InterimBrowserTests/$(uname -s)-$(uname -m) all unit-test"
FAILING_COMMAND="${DEFAULT_RUNNER_BUILD}" CONTAINER_RUNTIME= runTask runBrowserTests debug
assertRecordedLine 1 "${DEFAULT_RUNNER_BUILD}" \
   "runBrowserTests builds the native browser tests in build/InterimBrowserTests/<system>-<machine> by default, so the host's and a container's builds stay apart"

assertEquals "" "$(grep -lF "node --test \"\${ROOT}\"" "${ROOT}"/tools/tests/*-test.sh || true)" \
   "no tools test runs node, which the host need not have: the browser test runner's unit tests run with the browser tests"

installRecordingCommand python3

FAKE_BUILD="${FAKES}/build"
FAKE_RESOURCES="${FAKES}/resources"

WASM_BUILD="${FAKE_BUILD}" runTask serveWasm
assertRecorded "exit 1" "serveWasm without a built page fails without serving"
assertOutput "- No page in ${FAKE_BUILD}/release/app: run ./build-wasm.sh MODE=release first" \
   "serveWasm without a built page says how to build it"

WASM_BUILD="${FAKE_BUILD}" runTask goingOnAfter serveWasm
assertEquals "went on after status 1" "$(tail -n 1 "${FAKES}/output")" \
   "serveWasm without a built page fails without ending the script that calls it"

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

mkdir -p "${FAKE_RESOURCES}/restricted/snapshots"
touch "${FAKE_RESOURCES}/restricted/snapshots/time-server.snapshot"

WASM_BUILD="${FAKE_BUILD}" INTERIM_RESOURCES="${FAKE_RESOURCES}" runTask serveWasm
assertEquals '["snapshots/time-server.snapshot"]' "$(cat "${FAKE_BUILD}/release/app/snapshots.json" 2>&1)" \
   "serveWasm writes the page's snapshots.json, the snapshots saved in resources/restricted/snapshots/, so a room offers only those"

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
