#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SANDBOX="$(mktemp -d)"
RAN="${SANDBOX}/ran"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

installFakeTestExecutable() {
   cat > "${SANDBOX}/AltoAlanTests" <<SCRIPT
#!/bin/bash
if [ "\$1" == "-ltc" ]; then
   echo "[doctest] listing all test case names"
   echo "==============================================================================="
   printf '%s\n' "Word16 adds" "Alto II boots xmsmall.dsk, the Executive's banner" "ALU fails on purpose"
   echo "==============================================================================="
   echo "[doctest] unskipped test cases passing the current filters: 3"
   exit 0
fi
name="\${1#--test-case=}"
echo "\${name}" >> "${RAN}"
pwd > "${SANDBOX}/directory"
if [ "\${name}" == "ALU fails on purpose" ]; then
   echo "ALUTest.cpp:12: ERROR: CHECK( 1 == 2 ) is NOT correct!"
   exit 1
fi
echo "[doctest] test cases: 1 | 1 passed | 0 failed | 0 skipped"
SCRIPT
   chmod +x "${SANDBOX}/AltoAlanTests"
}

runParallel() {
   local jobs="$1"
   rm -f "${RAN}"
   (
      source "${TESTS_HOME}/../tasks.sh"
      runTestCasesInParallel "${SANDBOX}/AltoAlanTests" "${jobs}"
   )
}

report() {
   local passed="$1" test="$2" detail="${3:-}"
   if [ "${passed}" == "yes" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   ${detail}"
      FAILURES=$((FAILURES + 1))
   fi
}

installFakeTestExecutable
status=0
output="$(runParallel 2 2>&1)" || status=$?

[ "$(sort "${RAN}")" == "$(printf '%s\n' "ALU fails on purpose" "Alto II boots xmsmall.dsk\\, the Executive's banner" "Word16 adds" | sort)" ] && passed=yes || passed=no
report "${passed}" "runs every listed test case once, in its own process, a comma in its name escaped for doctest" "ran: $(cat "${RAN}")"

[ "${status}" -ne 0 ] && passed=yes || passed=no
report "${passed}" "fails when a test case fails" "status ${status}"

grep -qF "ALUTest.cpp:12: ERROR: CHECK( 1 == 2 ) is NOT correct!" <<< "${output}" && passed=yes || passed=no
report "${passed}" "shows the output of the failing test case" "${output}"

grep -qx "3 test cases: 2 passed, 1 failed" <<< "${output}" && passed=yes || passed=no
report "${passed}" "ends with how many test cases passed and failed" "${output}"

runParallel 1 > /dev/null 2>&1 || true
[ "$(head -1 "${RAN}")" == "Alto II boots xmsmall.dsk\\, the Executive's banner" ] && passed=yes || passed=no
report "${passed}" "starts the long Alto II acceptance test cases first, so they do not end the run alone" "first: $(head -1 "${RAN}")"

mkdir -p "${SANDBOX}/bin" "${SANDBOX}/repo/build/AltoAlanTests/native-release" "${SANDBOX}/repo/cpp/AltoAlanTests"
cp "${SANDBOX}/AltoAlanTests" "${SANDBOX}/repo/build/AltoAlanTests/native-release/AltoAlanTests"
cat > "${SANDBOX}/bin/make" <<SCRIPT
#!/bin/bash
echo "\$*" > "${SANDBOX}/make"
SCRIPT
chmod +x "${SANDBOX}/bin/make"
rm -f "${RAN}"
(
   export PATH="${SANDBOX}/bin:${PATH}"
   source "${TESTS_HOME}/../tasks.sh"
   ROOT="${SANDBOX}/repo"
   TESTS_DIR="${ROOT}/cpp/AltoAlanTests"
   runTests release
) > /dev/null 2>&1 || true
[ "$(cat "${SANDBOX}/directory")" == "${SANDBOX}/repo/cpp/AltoAlanTests" ] && passed=yes || passed=no
report "${passed}" "runTests runs the test cases from cpp/AltoAlanTests, where their resources paths start" "ran in: $(cat "${SANDBOX}/directory")"
[ "$(cat "${SANDBOX}/make")" == "-C ${SANDBOX}/repo/cpp/AltoAlanTests -j$(getconf _NPROCESSORS_ONLN) MODE=release build" ] && [ "$(wc -l < "${RAN}" | tr -d ' ')" == "3" ] && passed=yes || passed=no
report "${passed}" "runTests builds the unit tests with make on every core, then runs their test cases in parallel" "make: $(cat "${SANDBOX}/make" 2> /dev/null)"

exit "${FAILURES}"
