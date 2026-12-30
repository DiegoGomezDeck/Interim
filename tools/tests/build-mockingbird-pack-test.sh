#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"
RESOURCES_FOLDER="${SANDBOX}/resources"
PACK="${RESOURCES_FOLDER}/restricted/disks/diablo/mockingbird.dsk44"
PACK_IN_PROGRESS="${RESOURCES_FOLDER}/restricted/disks/diablo/mockingbird-in-progress.dsk44"

trap 'rm -rf "${SANDBOX}"' EXIT

installFakes() {
   mkdir -p "${FAKE_BIN}" "${FAKE_TOOLS}" "${PACK%/*}"
   cat > "${FAKE_BIN}/make" <<SCRIPT
#!/bin/bash
exit "\$(cat "${SANDBOX}/make-status")"
SCRIPT
   cat > "${FAKE_TOOLS}/room-operator" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$*" >> "${SANDBOX}/room-operator-arguments"
cp "${SANDBOX}/files-of-the-pack" "${PACK_IN_PROGRESS}"
exit "\$(cat "${SANDBOX}/room-operator-status")"
SCRIPT
   cat > "${FAKE_TOOLS}/dsk-ls" <<'SCRIPT'
#!/bin/bash
cat "$1"
SCRIPT
   chmod +x "${FAKE_BIN}/make" "${FAKE_TOOLS}/room-operator" "${FAKE_TOOLS}/dsk-ls"
}

answer() {
   echo "$1" > "${SANDBOX}/make-status"
   echo "$2" > "${SANDBOX}/room-operator-status"
   printf '%s\n' "music.config" "$3" > "${SANDBOX}/files-of-the-pack"
   : > "${SANDBOX}/room-operator-arguments"
}

buildPack() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      export INTERIM_RESOURCES="${RESOURCES_FOLDER}"
      source "${ROOT}/tools/tasks.sh"
      buildMockingbirdPack
   ) > "${SANDBOX}/output" 2>/dev/null && echo built || echo failed
}

installFakes
MOCKINGBIRD="${ROOT}/tools/mockingbird-pack"

answer 0 0 "music.bcd"
assertEquals "built" "$(buildPack)" "buildMockingbirdPack builds the pack of Mockingbird"
assertEquals "${ROOT}/resources ${RESOURCES_FOLDER}/restricted ${MOCKINGBIRD}/compile.room.json ${MOCKINGBIRD}/compile.operator" "$(cat "${SANDBOX}/room-operator-arguments")" "buildMockingbirdPack has an operator compile Mockingbird on an Alto"
assertEquals "- Compiling Mockingbird on an Alto takes from 15 to 30 minutes, once
- resources/restricted/disks/diablo/mockingbird.dsk44 is ready" "$(cat "${SANDBOX}/output")" "buildMockingbirdPack says how long it takes before it starts"
assertEquals "mockingbird.dsk44" "$(ls "${PACK%/*}")" "buildMockingbirdPack leaves the pack alone in its folder"

answer 0 0 "music.bcd"
assertEquals "built" "$(buildPack)" "buildMockingbirdPack is content with the pack it built before"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildMockingbirdPack runs no Alto when the pack is there"

rm "${PACK}"
answer 0 0 "music.errlog"
assertEquals "failed" "$(buildPack)" "buildMockingbirdPack fails when the Alto ends without music.bcd"
assertContains "$(cat "${SANDBOX}/output")" "- The Alto ended without music.bcd" "buildMockingbirdPack says that the Alto ended without music.bcd"
assertEquals "" "$(ls "${PACK%/*}")" "buildMockingbirdPack leaves no pack without music.bcd"

answer 0 1 "music.bcd"
assertEquals "failed" "$(buildPack)" "buildMockingbirdPack fails when room-operator does"
assertEquals "" "$(ls "${PACK%/*}")" "buildMockingbirdPack leaves no pack in progress when it fails"

answer 2 0 "music.bcd"
assertEquals "failed" "$(buildPack)" "buildMockingbirdPack fails when room-operator does not compile"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildMockingbirdPack runs no Alto when room-operator does not compile"

exit "${FAILURES}"
