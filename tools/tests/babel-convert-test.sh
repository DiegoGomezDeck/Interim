#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
REPO="${SANDBOX}/repo"
RUNS="${SANDBOX}/runs"
SDK_CPU="${REPO}/java/AltoAlanSDK/src/com/consultar/altoalan/cpu"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

buildRepo() {
   mkdir -p "${REPO}/java/AltoAlanBabel/src" "${REPO}/cpp/AltoAlan/words" "${REPO}/cpp/AltoAlan/cpu" "${REPO}/cpp/AltoAlan/disk"
   cp "${ROOT}/java/AltoAlanBabel/convert.sh" "${REPO}/java/AltoAlanBabel/"
   touch "${REPO}/java/AltoAlanBabel/src/AltoAlanBabel.java" "${REPO}/cpp/AltoAlan/words/Word16.cpp" "${REPO}/cpp/AltoAlan/cpu/ALU.hpp" "${REPO}/cpp/AltoAlan/disk/DiskController.cpp"
   mkdir -p "${SDK_CPU}"
   touch "${SDK_CPU}/ALU.java" "${SDK_CPU}/RemovedFromCore.java"
}

installFakeJava() {
   mkdir -p "${FAKE_BIN}"
   cat > "${FAKE_BIN}/javac" <<SCRIPT
#!/bin/bash
echo javac >> "${RUNS}"
SCRIPT
   cat > "${FAKE_BIN}/java" <<SCRIPT
#!/bin/bash
folder="\${@: -1}"
echo "start \${folder}" >> "${RUNS}"
sleep 1
echo "converted \${folder}"
echo "end \${folder}" >> "${RUNS}"
if [ "\${folder}" == "\${FAILING_FOLDER:-}" ]; then
   echo "ConversionFailed in \${folder}"
   exit 1
fi
SCRIPT
   chmod +x "${FAKE_BIN}/javac" "${FAKE_BIN}/java"
}

runConvert() {
   rm -f "${RUNS}"
   PATH="${FAKE_BIN}:${PATH}" BABEL_HOME="${SANDBOX}/babel" "${REPO}/java/AltoAlanBabel/convert.sh" 2>&1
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

status=0
output="$(runConvert)" || status=$?
[ "${status}" -eq 0 ] && [ "$(grep -c '^javac$' "${RUNS}")" == "1" ] && passed=yes || passed=no
report "${passed}" "compiles AltoAlanBabel once" "status ${status}, runs: $(cat "${RUNS}")"

[ "$(grep '^end ' "${RUNS}" | sort | tr '\n' ' ')" == "end cpp/AltoAlan/cpu end cpp/AltoAlan/disk end cpp/AltoAlan/words " ] && passed=yes || passed=no
report "${passed}" "converts every core folder, each in its own Babel run" "runs: $(cat "${RUNS}")"

[ "$(sed -n 2,4p "${RUNS}" | grep -c '^start ')" == "3" ] && passed=yes || passed=no
report "${passed}" "runs the folders' conversions at the same time" "runs: $(cat "${RUNS}")"

grep -qx "converted cpp/AltoAlan/disk" <<< "${output}" && passed=yes || passed=no
report "${passed}" "shows each folder's Babel output" "${output}"

[ ! -e "${SDK_CPU}/RemovedFromCore.java" ] && [ -e "${SDK_CPU}/ALU.java" ] && passed=yes || passed=no
report "${passed}" "removes the SDK's Java files whose C++ header is gone from the core, and keeps the others" "$(ls "${SDK_CPU}")"

grep -qx "Removed java/AltoAlanSDK/src/com/consultar/altoalan/cpu/RemovedFromCore.java: no cpp/AltoAlan/cpu/RemovedFromCore.hpp" <<< "${output}" && passed=yes || passed=no
report "${passed}" "says which Java files it removes and why" "${output}"

status=0
output="$(FAILING_FOLDER=cpp/AltoAlan/disk runConvert)" || status=$?
[ "${status}" -ne 0 ] && grep -qx "ConversionFailed in cpp/AltoAlan/disk" <<< "${output}" && passed=yes || passed=no
report "${passed}" "fails, showing why, when a folder's conversion fails" "status ${status}: ${output}"

exit "${FAILURES}"
