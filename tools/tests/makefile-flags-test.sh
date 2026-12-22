#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(cd "$(mktemp -d)" && pwd -P)"
WARNING_FLAGS="${SANDBOX}/repo/cpp/warning-flags.rsp"
LATER_THAN_ANY_FLAGS_STAMP=203001010000
BEFORE_ANY_FLAGS_STAMP=200001010000

trap 'rm -rf "${SANDBOX}"' EXIT
unset INTERIM_WARNINGS_STOP_THE_BUILD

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

buildInterimTestsTree() {
   local tests="${SANDBOX}/repo/cpp/InterimTests"
   mkdir -p "${tests}/src" "${tests}/third-party/doctest" "${SANDBOX}/repo/cpp/Interim" "${SANDBOX}/repo/cpp/InterimPlatform" \
      "${SANDBOX}/repo/cpp/InterimHost/panels" "${SANDBOX}/repo/cpp/InterimShared"
   cp "${ROOT}/cpp/InterimTests/Makefile" "${tests}/"
   cp "${ROOT}/cpp/common.mk" "${SANDBOX}/repo/cpp/"
   : > "${WARNING_FLAGS}"
   echo 'int core() { return 0; }' > "${SANDBOX}/repo/cpp/Interim/Core.cpp"
   echo 'int platform() { return 0; }' > "${SANDBOX}/repo/cpp/InterimPlatform/Platform.cpp"
   echo 'int sharedHost() { return 0; }' > "${SANDBOX}/repo/cpp/InterimHost/SharedHost.cpp"
   echo 'int panels() { return 0; }' > "${SANDBOX}/repo/cpp/InterimHost/panels/Panels.cpp"
   echo 'int sharedRuns() { return 0; }' > "${SANDBOX}/repo/cpp/InterimShared/SharedRuns.cpp"
   echo 'int main() { return 0; }' > "${tests}/main.cpp"
   echo 'int test() { return 0; }' > "${tests}/src/Test.cpp"
}

buildEmscriptenTree() {
   local emscripten="${SANDBOX}/repo/Emscripten"
   local acceptance="${SANDBOX}/repo/cpp/InterimTests/src/acceptance"
   local hostTests="${SANDBOX}/repo/cpp/InterimTests/src/host"
   local sharedTests="${SANDBOX}/repo/cpp/InterimTests/src/shared"
   mkdir -p "${emscripten}/InterimEmscripten/InterimEmscripten" "${emscripten}/test/unit" "${acceptance}" "${hostTests}/panels" \
      "${sharedTests}"
   cp "${ROOT}/Emscripten/Makefile" "${emscripten}/"
   echo 'int host() { return 0; }' > "${emscripten}/InterimEmscripten/InterimEmscripten/Host.cpp"
   echo 'int unit() { return 0; }' > "${emscripten}/test/unit/UnitTest.cpp"
   echo 'int sharedHostTest() { return 0; }' > "${hostTests}/SharedHostTest.cpp"
   echo 'int panelsTest() { return 0; }' > "${hostTests}/panels/PanelsTest.cpp"
   echo 'int sharedRunsTest() { return 0; }' > "${sharedTests}/SharedRunsTest.cpp"
   for resources in InterimResources AltoIIPROMs AltoIIDisks; do
      echo "int ${resources}() { return 0; }" > "${acceptance}/${resources}.cpp"
   done
   cat > "${SANDBOX}/emar" <<SCRIPT
#!/bin/bash
touch "\$2"
SCRIPT
   chmod +x "${SANDBOX}/emar"
}

buildInterimToolsTree() {
   local cpp="${SANDBOX}/repo/cpp"
   mkdir -p "${cpp}/InterimTools" "${cpp}/Interim/disk" "${cpp}/InterimPlatform/files"
   cp "${ROOT}/cpp/InterimTools/Makefile" "${cpp}/InterimTools/"
   for source in InterimTools/dsk-ls InterimTools/alto-run InterimTools/room-operator \
      Interim/disk/DiskAddress Interim/disk/PackGeometry InterimPlatform/files/DiskPackFile; do
      echo "int $(basename "${source}" | tr '-' '_')() { return 0; }" > "${cpp}/${source}.cpp"
   done
}

buildBrowserTestsTree() {
   local runner="${SANDBOX}/repo/Emscripten/test/runner"
   mkdir -p "${runner}/src" "${runner}/tests"
   cp "${ROOT}/Emscripten/test/runner/Makefile" "${runner}/"
   echo 'int main() { return 0; }' > "${runner}/main.cpp"
   echo 'int checks() { return 0; }' > "${runner}/src/Checks.cpp"
   echo 'int checksTest() { return 0; }' > "${runner}/tests/ChecksTest.cpp"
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

compilationsMaking() {
   local folder="$1"
   shift
   rm -f "${SANDBOX}/compilations"
   ageTheBuiltTree
   make -s -C "${SANDBOX}/repo/${folder}" "$@" > /dev/null 2>&1
   grep -c -e ' -c ' "${SANDBOX}/compilations" 2> /dev/null || echo 0
}

compilationsBuilding() {
   compilationsMaking cpp/InterimTests MODE=release "$@" build
}

installFakeCompiler compiler
installFakeCompiler otherCompiler
buildInterimTestsTree
compilationsBuilding CXX="${SANDBOX}/compiler" > /dev/null
assertEquals "0" "$(compilationsBuilding CXX="${SANDBOX}/compiler")" \
   "InterimTests compiles nothing again when no source and no flag changed"
assertEquals "7" "$(compilationsBuilding CXX="${SANDBOX}/otherCompiler")" \
   "InterimTests compiles every source again when the compiler or its flags changed, with no ./clean.sh"
assertEquals "1" "$(compiled InterimHost/SharedHost.cpp)" \
   "InterimTests compiles the host code shared by every host, cpp/InterimHost"
assertEquals "1" "$(compiled InterimHost/panels/Panels.cpp)" \
   "InterimTests compiles the host code in the subfolders of cpp/InterimHost"
assertEquals "1" "$(compiled InterimShared/SharedRuns.cpp)" \
   "InterimTests compiles the runs code shared by every host and the Java SDK, cpp/InterimShared"

compilationsBuilding CXX="${SANDBOX}/compiler" > /dev/null
echo '-Wextra' > "${WARNING_FLAGS}"
assertEquals "7" "$(compilationsBuilding CXX="${SANDBOX}/compiler")" \
   "InterimTests compiles every source again when cpp/warning-flags.rsp changed, with no ./clean.sh"

buildEmscriptenTree
emscriptenCompilationsBuilding lib CXX="${SANDBOX}/compiler" > /dev/null
assertEquals "0" "$(emscriptenCompilationsBuilding lib CXX="${SANDBOX}/compiler")" \
   "the Emscripten library compiles nothing again when no source and no flag changed"
assertEquals "6" "$(emscriptenCompilationsBuilding lib CXX="${SANDBOX}/otherCompiler")" \
   "the Emscripten library compiles every source again when em++ or its flags changed, with no ./clean.sh"
assertEquals "1" "$(compiled InterimHost/SharedHost.cpp)" \
   "the Emscripten library compiles the host code shared by every host, cpp/InterimHost"
assertEquals "1" "$(compiled InterimHost/panels/Panels.cpp)" \
   "the Emscripten library compiles the host code in the subfolders of cpp/InterimHost"
assertEquals "1" "$(compiled InterimShared/SharedRuns.cpp)" \
   "the Emscripten library compiles the runs code shared by every host and the Java SDK, cpp/InterimShared"

emscriptenCompilationsBuilding lib CXX="${SANDBOX}/compiler" > /dev/null
echo '-Wshadow' > "${WARNING_FLAGS}"
assertEquals "6" "$(emscriptenCompilationsBuilding lib CXX="${SANDBOX}/compiler")" \
   "the Emscripten library compiles every source again when cpp/warning-flags.rsp changed, with no ./clean.sh"

UNIT_TESTS="${SANDBOX}/repo/build/InterimEmscripten/release/unit-native/InterimEmscriptenUnitTests"
emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native CXX="${SANDBOX}/compiler" > /dev/null
assertEquals "0" "$(emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native CXX="${SANDBOX}/compiler")" \
   "the host's native unit tests compile nothing again when no source and no flag changed"
assertEquals "10" "$(emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native CXX="${SANDBOX}/otherCompiler")" \
   "the host's native unit tests compile every source again when the compiler or its flags changed, with no ./clean.sh"
assertEquals "1 1" "$(compiled InterimHost/SharedHost.cpp) $(compiled src/host/SharedHostTest.cpp)" \
   "the host's unit tests compile the shared host code, cpp/InterimHost, and its tests, cpp/InterimTests/src/host"
assertEquals "1 1" "$(compiled InterimHost/panels/Panels.cpp) $(compiled src/host/panels/PanelsTest.cpp)" \
   "the host's unit tests compile the subfolders of cpp/InterimHost and of its tests, cpp/InterimTests/src/host"
assertEquals "1 1" "$(compiled InterimShared/SharedRuns.cpp) $(compiled src/shared/SharedRunsTest.cpp)" \
   "the host's unit tests compile the shared runs code, cpp/InterimShared, and its tests, cpp/InterimTests/src/shared"
assertEquals "0" "$(compiled src/acceptance/)" \
   "the host's unit tests compile nothing from the acceptance tests, cpp/InterimTests/src/acceptance"

emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native CXX="${SANDBOX}/compiler" > /dev/null
echo '-Wextra' > "${WARNING_FLAGS}"
assertEquals "10" "$(emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native CXX="${SANDBOX}/compiler")" \
   "the host's native unit tests compile every source again when cpp/warning-flags.rsp changed, with no ./clean.sh"

assertCompilesAgain() {
   local folder="$1" sources="$2" program="$3"
   compilationsMaking "${folder}" CXX="${SANDBOX}/compiler" all > /dev/null
   assertEquals "0" "$(compilationsMaking "${folder}" CXX="${SANDBOX}/compiler" all)" \
      "${program} compile nothing again when no source and no flag changed"
   assertEquals "${sources}" "$(compilationsMaking "${folder}" CXX="${SANDBOX}/otherCompiler" all)" \
      "${program} compile every source again when the compiler or its flags changed, with no ./clean.sh"
   echo '-Wshadow' >> "${WARNING_FLAGS}"
   assertEquals "${sources}" "$(compilationsMaking "${folder}" CXX="${SANDBOX}/otherCompiler" all)" \
      "${program} compile every source again when cpp/warning-flags.rsp changed, with no ./clean.sh"
}

buildInterimToolsTree
assertCompilesAgain cpp/InterimTools 10 "the native tools"
compilationsMaking cpp/InterimTools CXX="${SANDBOX}/compiler" all > /dev/null
assertEquals "10" "$(compilationsMaking cpp/InterimTools CXX="${SANDBOX}/compiler" BUILD_DIR=../../build/InterimTools all)" \
   "the native tools compile every source again when their build folder has another name, as the headers each object needs are recorded with the old one"
buildBrowserTestsTree
assertCompilesAgain Emscripten/test/runner 3 "the browser test runner and its unit tests"

withWarningsStoppingTheBuild() {
   INTERIM_WARNINGS_STOP_THE_BUILD=yes "$@"
}

compiledWithWarningsAsErrors() {
   grep -e ' -c ' "${SANDBOX}/compilations" | grep -c -w -e '-Werror' || true
}

assertStopsAtWarningsWhenAsked() {
   local program="$1" sources
   shift
   "$@" CXX="${SANDBOX}/compiler" > /dev/null
   sources="$("$@" CXX="${SANDBOX}/otherCompiler")"
   assertEquals "0" "$("$@" CXX="${SANDBOX}/compiler" > /dev/null; compiledWithWarningsAsErrors)" \
      "${program} let the build go on after a warning"
   assertEquals "0" "$(withWarningsStoppingTheBuild "$@" CXX="${SANDBOX}/compiler")" \
      "${program} compile nothing again only because INTERIM_WARNINGS_STOP_THE_BUILD is set"
   assertEquals "${sources}" "$(withWarningsStoppingTheBuild "$@" CXX="${SANDBOX}/otherCompiler" > /dev/null; compiledWithWarningsAsErrors)" \
      "${program} stop the build at a warning of any source when INTERIM_WARNINGS_STOP_THE_BUILD is set"
}

assertStopsAtWarningsWhenAsked "the native tests" compilationsBuilding
assertStopsAtWarningsWhenAsked "the native tools" compilationsMaking cpp/InterimTools all
assertStopsAtWarningsWhenAsked "the Emscripten library" emscriptenCompilationsBuilding lib
assertStopsAtWarningsWhenAsked "the host's unit tests" emscriptenCompilationsBuilding "${UNIT_TESTS}" PLATFORM=native
assertStopsAtWarningsWhenAsked "the browser test runner and its unit tests" compilationsMaking Emscripten/test/runner all

[ "${FAILURES}" -eq 0 ]
