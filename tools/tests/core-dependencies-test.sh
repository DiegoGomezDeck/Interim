#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"

includesOf() {
   local from="$1" to="$2"
   git -C "${ROOT}" grep -n -e "#include \"${to}/" -- "cpp/Interim/${from}/" || true
}

assertNothingFound "$(includesOf memory cpu)" "memory/ includes nothing from cpu/, which includes memory/"
assertNothingFound "$(includesOf words snapshot)" "words/ includes nothing from snapshot/, which includes words/"

[ "${FAILURES}" -eq 0 ]
