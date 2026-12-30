#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"
RESOURCES_FOLDER="${SANDBOX}/resources"
PACK="${RESOURCES_FOLDER}/restricted/disks/diablo/straw.dsk44"
PACK_IN_PROGRESS="${RESOURCES_FOLDER}/restricted/disks/diablo/straw-in-progress.dsk44"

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
   printf '%s\n' "Straw.config" "$3" > "${SANDBOX}/files-of-the-pack"
   : > "${SANDBOX}/room-operator-arguments"
}

buildPack() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      export INTERIM_RESOURCES="${RESOURCES_FOLDER}"
      source "${ROOT}/tools/tasks.sh"
      buildStrawPack
   ) > "${SANDBOX}/output" 2>/dev/null && echo built || echo failed
}

installFakes
STRAW="${ROOT}/tools/straw-pack"

answer 0 0 "Straw.bcd"
assertEquals "built" "$(buildPack)" "buildStrawPack builds the pack of Straw"
assertEquals "${ROOT}/resources ${RESOURCES_FOLDER}/restricted ${STRAW}/compile.room.json ${STRAW}/compile.operator" "$(cat "${SANDBOX}/room-operator-arguments")" "buildStrawPack has an operator compile Straw on an Alto"
assertEquals "- Compiling Straw on an Alto takes from 5 to 15 minutes, once
- resources/restricted/disks/diablo/straw.dsk44 is ready" "$(cat "${SANDBOX}/output")" "buildStrawPack says how long it takes before it starts"
assertEquals "straw.dsk44" "$(ls "${PACK%/*}")" "buildStrawPack leaves the pack alone in its folder"

answer 0 0 "Straw.bcd"
assertEquals "built" "$(buildPack)" "buildStrawPack is content with the pack it built before"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildStrawPack runs no Alto when the pack is there"

rm "${PACK}"
answer 0 0 "Straw.errlog"
assertEquals "failed" "$(buildPack)" "buildStrawPack fails when the Alto ends without Straw.bcd"
assertContains "$(cat "${SANDBOX}/output")" "- The Alto ended without Straw.bcd" "buildStrawPack says that the Alto ended without Straw.bcd"
assertEquals "" "$(ls "${PACK%/*}")" "buildStrawPack leaves no pack without Straw.bcd"

answer 0 1 "Straw.bcd"
assertEquals "failed" "$(buildPack)" "buildStrawPack fails when room-operator does"
assertEquals "" "$(ls "${PACK%/*}")" "buildStrawPack leaves no pack in progress when it fails"

answer 2 0 "Straw.bcd"
assertEquals "failed" "$(buildPack)" "buildStrawPack fails when room-operator does not compile"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildStrawPack runs no Alto when room-operator does not compile"

exit "${FAILURES}"
