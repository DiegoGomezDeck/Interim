#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
DUMP="${SANDBOX}/programs.dm"
EXTRACTED="${SANDBOX}/extracted"

trap 'rm -rf "${SANDBOX}"' EXIT

extract() {
   rm -f "${EXTRACTED}"
   "${ROOT}/tools/extract-from-dump" "${DUMP}" "$1" "${EXTRACTED}" 2>&1
}

NAME='\377\0\0'
DATE='\373\0\1\0\2\0\0'
DATA='\376'
ERROR='\375'
END='\374'

printf "${NAME}Fred.Run\0${DATE}${DATA}\0\3\1\2one${DATA}\0\4\1\2 two${NAME}Menu1.Fred\0${DATA}\0\4\1\2menu${END}" > "${DUMP}"

extract Fred.Run
assertEquals "one two" "$(cat "${EXTRACTED}" 2>&1)" "extract-from-dump writes the data blocks of a file of an Alto dump, one after the other, without its date"

extract menu1.fred
assertEquals "menu" "$(cat "${EXTRACTED}" 2>&1)" "extract-from-dump finds a file whatever the case of its name, as the Alto does"

STATUS=0
OUTPUT="$(extract Draw.Run)" || STATUS=$?
assertFails "${STATUS}" "extract-from-dump fails when the dump does not have the file"
assertContains "${OUTPUT}" "${DUMP} has no Draw.Run" "extract-from-dump names the file that the dump does not have"

printf "${NAME}Fred.Run\0${ERROR}${END}" > "${DUMP}"
STATUS=0
OUTPUT="$(extract Fred.Run)" || STATUS=$?
assertFails "${STATUS}" "extract-from-dump fails with a dump that has a block of another type, such as the one that marks an error"
assertContains "${OUTPUT}" "${DUMP} has a block of type 375 at byte 12" "extract-from-dump tells the type and the place of the block it does not know"

[ "${FAILURES}" -eq 0 ]
