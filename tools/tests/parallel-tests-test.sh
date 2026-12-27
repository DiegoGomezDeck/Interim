#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
SANDBOX="$(mktemp -d)"
RAN="${SANDBOX}/ran"

trap 'rm -rf "${SANDBOX}"' EXIT

installFakeTestExecutable() {
   cat > "${SANDBOX}/InterimTests" <<SCRIPT
#!/bin/bash
if [ "\$1" == "-ltc" ]; then
   echo "\${PATH}" > "${SANDBOX}/path-when-listing"
   echo "[doctest] listing all test case names"
   echo "==============================================================================="
   case "\$2" in
      "-ts=acceptance*") printf '%s\n' "Alto II boots xmsmall.dsk, the Executive's banner" "TFU CERTIFY 1 certifies the pack" ;;
      "-tse=acceptance*") printf '%s\n' "Word16 adds" "ALU fails on purpose" ;;
      -ts=acceptance) printf '%s\n' "Alto II boots xmsmall.dsk, the Executive's banner" ;;
      -tse=acceptance) printf '%s\n' "Word16 adds" "TFU CERTIFY 1 certifies the pack" "ALU fails on purpose" ;;
      -ts=acceptance-long) printf '%s\n' "TFU CERTIFY 1 certifies the pack" ;;
      *) printf '%s\n' "Word16 adds" "Alto II boots xmsmall.dsk, the Executive's banner" "TFU CERTIFY 1 certifies the pack" "ALU fails on purpose" ;;
   esac
   if [ -z "\${NOTHING_SKIPPED:-}" ]; then
      [ -z "\${INTERIM_LONG_TESTS:-}" ] && [[ " \$* " != *" --no-skip "* ]] || printf '%s\n' "MADTEST passes"
      [[ " \$* " != *" --no-skip "* ]] || printf '%s\n' "Smalltalk-80 boots, with its sources"
   fi
   echo "==============================================================================="
   echo "[doctest] unskipped test cases passing the current filters: 3"
   exit 0
fi
name="\${1#--test-case=}"
echo "\${name}" >> "${RAN}"
pwd > "${SANDBOX}/directory"
echo "\${PATH}" > "${SANDBOX}/path"
echo "\${CONTAINER_RUNTIME:-}" > "${SANDBOX}/container-runtime"
echo "\${ASAN_OPTIONS:-}" > "${SANDBOX}/asan-options"
if [ "\${name}" == "ALU fails on purpose" ]; then
   echo "ALUTest.cpp:12: ERROR: CHECK( 1 == 2 ) is NOT correct!"
   exit 1
fi
echo "[doctest] test cases: 1 | 1 passed | 0 failed | 0 skipped"
SCRIPT
   chmod +x "${SANDBOX}/InterimTests"
}

runParallel() {
   local jobs="$1"
   rm -f "${RAN}"
   (
      source "${TESTS_HOME}/../tasks.sh"
      runTestCasesInParallel "${SANDBOX}/InterimTests" "${jobs}"
   )
}

installFakeTestExecutable
status=0
output="$(runParallel 2 2>&1)" || status=$?

[ "$(sort "${RAN}")" == "$(printf '%s\n' "ALU fails on purpose" "Alto II boots xmsmall.dsk\\, the Executive's banner" "TFU CERTIFY 1 certifies the pack" "Word16 adds" | sort)" ] && passed=yes || passed=no
report "${passed}" "runs every listed test case once, in its own process, a comma in its name escaped for doctest" "ran: $(cat "${RAN}")"

[ "${status}" -ne 0 ] && passed=yes || passed=no
report "${passed}" "fails when a test case fails" "status ${status}"

grep -qF "ALUTest.cpp:12: ERROR: CHECK( 1 == 2 ) is NOT correct!" <<< "${output}" && passed=yes || passed=no
report "${passed}" "shows the output of the failing test case" "${output}"

[ "$(tail -n 1 <<< "${output}")" == "4 test cases: 3 passed, 1 failed, 2 skipped" ] && passed=yes || passed=no
report "${passed}" "ends with how many test cases passed, failed and were skipped" "${output}"

grep -qx "SKIPPED, as something it needs is missing on this computer: Smalltalk-80 boots, with its sources" <<< "${output}" && passed=yes || passed=no
report "${passed}" "names each test case skipped as something it needs is missing" "${output}"

grep -qx "SKIPPED, as it runs only with INTERIM_LONG_TESTS set: MADTEST passes" <<< "${output}" && passed=yes || passed=no
report "${passed}" "names each long test case that nobody asked for" "${output}"

output="$(INTERIM_LONG_TESTS=1 runParallel 2 2>&1)" || true
[ "$(grep SKIPPED <<< "${output}")" == "SKIPPED, as something it needs is missing on this computer: Smalltalk-80 boots, with its sources" ] && [ "$(tail -n 1 <<< "${output}")" == "5 test cases: 4 passed, 1 failed, 1 skipped" ] && passed=yes || passed=no
report "${passed}" "runs the long test cases, and skips none of them, with INTERIM_LONG_TESTS set" "${output}"

manyNames() {
   awk 'BEGIN { for (i = 1; i <= 3000; i++) printf "test case %d %s\n", i, "with a name as long as the ones that tell what a class of the emulator does" }'
}

leftOver="$(source "${TESTS_HOME}/../tasks.sh"; (manyNames; echo "Smalltalk-80 boots") | without "$(manyNames)" 2>&1)" || true
[ "${leftOver}" == "Smalltalk-80 boots" ] && passed=yes || passed=no
report "${passed}" "tells the skipped test cases among thousands, whose names do not fit in an argument of a command" "${leftOver:0:200}"

output="$(NOTHING_SKIPPED=1 runParallel 2 2>&1)" || true
[ "$(grep -i skipped <<< "${output}" | grep -v doctest)" == "4 test cases: 3 passed, 1 failed, 0 skipped" ] && passed=yes || passed=no
report "${passed}" "names no skipped test case when every one of them ran" "${output}"

runParallel 1 > /dev/null 2>&1 || true
[ "$(head -1 "${RAN}")" == "TFU CERTIFY 1 certifies the pack" ] && passed=yes || passed=no
report "${passed}" "starts the test cases of doctest's acceptance-long suite first, whatever their names, so they do not end the run alone" "first: $(head -1 "${RAN}")"

mkdir -p "${SANDBOX}/bin" "${SANDBOX}/repo/build/InterimTests/native-release" "${SANDBOX}/repo/build/InterimTests/native-debug" \
   "${SANDBOX}/repo/cpp/InterimTests"
cp "${SANDBOX}/InterimTests" "${SANDBOX}/repo/build/InterimTests/native-release/InterimTests"
cp "${SANDBOX}/InterimTests" "${SANDBOX}/repo/build/InterimTests/native-debug/InterimTests"
cat > "${SANDBOX}/bin/make" <<SCRIPT
#!/bin/bash
echo "\$*" > "${SANDBOX}/make"
exit "\${MAKE_STATUS:-0}"
SCRIPT
chmod +x "${SANDBOX}/bin/make"
runTask() {
   rm -f "${RAN}" "${SANDBOX}/make"
   (
      export PATH="${SANDBOX}/bin:${PATH}"
      source "${TESTS_HOME}/../tasks.sh"
      ROOT="${SANDBOX}/repo"
      BUILD_HOME="${ROOT}/build"
      TESTS_DIR="${ROOT}/cpp/InterimTests"
      "$@"
   ) > /dev/null 2>&1 || true
}

ranSorted() {
   sort "${RAN}" 2> /dev/null | tr '\n' '|'
}

runTask runTests release
[ "$(cat "${SANDBOX}/directory")" == "${SANDBOX}/repo/cpp/InterimTests" ] && passed=yes || passed=no
report "${passed}" "runTests runs the test cases from cpp/InterimTests, where their resources paths start" "ran in: $(cat "${SANDBOX}/directory")"
[ "$(cat "${SANDBOX}/make")" == "-C ${SANDBOX}/repo/cpp/InterimTests -j$(getconf _NPROCESSORS_ONLN) MODE=release build" ] && [ "$(wc -l < "${RAN}" | tr -d ' ')" == "4" ] && passed=yes || passed=no
report "${passed}" "runTests builds the unit tests with make on every core, then runs their test cases in parallel" "make: $(cat "${SANDBOX}/make" 2> /dev/null)"

releaseTestsMissing() {
   releaseTestsMissingSomething > "${SANDBOX}/missing"
}

runTask releaseTestsMissing
[ "$(cat "${SANDBOX}/missing")" == "Smalltalk-80 boots, with its sources" ] && passed=yes || passed=no
report "${passed}" "releaseTestsMissingSomething tells the test cases of the release build that something missing skips, not the long ones" "missing: $(cat "${SANDBOX}/missing")"

runReleaseTestsWithRuntime() {
   export -n CONTAINER_RUNTIME
   CONTAINER_RUNTIME="$1"
   runTests release
}

pathAfterRunTests() {
   PATH="${SANDBOX}/bin:/usr/bin:/bin" runTask runReleaseTestsWithRuntime "$1"
   tr ':' '\n' < "${SANDBOX}/path"
}

assertContains "$(pathAfterRunTests docker)" "${SANDBOX}/repo/tools/pdfimages-in-container" \
   "runTests offers the test cases the pdfimages in the container when there is a CONTAINER_RUNTIME"
assertEquals "docker" "$(cat "${SANDBOX}/container-runtime")" \
   "runTests tells the test cases the CONTAINER_RUNTIME, which that pdfimages needs, also when it is not exported"
assertEquals "${SANDBOX}/repo/tools/pdfimages-in-container" "$(pathAfterRunTests docker | tail -n 1)" \
   "runTests offers it last, so a pdfimages installed on this computer comes first"
assertEquals "" "$(pathAfterRunTests "" | grep pdfimages-in-container || true)" \
   "runTests offers no pdfimages in a container without a CONTAINER_RUNTIME"

CONTAINER_RUNTIME=docker runTask releaseTestsMissing
assertContains "$(tr ':' '\n' < "${SANDBOX}/path-when-listing")" "${SANDBOX}/repo/tools/pdfimages-in-container" \
   "releaseTestsMissingSomething counts the pdfimages in the container as there when there is a CONTAINER_RUNTIME"

ASAN_OPTIONS="" runTask runTests debug
assertEquals "alloc_dealloc_mismatch=0" "$(cat "${SANDBOX}/asan-options")" \
   "runTests tells AddressSanitizer to accept how Ubuntu's libc++ frees the message of an exception, as it does on macOS"
ASAN_OPTIONS="verbosity=1" runTask runTests debug
assertEquals "alloc_dealloc_mismatch=0:verbosity=1" "$(cat "${SANDBOX}/asan-options")" \
   "runTests keeps the ASAN_OPTIONS of whoever runs it, after its own, so theirs win"

runTestsUnderOr() {
   local status=0
   runTests "$@" || status=$?
   echo "${status}" > "${SANDBOX}/status"
}

MAKE_STATUS=2 runTask runTestsUnderOr release
[ "$(cat "${SANDBOX}/status")|$(ranSorted)" == "2|" ] && passed=yes || passed=no
report "${passed}" "runTests fails and runs no test case of an earlier build when the build fails, also called where bash ignores set -e" "status $(cat "${SANDBOX}/status"), ran: $(ranSorted)"

runTask runUnitTests
[ "$(ranSorted)" == "ALU fails on purpose|Word16 adds|" ] && passed=yes || passed=no
report "${passed}" "runUnitTests runs every test case out of doctest's acceptance suites, acceptance and acceptance-long, and none of them" "ran: $(ranSorted)"
[ "$(cat "${SANDBOX}/make")" == "-C ${SANDBOX}/repo/cpp/InterimTests -j$(getconf _NPROCESSORS_ONLN) MODE=debug build" ] && passed=yes || passed=no
report "${passed}" "runUnitTests builds debug, with the sanitizers, when no mode is given" "make: $(cat "${SANDBOX}/make" 2> /dev/null)"

runTask runAcceptanceTests
[ "$(ranSorted)" == "Alto II boots xmsmall.dsk\\, the Executive's banner|TFU CERTIFY 1 certifies the pack|" ] && passed=yes || passed=no
report "${passed}" "runAcceptanceTests runs only the test cases of doctest's acceptance suites, acceptance and acceptance-long" "ran: $(ranSorted)"
[ "$(cat "${SANDBOX}/make")" == "-C ${SANDBOX}/repo/cpp/InterimTests -j$(getconf _NPROCESSORS_ONLN) MODE=release build" ] && passed=yes || passed=no
report "${passed}" "runAcceptanceTests builds release, for their billions of microcycles, when no mode is given" "make: $(cat "${SANDBOX}/make" 2> /dev/null)"

runTask runAcceptanceTests debug
[ "$(cat "${SANDBOX}/make")" == "-C ${SANDBOX}/repo/cpp/InterimTests -j$(getconf _NPROCESSORS_ONLN) MODE=debug build" ] && passed=yes || passed=no
report "${passed}" "runAcceptanceTests builds the mode it is given" "make: $(cat "${SANDBOX}/make" 2> /dev/null)"

runRootScript() {
   rm -f "${RAN}" "${SANDBOX}/make"
   mkdir -p "${SANDBOX}/repo/tools/tasks"
   cp "${TESTS_HOME}/../tasks.sh" "${SANDBOX}/repo/tools/"
   cp "${TESTS_HOME}"/../tasks/*.sh "${SANDBOX}/repo/tools/tasks/"
   cp "${TESTS_HOME}/../../$1" "${SANDBOX}/repo/"
   PATH="${SANDBOX}/bin:${PATH}" "${SANDBOX}/repo/$@" > /dev/null 2>&1 || true
}

runRootScript test.sh
[ "$(ranSorted)|$(cat "${SANDBOX}/make" 2> /dev/null)" == "ALU fails on purpose|Word16 adds||-C ${SANDBOX}/repo/cpp/InterimTests -j$(getconf _NPROCESSORS_ONLN) MODE=debug build" ] && passed=yes || passed=no
report "${passed}" "./test.sh runs the unit tests only, in debug" "ran: $(ranSorted) make: $(cat "${SANDBOX}/make" 2> /dev/null)"

runRootScript test.sh release
[ "$(cat "${SANDBOX}/make" 2> /dev/null)" == "-C ${SANDBOX}/repo/cpp/InterimTests -j$(getconf _NPROCESSORS_ONLN) MODE=release build" ] && passed=yes || passed=no
report "${passed}" "./test.sh release runs the unit tests in release" "make: $(cat "${SANDBOX}/make" 2> /dev/null)"

runRootScript test-acceptance.sh
[ "$(ranSorted)|$(cat "${SANDBOX}/make" 2> /dev/null)" == "Alto II boots xmsmall.dsk\\, the Executive's banner|TFU CERTIFY 1 certifies the pack||-C ${SANDBOX}/repo/cpp/InterimTests -j$(getconf _NPROCESSORS_ONLN) MODE=release build" ] && passed=yes || passed=no
report "${passed}" "./test-acceptance.sh runs the acceptance tests only, long ones included, in release" "ran: $(ranSorted) make: $(cat "${SANDBOX}/make" 2> /dev/null)"

runRootScript test-acceptance.sh debug
[ "$(cat "${SANDBOX}/make" 2> /dev/null)" == "-C ${SANDBOX}/repo/cpp/InterimTests -j$(getconf _NPROCESSORS_ONLN) MODE=debug build" ] && passed=yes || passed=no
report "${passed}" "./test-acceptance.sh debug runs the acceptance tests in debug" "make: $(cat "${SANDBOX}/make" 2> /dev/null)"

exit "${FAILURES}"
