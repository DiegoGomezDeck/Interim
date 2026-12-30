#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"
RESOURCES_FOLDER="${SANDBOX}/resources"
PACK="${RESOURCES_FOLDER}/restricted/disks/diablo/bounce.dsk"
PACK_IN_PROGRESS="${RESOURCES_FOLDER}/restricted/disks/diablo/bounce-in-progress.dsk"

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
   printf '%s\n' "bounce.c" "$3" > "${SANDBOX}/files-of-the-pack"
   : > "${SANDBOX}/room-operator-arguments"
}

buildPack() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      export INTERIM_RESOURCES="${RESOURCES_FOLDER}"
      source "${ROOT}/tools/tasks.sh"
      buildBouncePack
   ) > "${SANDBOX}/output" 2>/dev/null && echo built || echo failed
}

installFakes
BOUNCE="${ROOT}/tools/bounce-pack"

answer 0 0 "bounce.RUN"
assertEquals "built" "$(buildPack)" "buildBouncePack builds the pack of BOUNCE"
assertEquals "${ROOT}/resources ${RESOURCES_FOLDER}/restricted ${BOUNCE}/compile.room.json ${BOUNCE}/compile.operator" "$(cat "${SANDBOX}/room-operator-arguments")" "buildBouncePack has an operator compile BOUNCE on an Alto"
assertEquals "- Compiling BOUNCE on an Alto takes from 1 to 5 minutes, once
- resources/restricted/disks/diablo/bounce.dsk is ready" "$(cat "${SANDBOX}/output")" "buildBouncePack says how long it takes before it starts"
assertEquals "bounce.dsk" "$(ls "${PACK%/*}")" "buildBouncePack leaves the pack alone in its folder"

answer 0 0 "bounce.RUN"
assertEquals "built" "$(buildPack)" "buildBouncePack is content with the pack it built before"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildBouncePack runs no Alto when the pack is there"

rm "${PACK}"
answer 0 0 "bounce.BR"
assertEquals "failed" "$(buildPack)" "buildBouncePack fails when the Alto ends without bounce.RUN"
assertContains "$(cat "${SANDBOX}/output")" "- The Alto ended without bounce.RUN" "buildBouncePack says that the Alto ended without bounce.RUN"
assertEquals "" "$(ls "${PACK%/*}")" "buildBouncePack leaves no pack without bounce.RUN"

answer 0 1 "bounce.RUN"
assertEquals "failed" "$(buildPack)" "buildBouncePack fails when room-operator does"
assertEquals "" "$(ls "${PACK%/*}")" "buildBouncePack leaves no pack in progress when it fails"

answer 2 0 "bounce.RUN"
assertEquals "failed" "$(buildPack)" "buildBouncePack fails when room-operator does not compile"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildBouncePack runs no Alto when room-operator does not compile"

exit "${FAILURES}"
