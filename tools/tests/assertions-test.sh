#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"

outputAndFailuresOf() {
   (
      FAILURES=0
      "$@"
      echo "failures: ${FAILURES}"
   ) 2>&1
}

assertEquals "ok: a rule
failures: 0" "$(outputAndFailuresOf assertEquals same same "a rule")" \
   "assertEquals says ok when the actual text is the expected one"
assertEquals "FAILED: a rule
   expected: one
   actual:   two
failures: 1" "$(outputAndFailuresOf assertEquals one two "a rule")" \
   "assertEquals shows the expected and the actual text, and counts a failure, when they differ"

assertEquals "ok: a rule
failures: 0" "$(outputAndFailuresOf assertContains "$(printf 'first\n-second')" "-second" "a rule")" \
   "assertContains says ok when the text has the expected line"
assertEquals "FAILED: a rule
   expected the line \"sec\" in: second
failures: 1" "$(outputAndFailuresOf assertContains second sec "a rule")" \
   "assertContains counts a failure when no whole line of the text is the expected one"

assertEquals "ok: a rule
failures: 0" "$(outputAndFailuresOf assertFails 2 "a rule")" \
   "assertFails says ok when the status is not 0"
assertEquals "FAILED: a rule
   expected a failure, got status 0
failures: 1" "$(outputAndFailuresOf assertFails 0 "a rule")" \
   "assertFails counts a failure when the status is 0"

assertEquals "ok: a rule
failures: 0" "$(outputAndFailuresOf assertMissing "${TESTS_HOME}/no-such-file" "a rule")" \
   "assertMissing says ok when the file does not exist"
assertEquals "FAILED: a rule
   expected no ${TESTS_HOME}
failures: 1" "$(outputAndFailuresOf assertMissing "${TESTS_HOME}" "a rule")" \
   "assertMissing counts a failure when the file exists"

assertEquals "ok: a rule
failures: 0" "$(outputAndFailuresOf assertNothingFound "" "a rule")" \
   "assertNothingFound says ok when nothing was found"
assertEquals "FAILED: a rule
   1
   2
   3
   4
   5
failures: 1" "$(outputAndFailuresOf assertNothingFound "$(printf '%s\n' 1 2 3 4 5 6)" "a rule")" \
   "assertNothingFound shows the first five lines of what it found and counts a failure"

[ "${FAILURES}" -eq 0 ]
