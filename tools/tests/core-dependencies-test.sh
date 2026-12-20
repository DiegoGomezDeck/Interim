#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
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

includesOf() {
   local from="$1" to="$2"
   git -C "${ROOT}" grep -n -e "#include \"${to}/" -- "cpp/Interim/${from}/" || true
}

report "$(includesOf memory cpu)" "memory/ includes nothing from cpu/, which includes memory/"
report "$(includesOf words snapshot)" "words/ includes nothing from snapshot/, which includes words/"

[ "${FAILURES}" -eq 0 ]
