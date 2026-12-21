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

acceptanceTestFilesOutOfTheSuite() {
   local file
   for file in $(grep -rl -e '^TEST_CASE(' "${TESTS_SOURCES}/acceptance"); do
      if ! grep -qx -e 'TEST_SUITE_BEGIN("acceptance");' "${file}" || ! grep -qx -e 'TEST_SUITE_END();' "${file}"; then
         echo "${file}"
      fi
   done
}

assertEquals "" "$(acceptanceTestFilesOutOfTheSuite)" \
   "every acceptance test file puts its test cases in doctest's acceptance suite"

assertEquals "" "$(grep -rl --exclude-dir=acceptance -e 'TEST_SUITE' "${TESTS_SOURCES}" || true)" \
   "the unit test files declare no suite, so they are what the acceptance suite excludes"

longAcceptanceSuiteOfTheTests() {
   sed -n -e 's/^ *static constexpr const char\* SUITE *= "\(.*\)";$/\1/p' "${TESTS_SOURCES}/acceptance/LongAcceptanceTests.hpp"
}

assertEquals "$(longAcceptanceSuiteOfTheTests)" "$(source "${TESTS_HOME}/../tasks.sh" && echo "${LONG_ACCEPTANCE_SUITE}")" \
   "the tasks start first the test cases of the long acceptance suite that LongAcceptanceTests::SUITE names"

[ "${FAILURES}" -eq 0 ]
