#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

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

assertFails() {
   local status="$1" test="$2"
   if [ "${status}" -ne 0 ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   expected a failure, got status 0"
      FAILURES=$((FAILURES + 1))
   fi
}

words() {
   local word
   for word in "$@"; do
      printf "\\x${word:0:2}\\x${word:2:2}"
   done
}

hexOf() {
   od -An -v -tx1 "$1" | tr -d ' \n'
}

TWO_DRIVE_PARAMS="0007 0003 000a 0196 0002 000c 0002"
ONE_DRIVE_PARAMS="0007 0003 000a 0196 0002 000c 0001"
DRIVE0_PAGE="000e 0006 0000 0008 0000 0000 0000 0001 0064 0000 0001 0008 1234 5678"
DRIVE1_PAGE="000e 0006 0000 100a 0000 0000 0000 0001 0065 0000 0001 0018 abcd ef01"
DRIVE1_FREE_PAGE="000c 0006 0000 200a ffff ffff ffff 0000 0000 0000 0000 0000"
END_OF_TRANSFER="0002 0007"

words ${TWO_DRIVE_PARAMS} ${DRIVE0_PAGE} ${DRIVE1_PAGE} ${DRIVE1_FREE_PAGE} ${END_OF_TRANSFER} > "${SANDBOX}/two-drives.bfs"
words ${ONE_DRIVE_PARAMS} ${DRIVE0_PAGE} ${END_OF_TRANSFER} > "${SANDBOX}/expected-drive0.bfs"
words ${ONE_DRIVE_PARAMS} ${DRIVE1_PAGE} ${DRIVE1_FREE_PAGE} ${END_OF_TRANSFER} > "${SANDBOX}/expected-drive1.bfs"

"${ROOT}/tools/split-two-drive-copydisk" "${SANDBOX}/two-drives.bfs" "${SANDBOX}/drive0.bfs" "${SANDBOX}/drive1.bfs"

assertEquals "$(hexOf "${SANDBOX}/expected-drive0.bfs")" "$(hexOf "${SANDBOX}/drive0.bfs")" \
   "split-two-drive-copydisk writes the copydisk of drive 0: the disk parameters for one drive, the pages whose real address has no disk bit and the end of transfer"
assertEquals "$(hexOf "${SANDBOX}/expected-drive1.bfs")" "$(hexOf "${SANDBOX}/drive1.bfs")" \
   "split-two-drive-copydisk writes the copydisk of drive 1: the disk parameters for one drive, the pages whose real address has the disk bit, free ones too, and the end of transfer"

words ${TWO_DRIVE_PARAMS} 0000 0006 ${END_OF_TRANSFER} > "${SANDBOX}/no-words.bfs"
STATUS=0
"${ROOT}/tools/split-two-drive-copydisk" "${SANDBOX}/no-words.bfs" "${SANDBOX}/drive0.bfs" "${SANDBOX}/drive1.bfs" 2> /dev/null || STATUS=$?
assertFails "${STATUS}" "split-two-drive-copydisk fails on a record of no words, which a copydisk never has"

[ "${FAILURES}" -eq 0 ]
