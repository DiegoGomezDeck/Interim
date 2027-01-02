#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"
RESOURCES_FOLDER="${SANDBOX}/resources"
PACK="${RESOURCES_FOLDER}/restricted/disks/diablo/wopr.dsk"
PACK_IN_PROGRESS="${RESOURCES_FOLDER}/restricted/disks/diablo/wopr-in-progress.dsk"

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
   printf '%s\n' "wopr.c" "$3" > "${SANDBOX}/files-of-the-pack"
   : > "${SANDBOX}/room-operator-arguments"
}

buildPack() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      export INTERIM_RESOURCES="${RESOURCES_FOLDER}"
      source "${ROOT}/tools/tasks.sh"
      buildWOPRPack
   ) > "${SANDBOX}/output" 2>/dev/null && echo built || echo failed
}

installFakes
WOPR="${ROOT}/tools/wopr-pack"

answer 0 0 "wopr.RUN"
assertEquals "built" "$(buildPack)" "buildWOPRPack builds the pack of WOPR"
assertEquals "${ROOT}/resources ${RESOURCES_FOLDER}/restricted ${WOPR}/compile.room.json ${WOPR}/compile.operator" "$(cat "${SANDBOX}/room-operator-arguments")" "buildWOPRPack has an operator compile WOPR on an Alto"
assertEquals "- Compiling WOPR on an Alto takes from 1 to 5 minutes, once
- resources/restricted/disks/diablo/wopr.dsk is ready" "$(cat "${SANDBOX}/output")" "buildWOPRPack says how long it takes before it starts"
assertEquals "wopr.dsk" "$(ls "${PACK%/*}")" "buildWOPRPack leaves the pack alone in its folder"

answer 0 0 "wopr.RUN"
assertEquals "built" "$(buildPack)" "buildWOPRPack is content with the pack it built before"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildWOPRPack runs no Alto when the pack is there"

rm "${PACK}"
answer 0 0 "wopr.BR"
assertEquals "failed" "$(buildPack)" "buildWOPRPack fails when the Alto ends without wopr.RUN"
assertContains "$(cat "${SANDBOX}/output")" "- The Alto ended without wopr.RUN" "buildWOPRPack says that the Alto ended without wopr.RUN"
assertEquals "" "$(ls "${PACK%/*}")" "buildWOPRPack leaves no pack without wopr.RUN"

answer 0 1 "wopr.RUN"
assertEquals "failed" "$(buildPack)" "buildWOPRPack fails when room-operator does"
assertEquals "" "$(ls "${PACK%/*}")" "buildWOPRPack leaves no pack in progress when it fails"

answer 2 0 "wopr.RUN"
assertEquals "failed" "$(buildPack)" "buildWOPRPack fails when room-operator does not compile"
assertEquals "" "$(cat "${SANDBOX}/room-operator-arguments")" "buildWOPRPack runs no Alto when room-operator does not compile"

exit "${FAILURES}"
