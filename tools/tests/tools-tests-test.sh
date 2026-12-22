#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_TESTS="${SANDBOX}/repo/tools/tests"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

installFakeTest() {
   local name="$1" status="$2"
   mkdir -p "${FAKE_TESTS}"
   cat > "${FAKE_TESTS}/${name}" <<SCRIPT
#!/bin/bash
echo "output of ${name}"
touch "${SANDBOX}/ran-${name}"
exit ${status}
SCRIPT
   chmod +x "${FAKE_TESTS}/${name}"
}

installFakeTestThatMeets() {
   local name="$1" other="$2"
   cat > "${FAKE_TESTS}/${name}" <<SCRIPT
#!/bin/bash
touch "${SANDBOX}/started-${name}"
for attempt in 1 2 3 4 5 6 7 8 9 10; do
   [ -e "${SANDBOX}/started-${other}" ] && exit 0
   sleep 0.5
done
exit 1
SCRIPT
   chmod +x "${FAKE_TESTS}/${name}"
}

runToolsTestsInSandbox() {
   bash -euo pipefail -c "source '${TESTS_HOME}/../tasks.sh'; ROOT='${SANDBOX}/repo'; processorCount() { echo 2; }; runToolsTests" \
      > "${SANDBOX}/output" 2>&1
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

installFakeTest a-test.sh 1
installFakeTest b-test.sh 0
installFakeTest c-test.sh 1
status=0
runToolsTestsInSandbox || status=$?
assertEquals "ran-a-test.sh
ran-b-test.sh
ran-c-test.sh" "$(cd "${SANDBOX}" && ls -d ran-*)" \
   "runToolsTests runs every test file, also after one fails under set -e, as in verify.sh"
assertEquals "tools tests: 3 run, 2 failed: a-test.sh c-test.sh" "$(tail -n 1 "${SANDBOX}/output")" \
   "runToolsTests ends with how many test files ran and which ones failed"
assertEquals "output of a-test.sh
output of c-test.sh" "$(grep '^output of ' "${SANDBOX}/output" | sort)" \
   "runToolsTests shows the output of the test files that failed"
assertEquals "FAILED a-test.sh
FAILED c-test.sh
ok b-test.sh" "$(grep -E '^(ok|FAILED) ' "${SANDBOX}/output" | sed -e 's/ ([0-9]* s)//' | sort)" \
   "runToolsTests says how each test file ended as soon as it ends"
assertEquals "1" "${status}" "runToolsTests fails when any test file fails"

rm "${FAKE_TESTS}/a-test.sh" "${FAKE_TESTS}/c-test.sh"
status=0
runToolsTestsInSandbox || status=$?
assertEquals "tools tests: 1 run, 0 failed" "$(tail -n 1 "${SANDBOX}/output")" \
   "runToolsTests ends with the count also when every test file passes"
assertEquals "0" "${status}" "runToolsTests passes when every test file passes"

installFakeTestThatMeets a-test.sh b-test.sh
installFakeTestThatMeets b-test.sh a-test.sh
status=0
runToolsTestsInSandbox || status=$?
assertEquals "0" "${status}" "runToolsTests runs the test files at the same time, one on each processor"

[ "${FAILURES}" -eq 0 ]
