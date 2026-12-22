#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"

trap 'rm -rf "${SANDBOX}"' EXIT

installFakes() {
   mkdir -p "${FAKE_BIN}" "${FAKE_TOOLS}"
   cat > "${FAKE_BIN}/make" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$@" > "${SANDBOX}/make-arguments"
echo "clang++ -c alto-run.cpp"
exit "\$(cat "${SANDBOX}/make-status")"
SCRIPT
   cat > "${FAKE_TOOLS}/alto-run" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$@" > "${SANDBOX}/alto-run-arguments"
echo "ran 5882352 cycles"
exit "\$(cat "${SANDBOX}/alto-run-status")"
SCRIPT
   chmod +x "${FAKE_BIN}/make" "${FAKE_TOOLS}/alto-run"
}

answer() {
   echo "$1" > "${SANDBOX}/make-status"
   echo "$2" > "${SANDBOX}/alto-run-status"
   rm -f "${SANDBOX}/make-arguments" "${SANDBOX}/alto-run-arguments"
}

runAlto() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      export INTERIM_RESOURCES="/somewhere/resources"
      source "${ROOT}/tools/tasks.sh"
      runAltoWithNoScreen "$@"
   )
}

installFakes

answer 0 0
OUTPUT="$(runAlto runs/ftp-server.json 60 en0 2> /dev/null)" || true
assertEquals "$(printf '%s\n' -s -C "${ROOT}/cpp/InterimTools" "BUILD_DIR=${FAKE_TOOLS}")" "$(cat "${SANDBOX}/make-arguments" 2> /dev/null)" \
   "alto-run builds the native tools first, quietly, in the folder where it runs them"
assertEquals "$(printf '%s\n' /somewhere/resources/restricted runs/ftp-server.json 60 en0)" "$(cat "${SANDBOX}/alto-run-arguments" 2> /dev/null)" \
   "alto-run runs the native alto-run on the restricted resources, with the run, the seconds and the interface it is given"
assertEquals "ran 5882352 cycles" "${OUTPUT}" \
   "alto-run prints only what the Alto did on its output, the build's on its error output"

answer 2 0
STATUS=0
runAlto runs/ftp-server.json 60 > /dev/null 2>&1 || STATUS=$?
assertEquals "2" "${STATUS}" "alto-run fails when the build fails"
assertEquals "no" "$([ -e "${SANDBOX}/alto-run-arguments" ] && echo yes || echo no)" \
   "alto-run does not run the native alto-run when the build fails"

answer 0 1
STATUS=0
runAlto > /dev/null 2>&1 || STATUS=$?
assertEquals "1" "${STATUS}" "alto-run fails as the native alto-run does"

[ "${FAILURES}" -eq 0 ]
