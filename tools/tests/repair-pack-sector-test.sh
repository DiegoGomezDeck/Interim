#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"

trap 'rm -rf "${SANDBOX}"' EXIT

bytes() {
   printf "$(printf '\\x%s' "$@")"
}

filler() {
   head -c "$1" /dev/zero | LC_ALL=C tr '\0' '\252'
}

SECTOR_BYTES=534
BYTES_BEFORE_DATA=22

{ filler "${SECTOR_BYTES}"; filler "${BYTES_BEFORE_DATA}"; bytes 11 11 22 22 33 33 44 44; filler 504; } > "${SANDBOX}/damaged.dsk"
{ filler "${SECTOR_BYTES}"; filler "${BYTES_BEFORE_DATA}"; bytes 34 12 2a 02 34 02 44 44; filler 504; } > "${SANDBOX}/expected.dsk"
bytes 00 00 12 34 02 1c 02 26 99 99 > "${SANDBOX}/another.run"
cp "${SANDBOX}/damaged.dsk" "${SANDBOX}/original.dsk"

"${ROOT}/tools/repair-pack-sector" "${SANDBOX}/damaged.dsk" "${SANDBOX}/repaired.dsk" 1 "${SANDBOX}/another.run" 1 3 1034=1052 1046=1064

assertEquals "" "$(cmp "${SANDBOX}/expected.dsk" "${SANDBOX}/repaired.dsk" 2>&1)" \
   "repair-pack-sector writes over the first words of a sector's data those of another version of the file, low byte first as the pack has them, with the static addresses that moved, in octal, changed to the ones of the pack's version"
assertEquals "" "$(cmp "${SANDBOX}/original.dsk" "${SANDBOX}/damaged.dsk" 2>&1)" "repair-pack-sector leaves the damaged pack as it is"

STATUS=0
"${ROOT}/tools/repair-pack-sector" "${SANDBOX}/damaged.dsk" "${SANDBOX}/short.dsk" 1 "${SANDBOX}/another.run" 4 3 2> /dev/null || STATUS=$?
assertFails "${STATUS}" "repair-pack-sector fails when the other version of the file has not all the words"

[ "${FAILURES}" -eq 0 ]
