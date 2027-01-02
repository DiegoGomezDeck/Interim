#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
TESTS_SOURCES="${ROOT}/cpp/InterimTests/src"

assertEquals "" "$(grep -rl --exclude-dir=acceptance -e '#include "acceptance/' "${TESTS_SOURCES}" || true)" \
   "the unit tests include nothing from the acceptance tests, so they run on fakes and no real PROM"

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

assertEquals "HelpTextsTest.cpp
MicrocodeMemoryRefreshTest.cpp
MicrocodeROMTest.cpp
PackOriginsTest.cpp
WebRoomsTest.cpp
WebRunsTest.cpp" "$(cd "${TESTS_SOURCES}/demos" 2> /dev/null && ls *Test.cpp)" \
   "the tests of the committed runs, rooms, help texts and PROM images of our own, which need no Xerox ROM nor disk, are unit tests, so GitHub runs them too"

longAcceptanceSuiteOfTheTests() {
   sed -n -e 's/^ *static constexpr const char\* SUITE *= "\(.*\)";$/\1/p' "${TESTS_SOURCES}/acceptance/LongAcceptanceTests.hpp"
}

assertEquals "$(longAcceptanceSuiteOfTheTests)" "$(source "${TESTS_HOME}/../tasks.sh" && echo "${LONG_ACCEPTANCE_SUITE}")" \
   "the tasks start first the test cases of the long acceptance suite that LongAcceptanceTests::SUITE names"

conditionalTestCasesOutOfTheLongSuite() {
   grep -rh -e '^TEST_CASE(.*skip([A-Z_]*SKIPPED)' "${TESTS_SOURCES}/acceptance" | grep -v -F -e 'test_suite(LongAcceptanceTests::SUITE)' || true
}

assertEquals "" "$(conditionalTestCasesOutOfTheLongSuite)" \
   "every test case that runs only with INTERIM_LONG_TESTS is in the long acceptance suite, so the tasks start it first"

[ "${FAILURES}" -eq 0 ]
