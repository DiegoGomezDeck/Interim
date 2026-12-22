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
echo "clang++ -c dsk-ls.cpp"
exit "\$(cat "${SANDBOX}/make-status")"
SCRIPT
   cat > "${FAKE_TOOLS}/dsk-ls" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$@" > "${SANDBOX}/dsk-ls-arguments"
echo "Executive.Run,53174,1988-06-13T02:21:13Z,1968-10-07T23:07:19Z"
exit "\$(cat "${SANDBOX}/dsk-ls-status")"
SCRIPT
   chmod +x "${FAKE_BIN}/make" "${FAKE_TOOLS}/dsk-ls"
}

answer() {
   echo "$1" > "${SANDBOX}/make-status"
   echo "$2" > "${SANDBOX}/dsk-ls-status"
   rm -f "${SANDBOX}/make-arguments" "${SANDBOX}/dsk-ls-arguments"
}

runDskLs() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      source "${ROOT}/tools/tasks.sh"
      listDiskPackFiles "$@"
   )
}

installFakes

answer 0 0
OUTPUT="$(runDskLs path/to/pack.dsk 2> /dev/null)" || true
assertEquals "$(printf '%s\n' -s -C "${ROOT}/cpp/InterimTools" "BUILD_DIR=${FAKE_TOOLS}")" "$(cat "${SANDBOX}/make-arguments" 2> /dev/null)" \
   "dsk-ls builds the native tools first, quietly, in the folder where it runs them"
assertEquals "path/to/pack.dsk" "$(cat "${SANDBOX}/dsk-ls-arguments" 2> /dev/null)" \
   "dsk-ls runs the native dsk-ls on the pack it is given"
assertEquals "Executive.Run,53174,1988-06-13T02:21:13Z,1968-10-07T23:07:19Z" "${OUTPUT}" \
   "dsk-ls prints only the listing on its output, the build's on its error output"

answer 2 0
STATUS=0
runDskLs path/to/pack.dsk > /dev/null 2>&1 || STATUS=$?
assertEquals "2" "${STATUS}" "dsk-ls fails when the build fails"
assertEquals "no" "$([ -e "${SANDBOX}/dsk-ls-arguments" ] && echo yes || echo no)" \
   "dsk-ls does not run the native dsk-ls when the build fails"

answer 0 1
STATUS=0
runDskLs > /dev/null 2>&1 || STATUS=$?
assertEquals "1" "${STATUS}" "dsk-ls fails as the native dsk-ls does"

[ "${FAILURES}" -eq 0 ]
