#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

installFakes() {
   mkdir -p "${FAKE_BIN}" "${FAKE_TOOLS}"
   cat > "${FAKE_BIN}/make" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$*" > "${SANDBOX}/make-arguments"
echo "clang++ -c room-operator.cpp"
exit "\$(cat "${SANDBOX}/make-status")"
SCRIPT
   cat > "${FAKE_TOOLS}/room-operator" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$*" >> "${SANDBOX}/room-operator-arguments"
exit "\$(cat "${SANDBOX}/room-operator-status")"
SCRIPT
   chmod +x "${FAKE_BIN}/make" "${FAKE_TOOLS}/room-operator"
}

answer() {
   echo "$1" > "${SANDBOX}/make-status"
   echo "$2" > "${SANDBOX}/room-operator-status"
   rm -f "${SANDBOX}/make-arguments"
   : > "${SANDBOX}/room-operator-arguments"
}

buildPack() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      export INTERIM_RESOURCES="/somewhere/resources"
      source "${ROOT}/tools/tasks.sh"
      buildIvyPack
   ) > /dev/null 2>&1 && echo built || echo failed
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

installFakes
RUNS="${ROOT}/Emscripten/InterimAppEmscripten/html/runs"
IVY="${ROOT}/tools/ivy-pack"
INITIALISE="/somewhere/resources/restricted ${RUNS} ${IVY}/initialise.room.json ${IVY}/initialise.operator"
ENROL="/somewhere/resources/restricted ${RUNS} ${IVY}/enrol.room.json ${IVY}/enrol.operator"

answer 0 0
assertEquals "built" "$(buildPack)" "buildIvyPack builds the pack of the file server Ivy"
assertEquals "-s -C ${ROOT}/cpp/InterimTools" "$(cat "${SANDBOX}/make-arguments")" "buildIvyPack builds room-operator first"
assertEquals "${INITIALISE}
${ENROL}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack has IFS initialise the pack and then an operator enrol its users"

answer 0 1
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when room-operator does"
assertEquals "${INITIALISE}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack enrols no user in a pack that was not initialised"

answer 2 0
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when room-operator does not compile"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack runs no Alto when room-operator does not compile"

exit "${FAILURES}"
