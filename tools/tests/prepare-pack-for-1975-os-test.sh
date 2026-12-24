#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"

trap 'rm -rf "${SANDBOX}"' EXIT

writePack() {
   python3 - "$@" <<'SCRIPT'
import sys

PAGE_BYTES  = 512
OTHER_FILES = 40
LAST_SERIAL = 1400

path, spare_word, free_page_map, last_serial, *missing = sys.argv[1:]


def big_endian(*words):
    return b''.join(word.to_bytes(2, 'big') for word in words)


def entry(kind, serial, spare, name):
    text = bytes([len(name)]) + name.encode()
    text += b'\0' * (len(text) % 2)
    return big_endian(kind << 10 | 6 + len(text) // 2, 0, serial, 1, spare, 7) + text


def sector(serial, page, data):
    words = [0, 0, 0, 0, 0, 0, len(data), page, 1, 0x8000 if serial == 100 else 0, serial]
    raw   = big_endian(*words) + data.ljust(PAGE_BYTES, b'?')
    return b''.join(raw[at + 1:at + 2] + raw[at:at + 1] for at in range(0, len(raw), 2))


def file(serial, contents):
    pages = [contents[at:at + PAGE_BYTES] for at in range(0, len(contents), PAGE_BYTES)]
    return [sector(serial, 0, b'leader')] + [sector(serial, number, page) for number, page in enumerate(pages, 1)]


spare     = int(spare_word)
names     = [(1, 101, 'DiskDescriptor.'), (1, 102, 'sys.stat.')] + [(1, 200 + n, 'file%d.' % n) for n in range(OTHER_FILES)]
directory = b''.join(entry(kind, serial, spare, name) for kind, serial, name in names if name not in missing)
directory += entry(0, 300, 9, 'deleted.')
new_map   = bytes(n % 251 for n in range(610))
old_map   = b'\xff' * 610
status    = big_endian(5) + (new_map if free_page_map == 'new' else old_map) + big_endian(0, int(last_serial), 77)
described = big_endian(1, 203, 2, 12, 0, LAST_SERIAL) + bytes(20) + new_map
sectors   = file(102, status)[::-1] + file(100, directory)[::-1] + file(101, described) + [sector(400, 1, b'another file')]

with open(path, 'wb') as pack:
    pack.write(b''.join(sectors))
SCRIPT
}

PACK="${SANDBOX}/pack.dsk"
writePack "${PACK}" 3 old 9
writePack "${SANDBOX}/expected.dsk" 0 new 1400

"${ROOT}/tools/prepare-pack-for-1975-os" "${PACK}"

assertEquals "" "$(cmp "${SANDBOX}/expected.dsk" "${PACK}" 2>&1)" \
   "prepare-pack-for-1975-os copies the free page map and the last serial number of DiskDescriptor to sys.stat, where the OS of 1975 reads them, and clears the spare word of each file in SysDir, which Gypsy wants 0, but not that of a deleted one"

writePack "${PACK}" 3 old 9 sys.stat.
cp "${PACK}" "${SANDBOX}/original.dsk"
STATUS=0
OUTPUT="$("${ROOT}/tools/prepare-pack-for-1975-os" "${PACK}" 2>&1)" || STATUS=$?
assertFails "${STATUS}" "prepare-pack-for-1975-os fails with a pack that has no sys.stat"
assertContains "${OUTPUT}" "${PACK} has no sys.stat." "prepare-pack-for-1975-os names the file that the pack does not have"
assertEquals "" "$(cmp "${SANDBOX}/original.dsk" "${PACK}" 2>&1)" "prepare-pack-for-1975-os leaves as it is a pack that it can not prepare"

[ "${FAILURES}" -eq 0 ]
