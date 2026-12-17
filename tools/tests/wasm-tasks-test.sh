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
assertRecorded "docker run --rm -v ${ROOT}:/src -v emsdk-cache-6.0.12:/emsdk/upstream/emscripten/cache -u $(id -u):$(id -g) -w /src/Emscripten emscripten/emsdk:6.0.12 make FILE_PREFIX_MAP=/src=${ROOT} MODE=release" \
   "buildWasm with a CONTAINER_RUNTIME runs make in the emsdk 6.0.12 image, the repository at /src"

CONTAINER_RUNTIME=docker runTask testWasm
assertRecordedLine 1 "docker run --rm -v ${ROOT}:/src -v emsdk-cache-6.0.12:/emsdk/upstream/emscripten/cache -u $(id -u):$(id -g) -w /src/Emscripten emscripten/emsdk:6.0.12 make FILE_PREFIX_MAP=/src=${ROOT} MODE=release unit-test tests" \
   "testWasm builds and runs the unit tests and builds the browser tests, release by default, in the emsdk image"
assertRecordedLineStartsWith 2 "docker run --rm -v ${ROOT}:/src:ro -v playwright-core-1.56.1:/dependencies -w /src/Emscripten mcr.microsoft.com/playwright:v1.56.1-noble bash -c " \
   "testWasm then runs the browser tests in the Playwright 1.56.1 image, the repository read-only"
assertRecordedLineContains 2 "NODE_PATH=/dependencies/node_modules node test/run-tests.js ../build/AltoAlanEmscripten/release" \
   "testWasm runs run-tests.js on the build of its mode with the playwright-core of the volume"

CONTAINER_RUNTIME=docker runTask testWasm debug
assertRecordedLineContains 1 "MODE=debug unit-test tests" "testWasm debug builds the debug mode"
assertRecordedLineContains 2 "node test/run-tests.js ../build/AltoAlanEmscripten/debug" "testWasm debug tests the debug build"

installRecordingCommand make

CONTAINER_RUNTIME= runTask buildWasm MODE=release
assertRecorded "exit 1" \
   "buildWasm without a CONTAINER_RUNTIME nor an em++ on the PATH fails without running make"
assertOutput "- Set CONTAINER_RUNTIME (docker or podman) or activate an emsdk with em++ on the PATH" \
   "buildWasm without a toolchain says how to get one"

installRecordingCommand em++

CONTAINER_RUNTIME= runTask buildWasm MODE=debug tests
assertRecorded "make -C ${ROOT}/Emscripten MODE=debug tests" \
   "buildWasm without a CONTAINER_RUNTIME runs make with the em++ on the PATH"

installRecordingCommand node

CONTAINER_RUNTIME= runTask testWasm
assertRecorded "make -C ${ROOT}/Emscripten MODE=release unit-test tests
node ${ROOT}/Emscripten/test/run-tests.js ${ROOT}/build/AltoAlanEmscripten/release" \
   "testWasm without a CONTAINER_RUNTIME builds with the local em++ and runs run-tests.js with the local node"

[ "${FAILURES}" -eq 0 ]
