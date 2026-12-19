#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
TESTS_SOURCES="${ROOT}/cpp/InterimTests/src"
FAILURES=0

assertEquals() {
   local expected="$1" actual="$2" test="$3"
   if [ "${actual}" == "${expected}" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   expected: ${expected}"
      echo "   actual:   ${actual}"
      FAILURES=$((FAILURES + 1))
   fi
}

assertEquals "" "$(grep -rl -e '#include "acceptance/' "${TESTS_SOURCES}/host" || true)" \
   "the host's unit tests include nothing from the acceptance tests, so they run on fakes and no real PROM"

[ "${FAILURES}" -eq 0 ]
