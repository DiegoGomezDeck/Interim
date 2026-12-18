#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAILURES=0
LATER_THAN_ANY_FLAGS_STAMP=203001010000
BEFORE_ANY_FLAGS_STAMP=200001010000

trap 'rm -rf "${SANDBOX}"' EXIT

installFakeCompiler() {
   local name="$1"
   cat > "${SANDBOX}/${name}" <<SCRIPT
#!/bin/bash
echo "\$@" >> "${SANDBOX}/compilations"
output=""
while [ \$# -gt 0 ]; do
   if [ "\$1" == "-o" ]; then output="\$2"; fi
   shift
done
mkdir -p "\$(dirname "\${output}")"
touch -t ${LATER_THAN_ANY_FLAGS_STAMP} "\${output}"
SCRIPT
   chmod +x "${SANDBOX}/${name}"
}

buildAltoAlanTestsTree() {
   local tests="${SANDBOX}/repo/cpp/AltoAlanTests"
   mkdir -p "${tests}/src" "${tests}/third-party/doctest" "${SANDBOX}/repo/cpp/AltoAlan" "${SANDBOX}/repo/cpp/AltoAlanPlatform" \
      "${SANDBOX}/repo/cpp/AltoAlanHost"
   cp "${ROOT}/cpp/AltoAlanTests/Makefile" "${tests}/"
   : > "${SANDBOX}/repo/cpp/warning-flags.rsp"
   echo 'int core() { return 0; }' > "${SANDBOX}/repo/cpp/AltoAlan/Core.cpp"
   echo 'int platform() { return 0; }' > "${SANDBOX}/repo/cpp/AltoAlanPlatform/Platform.cpp"
   echo 'int sharedHost() { return 0; }' > "${SANDBOX}/repo/cpp/AltoAlanHost/SharedHost.cpp"
   echo 'int main() { return 0; }' > "${tests}/main.cpp"
   echo 'int test() { return 0; }' > "${tests}/src/Test.cpp"
}

buildEmscriptenTree() {
   local emscripten="${SANDBOX}/repo/Emscripten"
   local acceptance="${SANDBOX}/repo/cpp/AltoAlanTests/src/acceptance"
   local hostTests="${SANDBOX}/repo/cpp/AltoAlanTests/src/host"
   mkdir -p "${emscripten}/AltoAlanEmscripten/AltoAlanEmscripten" "${emscripten}/test/unit" "${acceptance}" "${hostTests}"
   cp "${ROOT}/Emscripten/Makefile" "${emscripten}/"
   echo 'int host() { return 0; }' > "${emscripten}/AltoAlanEmscripten/AltoAlanEmscripten/Host.cpp"
   echo 'int unit() { return 0; }' > "${emscripten}/test/unit/UnitTest.cpp"
   echo 'int sharedHostTest() { return 0; }' > "${hostTests}/SharedHostTest.cpp"
   for resources in AltoAlanResources AltoIIPROMs AltoIIDisks NewDispatchPROMFile; do
      echo "int ${resources}() { return 0; }" > "${acceptance}/${resources}.cpp"
   done
   cat > "${SANDBOX}/emar" <<SCRIPT
#!/bin/bash
touch "\$2"
SCRIPT
   chmod +x "${SANDBOX}/emar"
}

ageTheBuiltTree() {
   find "${SANDBOX}/repo" -exec touch -t "${BEFORE_ANY_FLAGS_STAMP}" {} +
}

emscriptenCompilationsBuilding() {
   local target="$1"
   shift
   rm -f "${SANDBOX}/compilations"
   ageTheBuiltTree
   PATH="${SANDBOX}:${PATH}" make -s -C "${SANDBOX}/repo/Emscripten" MODE=release "$@" "${target}" > /dev/null 2>&1
   grep -c -e ' -c ' "${SANDBOX}/compilations" 2> /dev/null || echo 0
}

compiled() {
   grep -c -e " -c [^ ]*$1" "${SANDBOX}/compilations" 2> /dev/null || true
}

compilationsBuilding() {
   rm -f "${SANDBOX}/compilations"
   ageTheBuiltTree
   make -s -C "${SANDBOX}/repo/cpp/AltoAlanTests" MODE=release "$@" build > /dev/null 2>&1
   grep -c -e ' -c ' "${SANDBOX}/compilations" 2> /dev/null || echo 0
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

installFakeCompiler compiler
installFakeCompiler otherCompiler
buildAltoAlanTestsTree
compilationsBuilding CXX="${SANDBOX}/compiler" > /dev/null
assertEquals "0" "$(compilationsBuilding CXX="${SANDBOX}/compiler")" \
   "AltoAlanTests compiles nothing again when no source and no flag changed"
assertEquals "5" "$(compilationsBuilding CXX="${SANDBOX}/otherCompiler")" \
   "AltoAlanTests compiles every source again when the compiler or its flags changed, with no ./clean.sh"
assertEquals "1" "$(compiled AltoAlanHost/SharedHost.cpp)" \
   "AltoAlanTests compiles the host code shared by every host, cpp/AltoAlanHost"

buildEmscriptenTree
emscriptenCompilationsBuilding lib CXX="${SANDBOX}/compiler" > /dev/null
assertEquals "0" "$(emscriptenCompilationsBuilding lib CXX="${SANDBOX}/compiler")" \
   "the Emscripten library compiles nothing again when no source and no flag changed"
assertEquals "4" "$(emscriptenCompilationsBuilding lib CXX="${SANDBOX}/otherCompiler")" \
   "the Emscripten library compiles every source again when em++ or its flags changed, with no ./clean.sh"
assertEquals "1" "$(compiled AltoAlanHost/SharedHost.cpp)" \
   "the Emscripten library compiles the host code shared by every host, cpp/AltoAlanHost"

UNIT_TESTS="../build/AltoAlanEmscripten/release/unit-native/AltoAlanEmscriptenUnitTests"
emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native CXX="${SANDBOX}/compiler" > /dev/null
assertEquals "0" "$(emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native CXX="${SANDBOX}/compiler")" \
   "the host's native unit tests compile nothing again when no source and no flag changed"
assertEquals "10" "$(emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native CXX="${SANDBOX}/otherCompiler")" \
   "the host's native unit tests compile every source again when the compiler or its flags changed, with no ./clean.sh"
assertEquals "1 1" "$(compiled AltoAlanHost/SharedHost.cpp) $(compiled src/host/SharedHostTest.cpp)" \
   "the host's unit tests compile the shared host code, cpp/AltoAlanHost, and its tests, cpp/AltoAlanTests/src/host"

[ "${FAILURES}" -eq 0 ]
