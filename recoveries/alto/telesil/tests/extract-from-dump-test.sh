#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SANDBOX="$(mktemp -d)"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

assertEquals() {
   if [ "$1" == "$2" ]; then
      echo "ok: $3"
   else
      echo "FAILED: $3: expected '$1', got '$2'"
      FAILURES=1
   fi
}

name()    { printf '\377\000\000%s\000' "$1"; }
date1977() { printf '\373\000\000\000\000\000\000'; }
data()    { printf '\376\000%b\000\000%s' "\\0$(printf '%o' "${#1}")" "$1"; }
end()     { printf '\374'; }

extract() {
   "${ROOT}/extract-from-dump.py" "${SANDBOX}/two.dm" "$1" "${SANDBOX}/$1" 2> "${SANDBOX}/errors"
}

{ name "First.telesil"; date1977; data "one "; data "two"; name "Second.telesil"; data "three"; end; } > "${SANDBOX}/two.dm"

extract "First.telesil"
assertEquals "one two" "$(cat "${SANDBOX}/First.telesil")" "extract-from-dump joins the blocks of a file"
extract "Second.telesil"
assertEquals "three" "$(cat "${SANDBOX}/Second.telesil")" "extract-from-dump finds a file after another one"
extract "Third.telesil" && STATUS="found" || STATUS="failed"
assertEquals "failed" "${STATUS}" "extract-from-dump fails with a file that the dump does not have"
assertEquals "${SANDBOX}/two.dm has no Third.telesil" "$(cat "${SANDBOX}/errors")" "extract-from-dump says which file is not there"

exit "${FAILURES}"
