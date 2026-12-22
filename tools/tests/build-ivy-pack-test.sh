#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"
RESOURCES_FOLDER="${SANDBOX}/resources"
PACK="${RESOURCES_FOLDER}/restricted/disks/trident/ivy.dsk300"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

installFakes() {
   mkdir -p "${FAKE_BIN}" "${FAKE_TOOLS}" "${PACK%/*}"
   cat > "${FAKE_BIN}/make" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$*" > "${SANDBOX}/make-arguments"
echo "clang++ -c room-operator.cpp"
exit "\$(cat "${SANDBOX}/make-status")"
SCRIPT
   cat > "${FAKE_TOOLS}/room-operator" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$*" >> "${SANDBOX}/room-operator-arguments"
echo "Ivy after \$(wc -l < "${SANDBOX}/room-operator-arguments" | tr -d ' ') scripts" > "${PACK}"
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
      export INTERIM_RESOURCES="${RESOURCES_FOLDER}"
      source "${ROOT}/tools/tasks.sh"
      buildIvyPack
   ) > "${SANDBOX}/output" 2>/dev/null && echo built || echo failed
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
IVY="${ROOT}/tools/ivy-pack"
INITIALISE="${RESOURCES_FOLDER}/restricted ${IVY}/initialise.room.json ${IVY}/initialise.operator"
ENROL="${RESOURCES_FOLDER}/restricted ${IVY}/enrol.room.json ${IVY}/enrol.operator"

answer 0 0
assertEquals "built" "$(buildPack)" "buildIvyPack builds the pack of the file server Ivy"
assertEquals "-s -C ${ROOT}/cpp/InterimTools" "$(cat "${SANDBOX}/make-arguments")" "buildIvyPack builds room-operator first"
assertEquals "${INITIALISE}
${ENROL}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack has IFS initialise the pack and then an operator enrol its users"

assertEquals "- Building the pack of Ivy takes from 10 to 20 minutes, once
- 1 of 2: TFU certifies a blank T-300 and IFS makes its file system
- 2 of 2: an operator enrols Alan and Adele and starts the mail
- resources/restricted/disks/trident/ivy.dsk300 is ready" "$(cat "${SANDBOX}/output")" "buildIvyPack says how long it takes before it starts, and which of its two parts it is at"

assertEquals "Ivy after 2 scripts" "$( (gzip -dc < "${PACK}.gz") 2> /dev/null || true)" "buildIvyPack compresses the pack once it is ready, as the page of a serve-wasm already running fetches it"

answer 0 1
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when room-operator does"
assertEquals "${INITIALISE}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack enrols no user in a pack that was not initialised"

answer 2 0
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when room-operator does not compile"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack runs no Alto when room-operator does not compile"

exit "${FAILURES}"
