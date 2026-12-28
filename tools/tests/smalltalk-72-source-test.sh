#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
LISTING="${SANDBOX}/listing.txt"
SOURCE="${SANDBOX}/source.st"

trap 'rm -rf "${SANDBOX}"' EXIT

sourceOf() {
   printf '%s\n' "$1" > "${LISTING}"
   rm -f "${SOURCE}"
   "${ROOT}/tools/smalltalk-72-source" "${LISTING}" "${SOURCE}" 2>&1
}

written() {
   perl -0777 -pe 's/([^ -~])/sprintf("<%o>", ord($1))/ge' "${SOURCE}" 2>&1
}

sourceOf '3 + 4'
assertEquals '3 + 4<36><15><15>' "$(written)" "smalltalk-72-source ends an expression with the character that runs it"

sourceOf '☞x ← ‾25. x ≥ y⇒(⇑x) x ≠ y⇒(☺ go ⦂). ◁draw'
assertEquals '"x _ <25>25. x <32> y?(!x) x <16> y?(@ go <3>). %draw<36><15><15>' "$(written)" "smalltalk-72-source writes each sign of the listing as the character that the Alto shows with it"

sourceOf "set's next"
assertEquals 'set<23> next<36><15><15>' "$(written)" "smalltalk-72-source writes 's as the one character that Smalltalk-72 reads"

sourceOf 'to first (

   isnew⇒(1)
)

to second (2)'
assertEquals 'to first (<15><15>   isnew?(1)<15>)<36><15><15>to second (2)<36><15><15>' "$(written)" "smalltalk-72-source starts another definition after a blank line, and not at one inside a definition, whose next line is indented"

STATUS=0
OUTPUT="$(sourceOf 'x ÷ y')" || STATUS=$?
assertFails "${STATUS}" "smalltalk-72-source fails with a sign that it does not know"
assertContains "${OUTPUT}" "${LISTING} has ÷, which is not a character of Smalltalk-72" "smalltalk-72-source names the sign that it does not know"
assertMissing "${SOURCE}" "smalltalk-72-source writes nothing when it fails"

exit "${FAILURES}"
