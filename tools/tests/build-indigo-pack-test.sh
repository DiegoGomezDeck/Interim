#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"
RESOURCES_FOLDER="${SANDBOX}/resources"
PACK="${RESOURCES_FOLDER}/restricted/disks/trident/indigo.dsk300"
PACK_IN_PROGRESS="${RESOURCES_FOLDER}/restricted/disks/trident/indigo-in-progress.dsk300"
LAST_PROGRAM_IN_WORDS_OF_THE_PACK='<\030lAotoFtn>srAorsw01a.!l\0001'

trap 'rm -rf "${SANDBOX}"' EXIT

installFakes() {
   mkdir -p "${FAKE_BIN}" "${FAKE_TOOLS}" "${PACK%/*}"
   cat > "${FAKE_BIN}/make" <<SCRIPT
#!/bin/bash
echo "clang++ -c room-operator.cpp"
exit "\$(cat "${SANDBOX}/make-status")"
SCRIPT
   cat > "${FAKE_TOOLS}/room-operator" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$*" >> "${SANDBOX}/room-operator-arguments"
script="\$(basename "\$4" .operator)"
echo "Indigo after \${script}" > "${PACK_IN_PROGRESS}"
if [ "\${script}" = "\$(cat "${SANDBOX}/script-that-fails")" ]; then exit 1; fi
if [ "\${script}" = "store-programs" ] && [ ! -e "${SANDBOX}/indigo-refuses-files" ]; then
   printf '${LAST_PROGRAM_IN_WORDS_OF_THE_PACK}' >> "${PACK_IN_PROGRESS}"
fi
SCRIPT
   chmod +x "${FAKE_BIN}/make" "${FAKE_TOOLS}/room-operator"
}

answer() {
   echo "$1" > "${SANDBOX}/make-status"
   echo "$2" > "${SANDBOX}/script-that-fails"
   rm -f "${SANDBOX}/indigo-refuses-files" "${PACK}"
   : > "${SANDBOX}/room-operator-arguments"
}

buildPack() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      export INTERIM_RESOURCES="${RESOURCES_FOLDER}"
      source "${ROOT}/tools/tasks.sh"
      buildIndigoPack
   ) > "${SANDBOX}/output" 2>/dev/null && echo built || echo failed
}

installFakes
INDIGO="${ROOT}/tools/indigo-pack"
INITIALISE="${ROOT}/resources ${RESOURCES_FOLDER}/restricted ${INDIGO}/initialise.room.json ${INDIGO}/initialise.operator"
STORE="${ROOT}/resources ${RESOURCES_FOLDER}/restricted ${INDIGO}/store-programs.room.json ${INDIGO}/store-programs.operator"

answer 0 none
assertEquals "built" "$(buildPack)" "buildIndigoPack builds the pack of the file server Indigo"
assertEquals "${INITIALISE}
${STORE}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIndigoPack has IFS initialise the pack and an operator store the programs of a new disk"
assertEquals "- Building the pack of Indigo takes from 5 to 20 minutes, once
- 1 of 2: TFU certifies a blank T-300 and IFS makes its file system
- 2 of 2: an operator stores the programs of a new disk
- resources/restricted/disks/trident/indigo.dsk300 is ready" "$(cat "${SANDBOX}/output")" "buildIndigoPack says how long it takes before it starts, and which of its two parts it is at"
assertEquals "indigo.dsk300" "$(ls "${PACK%/*}")" "buildIndigoPack leaves the pack alone in its folder"

: > "${SANDBOX}/room-operator-arguments"
assertEquals "built" "$(buildPack)" "buildIndigoPack is content with a pack that is there"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIndigoPack runs no Alto when the pack is there"

answer 0 initialise
assertEquals "failed" "$(buildPack)" "buildIndigoPack fails when the pack cannot be initialised"
assertEquals "${INITIALISE}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIndigoPack stores nothing in a pack that was not initialised"
assertEquals "" "$(ls "${PACK%/*}")" "buildIndigoPack leaves no pack that was not initialised"

answer 0 store-programs
assertEquals "failed" "$(buildPack)" "buildIndigoPack fails when the programs cannot be stored"
assertEquals "" "$(ls "${PACK%/*}")" "buildIndigoPack leaves no pack without its programs"

answer 0 none
touch "${SANDBOX}/indigo-refuses-files"
assertEquals "failed" "$(buildPack)" "buildIndigoPack fails when Indigo ends without the programs"
assertContains "$(cat "${SANDBOX}/output")" "- Indigo did not take the programs of a new disk" "buildIndigoPack says that Indigo ends without the programs"
assertEquals "" "$(ls "${PACK%/*}")" "buildIndigoPack leaves no pack that did not take the programs"

answer 2 none
assertEquals "failed" "$(buildPack)" "buildIndigoPack fails when room-operator does not compile"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIndigoPack runs no Alto when room-operator does not compile"

exit "${FAILURES}"
