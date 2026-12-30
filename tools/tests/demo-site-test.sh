#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"

trap 'rm -rf "${SANDBOX}"' EXIT

APP="${SANDBOX}/app"
SITE="${SANDBOX}/site"

write() {
   mkdir -p "$(dirname "$1")"
   printf '%s' "$2" > "$1"
}

makeSite() {
   "${ROOT}/tools/demo-site.sh" "${APP}" "$1" "${SITE}" > "${SANDBOX}/output" 2>&1 && echo made || echo refused
}

filesOf() {
   (cd "$1" && find . -type f | sed 's|^\./||' | LC_ALL=C sort)
}

write "${APP}/room.html" '<!doctype html>
<html lang="en">
<link rel="icon" href="icons/favicon-16.png"><link rel="stylesheet" href="interim.css">
<svg><use href="#icon-info"/></svg><a href="./">Lobby</a>
<script src="icon.js"></script><script src="InterimAppEmscripten.js"></script>
</html>'
for file in index.html museum.html icon.js interim.css splash.png room-worker.js InterimAppEmscripten.js InterimAppEmscripten.wasm icons/favicon-16.png icons/unused.png \
   screenshots/sieve.png backgrounds/desk.png rooms/office.json restricted/contralto2/ROM/AltoII/U55 roms/sieve/U55 roms/sieve/C0 roms/other/U55 \
   help/using-interim.html help/shared/version.html help/shared/history.html help/shared/unused.html help/runs/games.html; do
   write "${APP}/${file}" "${file}"
done
write "${APP}/help/runs/sieve.html" '<div data-include="history"></div>'
write "${APP}/runs/sieve.json" '{"name": "Sieve", "roms": "roms/sieve", "drive0": null, "drive1": null, "screenshot": "screenshots/sieve.png"}'
write "${APP}/runs/games.json" '{"name": "Games", "drive0": "disks/games.dsk"}'
write "${APP}/runs/keyboard.json" '{"name": "Keyboard", "drive0": null}'
write "${APP}/runs/own-roms-and-a-disk.json" '{"name": "Disk", "roms": "roms/sieve", "drive0": "disks/games.dsk"}'
write "${APP}/runs/photo.json" '{"name": "Photo", "roms": "roms/sieve", "drive0": null, "backgroundImage": "restricted/backgrounds/byte.jpg"}'

write "${SITE}/old.html" old
assertEquals "made" "$(makeSite sieve)" "demo-site makes the site of a run with ROMs of its own and no disk"
assertEquals "InterimAppEmscripten.js
InterimAppEmscripten.wasm
help/runs/sieve.html
help/shared/history.html
help/shared/version.html
icon.js
icons/favicon-16.png
index.html
interim.css
roms/sieve/C0
roms/sieve/U55
room-worker.js
runs/sieve.json
splash.png" "$(filesOf "${SITE}")" "the site has only what the page uses, the run, its help and its ROMs, and nothing of an earlier site"
assertContains "$(cat "${SITE}/index.html")" '<html data-demo="runs/sieve.json" lang="en">' "the page of the site names its only demo"
assertNothingFound "$(find "${SITE}" ! -perm -o+r)" "a web server can read every file of the site"

assertEquals "refused" "$(makeSite keyboard)" "demo-site refuses a run with the PROMs of Xerox"
assertEquals "refused" "$(makeSite games)" "demo-site refuses a run with a disk and the PROMs of Xerox"
assertEquals "refused" "$(makeSite own-roms-and-a-disk)" "demo-site refuses a run with a disk"
assertContains "$(cat "${SANDBOX}/output")" "- own-roms-and-a-disk needs files of Xerox: its site cannot be made" "demo-site says why it refuses a run"
assertEquals "refused" "$(makeSite photo)" "demo-site refuses a run with a file of restricted/"
assertEquals "refused" "$(makeSite nothing)" "demo-site refuses a run that is not there"
assertContains "$(cat "${SANDBOX}/output")" "- There is no run nothing" "demo-site says that a run is not there"

[ "${FAILURES}" -eq 0 ]
