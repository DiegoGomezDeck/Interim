#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FAKE_BIN="$(mktemp -d)"
RECORDED_ARGUMENTS="${FAKE_BIN}/arguments"
CANNED_OUTPUT="${FAKE_BIN}/output"
CANNED_STATUS="${FAKE_BIN}/status"
FAILURES=0

trap 'rm -rf "${FAKE_BIN}"' EXIT

installRecordingMake() {
   cat > "${FAKE_BIN}/make" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$@" >> "${RECORDED_ARGUMENTS}"
cat "${CANNED_OUTPUT}"
exit "\$(cat "${CANNED_STATUS}")"
SCRIPT
   chmod +x "${FAKE_BIN}/make"
}

makeAnswers() {
   printf '%s' "$1" > "${CANNED_OUTPUT}"
   echo "${2:-0}" > "${CANNED_STATUS}"
}

runBenchmark() {
   rm -f "${RECORDED_ARGUMENTS}"
   (
      export PATH="${FAKE_BIN}:${PATH}"
      source "${TESTS_HOME}/../tasks.sh"
      benchmark
   )
}

report() {
   local passed="$1" test="$2" detail="$3"
   if [ "${passed}" == "yes" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   ${detail}"
      FAILURES=$((FAILURES + 1))
   fi
}

assertContains() {
   local text="$1" expected="$2" test="$3"
   if grep -qxF -- "${expected}" <<< "${text}"; then
      report yes "${test}" ""
   else
      report no "${test}" "expected the line \"${expected}\" in: ${text}"
   fi
}

assertFails() {
   local status="$1" test="$2"
   if [ "${status}" -ne 0 ]; then
      report yes "${test}" ""
   else
      report no "${test}" "expected a failure, got status 0"
   fi
}

EXECUTIVE_BOOT_OUTPUT='> Alto II screen booting xmsmall.dsk: after 60000000 microcycles the Executive is up
  10M/60M cycles · 6.0 Mcycles/s · 1.02× real time
  60M/60M cycles · 7.1 Mcycles/s · 1.21× real time
  took 8.5 s
[doctest] Status: SUCCESS!
'
SKIPPED_OUTPUT='[doctest] test cases: 0 | 0 passed | 0 failed | 391 skipped
'

installRecordingMake

makeAnswers "${EXECUTIVE_BOOT_OUTPUT}"
runBenchmark > /dev/null
ARGUMENTS="$(cat "${RECORDED_ARGUMENTS}")"
assertContains "${ARGUMENTS}" "MODE=release" "benchmark builds the tests in release"
assertContains "${ARGUMENTS}" "ARGS=-tc=\"Alto II screen booting xmsmall.dsk*\"" "benchmark runs only the boot to the Executive"

makeAnswers "${EXECUTIVE_BOOT_OUTPUT}"
OUTPUT="$(runBenchmark)"
assertContains "${OUTPUT}" "Executive boot from xmsmall.dsk, 60M microcycles, release: 7.1 Mcycles/s · 1.21× real time" "benchmark tells the speed of the whole boot"

makeAnswers "${SKIPPED_OUTPUT}"
STATUS=0
OUTPUT="$(runBenchmark 2>&1)" || STATUS=$?
assertFails "${STATUS}" "benchmark fails when the boot did not run"
assertContains "${OUTPUT}" "benchmark: the Executive boot did not run; are the resources there? (./fetch-resources.sh)" "benchmark tells why the boot did not run"

makeAnswers "${EXECUTIVE_BOOT_OUTPUT}" 2
STATUS=0
runBenchmark > /dev/null 2>&1 || STATUS=$?
assertFails "${STATUS}" "benchmark fails when the boot fails"

[ "${FAILURES}" -eq 0 ]
