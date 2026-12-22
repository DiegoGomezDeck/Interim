#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
FAKE_BROWNIELIBS="$(mktemp -d)"
RECORDED_ARGUMENTS="${FAKE_BROWNIELIBS}/arguments"

trap 'rm -rf "${FAKE_BROWNIELIBS}"' EXIT

installRecordingFormatter() {
   mkdir -p "${FAKE_BROWNIELIBS}/scripts"
   cat > "${FAKE_BROWNIELIBS}/scripts/format-java.sh" <<SCRIPT
#!/bin/bash
echo "\$*" >> "${RECORDED_ARGUMENTS}"
SCRIPT
   chmod +x "${FAKE_BROWNIELIBS}/scripts/format-java.sh"
}

runTask() {
   rm -f "${RECORDED_ARGUMENTS}"
   (
      export BROWNIELIBS_HOME="${FAKE_BROWNIELIBS}"
      source "${TESTS_HOME}/../tasks.sh"
      "$@"
   )
}

assertFormatterCalledWith() {
   local expected="$1" test="$2"
   local actual
   actual="$(cat "${RECORDED_ARGUMENTS}")"
   if [ "${actual}" == "${expected}" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   expected: ${expected}"
      echo "   actual:   ${actual}"
      FAILURES=$((FAILURES + 1))
   fi
}

installRecordingFormatter
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"

runTask formatJava
assertFormatterCalledWith "${ROOT}/java/InterimBabel/src" "formatJava without targets formats the hand-written Java"

runTask formatJava --check
assertFormatterCalledWith "--check ${ROOT}/java/InterimBabel/src" "formatJava --check without targets checks the hand-written Java"

runTask formatJava some/File.java
assertFormatterCalledWith "some/File.java" "formatJava with targets formats only those targets"

runTask formatJava --check some/folder
assertFormatterCalledWith "--check some/folder" "formatJava --check with targets checks only those targets"

runTask failIfJavaIsNotFormatted
assertFormatterCalledWith "--check ${ROOT}/java/InterimBabel/src" "failIfJavaIsNotFormatted checks the hand-written Java"

[ "${FAILURES}" -eq 0 ]
