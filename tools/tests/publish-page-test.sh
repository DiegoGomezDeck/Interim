#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"

trap 'chmod -R u+w "${SANDBOX}"; rm -rf "${SANDBOX}"' EXIT

if ! command -v rsync > /dev/null; then
   echo "skipped: publish-page needs rsync"
   exit 0
fi

write() {
   mkdir -p "$(dirname "$1")"
   printf '%s' "$2" > "$1"
}

makeBuild() {
   BUILD="${SANDBOX}/$1/build"
   APP="${BUILD}/app"
   RESTRICTED="${BUILD}/restricted"
   SITE="${SANDBOX}/$1/site"
   mkdir -p "${SITE}"
   write "${APP}/room.html" '<html lang="en">room'
   write "${APP}/index.html" '<html lang="en">lobby'
   write "${APP}/help/games.html" '<p>games'
   write "${APP}/rooms/mail.json" '{"machines": [{"label": "Ivy", "drive0": "disks/ivy.dsk", "trident0": "disks/trident/ivy.dsk300"}, {"label": "Alan", "drive0": "disks/games.dsk"}],
 "snapshots": [{"label": "Ready", "file": "snapshots/ready.snapshot"}, {"label": "Lost", "file": "snapshots/lost.snapshot"}],
 "backgroundImage": "restricted/backgrounds/byte.jpg", "backgroundCredit": "restricted/backgrounds/credit.jpg"}'
   write "${APP}/runs/games.json" '{"name": "Games", "drive0": "disks/games.dsk", "drive1": null}'
   write "${APP}/runs/spruce.json" '{"drive0": "disks/spruce.dsk", "drive1": "disks/fonts.dsk",
 "trident0": "disks/trident/spruce.dsk300"}'
   write "${APP}/runs/blank.json" '{"drive0": "disks/games.dsk", "trident0": "blank T-80"}'
   write "${APP}/runs/sieve.json" '{"roms": "roms/sieve", "drive0": null}'
   write "${APP}/roms/sieve/U55" sieve
   write "${APP}/screenshots/games.png" png
   chmod 600 "${APP}/screenshots/games.png"
   write "${RESTRICTED}/contralto2/ROM/AltoII/U55" rom
   write "${RESTRICTED}/backgrounds/byte.jpg" byte
   write "${RESTRICTED}/snapshots/ready.snapshot" ready
   write "${RESTRICTED}/disks/games.dsk" games
   write "${RESTRICTED}/disks/spruce.dsk" spruce
   write "${RESTRICTED}/disks/fonts.dsk" fonts
   write "${RESTRICTED}/disks/ivy.dsk" ivy
   write "${RESTRICTED}/disks/trident/spruce.dsk300" trident
   write "${RESTRICTED}/disks/trident/ivy.dsk300" ivy-trident
   write "${RESTRICTED}/disks/unused.dsk" unused
   write "${RESTRICTED}/backgrounds/unused.jpg" unused
   write "${RESTRICTED}/snapshots/unused.snapshot" unused
   ln -s "${RESTRICTED}" "${APP}/restricted"
}

publish() {
   "${ROOT}/tools/publish-page.sh" "${APP}" "${RESTRICTED}" "${SITE}/" > "${SANDBOX}/output" 2>&1 <<< "$1" \
      && echo published || echo failed
}

filesOf() {
   (cd "$1" && find . -type f | sed 's|^\./||' | LC_ALL=C sort)
}

contentOf() {
   (cd "$1" && find . -type f -exec cksum {} + | sort -k3)
}

published() {
   cat "${SITE}/$1" 2> /dev/null || echo "nothing"
}

modified() {
   python3 -c 'import os, sys; print(int(os.path.getmtime(sys.argv[1])))' "$1"
}

makeBuild new
touch -t 202601020304 "${APP}/room.html"
before="$(contentOf "${BUILD}")"
assertEquals "published" "$(publish "")" "publish-page asks nothing when it deletes nothing"
assertEquals "files.sha256
help/games.html
index.html
restricted/backgrounds/byte.jpg
restricted/contralto2/ROM/AltoII/U55
restricted/disks/fonts.dsk
restricted/disks/games.dsk
restricted/disks/ivy.dsk
restricted/disks/spruce.dsk
restricted/disks/trident/ivy.dsk300.gz
restricted/disks/trident/spruce.dsk300.gz
restricted/snapshots/ready.snapshot
roms/sieve/U55
room.html
rooms/mail.json
runs/blank.json
runs/games.json
runs/sieve.json
runs/spruce.json
screenshots/games.png
snapshots.json" "$(filesOf "${SITE}")" "publish-page sends the page, the PROMs, and only the restricted files that a run or a room names"
assertEquals '<html data-public lang="en">lobby
<html data-public lang="en">room' "$(printf '%s\n' "$(published index.html)" "$(published room.html)")" "publish-page marks each page as public, so that it asks first"
assertEquals "<p>games" "$(published help/games.html)" "publish-page leaves the texts as they are"
assertEquals "$(modified "${APP}/room.html")" "$(modified "${SITE}/room.html")" "publish-page keeps the date of a page it marks, so that rsync sends it again only when it changes"
assertEquals "trident" "$(gzip -dc "${SITE}/restricted/disks/trident/spruce.dsk300.gz")" "publish-page compresses the Trident packs, as the page fetches them"
assertEquals '["snapshots/ready.snapshot"]' "$(published snapshots.json)" "publish-page lists the snapshots it sent, not those named and never saved"
assertEquals "$(filesOf "${SITE}" | grep -vxF files.sha256)" "$(cut -c67- "${SITE}/files.sha256" 2> /dev/null || true)" "publish-page lists every other file of the site, so that it can be copied"
assertEquals "checked" "$( (cd "${SITE}" && shasum -a 256 -c files.sha256) > /dev/null 2>&1 && echo checked || echo different)" "publish-page lists each file with its SHA-256"
assertNothingFound "$(find "${SITE}" ! -perm -o+r)" "publish-page lets the web server read every file"
assertEquals "${before}" "$(contentOf "${BUILD}")" "publish-page leaves the build and the resources as they were"

write "${SITE}/old.html" old
assertEquals "failed" "$(publish n)" "publish-page stops when the answer to what it would delete is no"
assertContains "$(cat "${SANDBOX}/output")" "deleting old.html" "publish-page shows what it would delete before it asks"
assertEquals "old" "$(published old.html)" "publish-page deletes nothing without a yes"
assertEquals "failed" "$(publish "")" "publish-page takes an empty answer for a no"
assertEquals "published" "$(publish y)" "publish-page goes on after a yes"
assertMissing "${SITE}/old.html" "publish-page then deletes what the page no longer uses"

makeBuild read-only
chmod -R a-w "${BUILD}"
assertEquals "published" "$(publish "")" "publish-page publishes a build that is read-only"

makeBuild missing-pack
rm "${RESTRICTED}/disks/fonts.dsk"
write "${SITE}/room.html" previous
assertEquals "failed" "$(publish y)" "publish-page fails when a pack is missing"
assertEquals "previous" "$(published room.html)" "publish-page leaves the site as it was when a pack is missing"

makeBuild missing-background
rm "${RESTRICTED}/backgrounds/byte.jpg"
write "${SITE}/room.html" previous
assertEquals "failed" "$(publish y)" "publish-page fails when a background image is missing"
assertEquals "previous" "$(published room.html)" "publish-page leaves the site as it was when a background image is missing"

makeBuild nothing-restricted-named
rm "${APP}"/rooms/mail.json "${APP}"/runs/spruce.json
assertEquals "published" "$(publish "")" "publish-page publishes runs with no Trident pack, background nor snapshot"
assertEquals '[]' "$(published snapshots.json)" "publish-page lists no snapshots when none is named"

makeBuild unreachable
touch "${SANDBOX}/file"
SITE="${SANDBOX}/file/folder"
assertEquals "failed" "$(publish y)" "publish-page fails when it cannot reach the site"

[ "${FAILURES}" -eq 0 ]
