#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
OLD_NAME="alto""[ _]\?alan"
FAILURES=0

report() {
   local found="$1" test="$2"
   if [ -z "${found}" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "${found}" | head -5 | sed -e 's/^/   /'
      FAILURES=$((FAILURES + 1))
   fi
}

report "$(git -C "${ROOT}" ls-files | grep -i -e "${OLD_NAME}" || true)" "no tracked path keeps the old name of the emulator"
report "$(git -C "${ROOT}" grep -I -i -l -e "${OLD_NAME}" || true)" "no tracked file keeps the old name of the emulator"

[ "${FAILURES}" -eq 0 ]
