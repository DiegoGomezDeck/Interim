#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
REPO="${SANDBOX}/repo"
RUNS="${SANDBOX}/runs"
STARTED_TOGETHER="${SANDBOX}/started-together"
SDK_CPU="${REPO}/java/InterimSDK/src/com/consultar/interim/cpu"
SDK_SHARED="${REPO}/java/InterimSDK/src/com/consultar/interim/shared"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

buildRepo() {
   mkdir -p "${REPO}/java/InterimBabel/src" "${REPO}/cpp/Interim/words" "${REPO}/cpp/Interim/cpu" "${REPO}/cpp/Interim/disk" "${REPO}/cpp/InterimShared"
   cp "${ROOT}/java/InterimBabel/convert.sh" "${REPO}/java/InterimBabel/"
   touch "${REPO}/java/InterimBabel/src/InterimBabel.java" "${REPO}/cpp/Interim/words/Word16.cpp" "${REPO}/cpp/Interim/cpu/ALU.hpp" "${REPO}/cpp/Interim/disk/DiskController.cpp" \
      "${REPO}/cpp/InterimShared/Run.hpp"
   mkdir -p "${SDK_CPU}" "${SDK_SHARED}"
   touch "${SDK_CPU}/ALU.java" "${SDK_CPU}/RemovedFromCore.java" "${SDK_SHARED}/Run.java" "${SDK_SHARED}/RemovedFromShared.java"
}

installFakeJava() {
   mkdir -p "${FAKE_BIN}"
   cat > "${FAKE_BIN}/javac" <<SCRIPT
#!/bin/bash
echo javac >> "${RUNS}"
SCRIPT
   mkfifo "${STARTED_TOGETHER}"
   cat > "${FAKE_BIN}/java" <<SCRIPT
#!/bin/bash
folder="\${@: -1}"
exec 3<> "${STARTED_TOGETHER}"
echo "start \${folder}" >> "${RUNS}"
if [ "\$(grep -c '^start ' "${RUNS}")" -lt "\${CONVERSION_JOBS}" ]; then
   read -t 10 -u 3
else
   for ((others = 1; others < CONVERSION_JOBS; others++)); do
      echo go >&3
   done
fi
echo "converted \${folder}"
echo "end \${folder}" >> "${RUNS}"
if [ "\${folder}" == "\${FAILING_FOLDER:-}" ]; then
   echo "ConversionFailed in \${folder}"
   exit 1
fi
SCRIPT
   chmod +x "${FAKE_BIN}/javac" "${FAKE_BIN}/java"
}

installFakeTwoCoreMachine() {
   cat > "${FAKE_BIN}/getconf" <<SCRIPT
#!/bin/bash
echo 2
SCRIPT
   chmod +x "${FAKE_BIN}/getconf"
}

runConvert() {
   rm -f "${RUNS}"
   PATH="${FAKE_BIN}:${PATH}" BABEL_HOME="${SANDBOX}/babel" CONVERSION_JOBS=3 "${REPO}/java/InterimBabel/convert.sh" 2>&1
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

buildRepo
installFakeJava
installFakeTwoCoreMachine

status=0
output="$(runConvert)" || status=$?
[ "${status}" -eq 0 ] && [ "$(grep -c '^javac$' "${RUNS}")" == "1" ] && passed=yes || passed=no
report "${passed}" "compiles InterimBabel once" "status ${status}, runs: $(cat "${RUNS}")"

[ "$(grep '^end ' "${RUNS}" | sort | tr '\n' ' ')" == "end cpp/Interim/cpu end cpp/Interim/disk end cpp/Interim/words end cpp/InterimShared " ] && passed=yes || passed=no
report "${passed}" "converts every core folder and the shared runs folder, cpp/InterimShared, each in its own Babel run" "runs: $(cat "${RUNS}")"

[ "$(sed -n 2,4p "${RUNS}" | grep -c '^start ')" == "3" ] && passed=yes || passed=no
report "${passed}" "runs as many folders' conversions at the same time as CONVERSION_JOBS says, whatever the cores" "runs: $(cat "${RUNS}")"

grep -qx "converted cpp/Interim/disk" <<< "${output}" && passed=yes || passed=no
report "${passed}" "shows each folder's Babel output" "${output}"

[ ! -e "${SDK_CPU}/RemovedFromCore.java" ] && [ -e "${SDK_CPU}/ALU.java" ] && passed=yes || passed=no
report "${passed}" "removes the SDK's Java files whose C++ header is gone from the core, and keeps the others" "$(ls "${SDK_CPU}")"

grep -qx "Removed java/InterimSDK/src/com/consultar/interim/cpu/RemovedFromCore.java: no cpp/Interim/cpu/RemovedFromCore.hpp" <<< "${output}" && passed=yes || passed=no
report "${passed}" "says which Java files it removes and why" "${output}"

[ ! -e "${SDK_SHARED}/RemovedFromShared.java" ] && [ -e "${SDK_SHARED}/Run.java" ] && passed=yes || passed=no
report "${passed}" "removes the SDK's shared Java files whose C++ header is gone from cpp/InterimShared, and keeps the others" "$(ls "${SDK_SHARED}")"

grep -qx "Removed java/InterimSDK/src/com/consultar/interim/shared/RemovedFromShared.java: no cpp/InterimShared/RemovedFromShared.hpp" <<< "${output}" && passed=yes || passed=no
report "${passed}" "says which shared Java files it removes and why" "${output}"

status=0
output="$(FAILING_FOLDER=cpp/Interim/disk runConvert)" || status=$?
[ "${status}" -ne 0 ] && grep -qx "ConversionFailed in cpp/Interim/disk" <<< "${output}" && passed=yes || passed=no
report "${passed}" "fails, showing why, when a folder's conversion fails" "status ${status}: ${output}"

exit "${FAILURES}"
