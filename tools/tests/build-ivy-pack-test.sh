#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"
RESOURCES_FOLDER="${SANDBOX}/resources"
PACK="${RESOURCES_FOLDER}/restricted/disks/trident/ivy.dsk300"
PACK_IN_PROGRESS="${RESOURCES_FOLDER}/restricted/disks/trident/ivy-in-progress.dsk300"
POPPY_HELP_INDEX_IN_WORDS_OF_THE_PACK='<\024oPpp>yoPpp.yeHpl!+\0001'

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
script="\$(basename "\$3" .operator)"
echo "Ivy after \${script}" > "${PACK_IN_PROGRESS}"
if [ "\${script}" = "\$(cat "${SANDBOX}/script-that-fails")" ]; then exit 1; fi
if [ "\${script}" = "store-poppy" ] && [ ! -e "${SANDBOX}/ivy-refuses-files" ]; then
   printf '${POPPY_HELP_INDEX_IN_WORDS_OF_THE_PACK}' >> "${PACK_IN_PROGRESS}"
fi
SCRIPT
   chmod +x "${FAKE_BIN}/make" "${FAKE_TOOLS}/room-operator"
}

answer() {
   echo "$1" > "${SANDBOX}/make-status"
   echo "$2" > "${SANDBOX}/script-that-fails"
   rm -f "${SANDBOX}/make-arguments" "${SANDBOX}/ivy-refuses-files"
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

installFakes
IVY="${ROOT}/tools/ivy-pack"
INITIALISE="${RESOURCES_FOLDER}/restricted ${IVY}/initialise.room.json ${IVY}/initialise.operator"
ENROL="${RESOURCES_FOLDER}/restricted ${IVY}/enrol.room.json ${IVY}/enrol.operator"

STORE_POPPY="${RESOURCES_FOLDER}/restricted ${IVY}/store-poppy.room.json ${IVY}/store-poppy.operator"

answer 0 none
assertEquals "built" "$(buildPack)" "buildIvyPack builds the pack of the file server Ivy"
assertEquals "-s -C ${ROOT}/cpp/InterimTools BUILD_DIR=${FAKE_TOOLS}" "$(cat "${SANDBOX}/make-arguments")" "buildIvyPack builds room-operator first"
assertEquals "${INITIALISE}
${ENROL}
${STORE_POPPY}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack has IFS initialise the pack, an operator enrol its users and another store the documents of Poppy"

assertEquals "- Building the pack of Ivy takes from 10 to 20 minutes, once
- 1 of 3: TFU certifies a blank T-300 and IFS makes its file system
- 2 of 3: an operator enrols Alan and Adele and starts the mail
- 3 of 3: an operator stores the documents of Poppy
- resources/restricted/disks/trident/ivy.dsk300 is ready" "$(cat "${SANDBOX}/output")" "buildIvyPack says how long it takes before it starts, and which of its three parts it is at"

assertEquals "ivy.dsk300" "$(ls "${PACK%/*}")" "buildIvyPack leaves the pack alone in its folder: serve-page compresses it as it sends it"

COMPLETE_PACK="$(cksum < "${PACK}")"
answer 0 none
assertEquals "built" "$(buildPack)" "buildIvyPack is content with a pack that has all"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack runs no Alto when the pack has all"
assertEquals "${COMPLETE_PACK}" "$(cksum < "${PACK}")" "buildIvyPack leaves a pack that has all as it is"
assertEquals "- resources/restricted/disks/trident/ivy.dsk300 is ready" "$(cat "${SANDBOX}/output")" "buildIvyPack says that a pack that has all is ready"

echo "Ivy with the mail" > "${PACK}"
answer 0 store-poppy
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when the documents of Poppy cannot be stored"
assertEquals "Ivy with the mail" "$(cat "${PACK}")" "buildIvyPack leaves the pack as it was when the documents of Poppy cannot be stored"
assertEquals "ivy.dsk300" "$(ls "${PACK%/*}")" "buildIvyPack leaves no pack in progress when it fails"

answer 0 none
touch "${SANDBOX}/ivy-refuses-files"
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when Ivy ends without the documents of Poppy"
assertEquals "Ivy with the mail" "$(cat "${PACK}")" "buildIvyPack leaves the pack as it was when Ivy ends without the documents of Poppy"
assertContains "$(cat "${SANDBOX}/output")" "- Ivy did not take the documents of Poppy" "buildIvyPack says that Ivy ends without the documents of Poppy"

answer 0 none
assertEquals "built" "$(buildPack)" "buildIvyPack completes a pack made before it had the documents of Poppy"
assertEquals "${STORE_POPPY}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack neither initialises again a pack that is there nor enrols its users"
assertEquals "- Adding the documents of Poppy to the pack of Ivy takes about 5 minutes, once
- resources/restricted/disks/trident/ivy.dsk300 is ready" "$(cat "${SANDBOX}/output")" "buildIvyPack says how long completing a pack takes"

rm "${PACK}"
answer 0 initialise
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when room-operator does"
assertEquals "${INITIALISE}" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack enrols no user in a pack that was not initialised"

answer 0 enrol
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when the users cannot be enrolled"
assertEquals "" "$(ls "${PACK%/*}")" "buildIvyPack leaves no pack without its users"

answer 2 none
assertEquals "failed" "$(buildPack)" "buildIvyPack fails when room-operator does not compile"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildIvyPack runs no Alto when room-operator does not compile"

exit "${FAILURES}"
