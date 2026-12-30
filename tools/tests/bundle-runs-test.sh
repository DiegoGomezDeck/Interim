#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"

trap 'rm -rf "${FAKES}"' EXIT

RUNS="${FAKES}/runs"
ROOMS="${FAKES}/rooms"
BACKGROUNDS="${FAKES}/backgrounds"
HELP="${FAKES}/resources/help"
STYLE="${FAKES}/interim.css"
ICON="${FAKES}/icon-192.png"
ROMS="${FAKES}/roms"
RESTRICTED="${FAKES}/restricted"
SCREENSHOTS="${FAKES}/screenshots"
APP="${FAKES}/Interim.app"

bundledFiles() {
   (cd "${APP}" && find . -path ./help -prune -o -type f -print | sed -e 's|^\./||' | LC_ALL=C sort | tr '\n' ' ')
}

bundle() {
   "${ROOT}/tools/bundle-runs.sh" "${RUNS}" "${RESTRICTED}" "${APP}" "${ROOMS}" "${BACKGROUNDS}" "${HELP}" "${STYLE}" "${SCREENSHOTS}" "${ICON}" "${ROMS}" 2> "${FAKES}/warnings"
}

mkdir -p "${HELP}/rooms" "${HELP}/shared" "${HELP}/encyclopedia/pictures" "${RUNS}" "${ROOMS}" "${RESTRICTED}/contralto2/Disks" "${RESTRICTED}/disks" "${SCREENSHOTS}" "${APP}"
echo '{"name": "Games", "screenshot": "screenshots/games.png", "drive0": "disks/games.dsk", "drive1": null}' > "${RUNS}/games.json"
echo '{"name": "xmsmall", "drive0": "contralto2/Disks/xmsmall.dsk", "drive1": "disks/st80src.dsk"}' > "${RUNS}/xmsmall.json"
echo '{"name":"Missing","drive0":"disks/missing.dsk","screenshot":"screenshots/missing.png"}' > "${RUNS}/missing.json"
echo '["games.json"]' > "${RUNS}/index.json"
echo 'runs' > "${RUNS}/README"
echo 'two' > "${HELP}/rooms/two.html"
echo 'disks' > "${HELP}/shared/disks.html"
echo 'icons' > "${HELP}/encyclopedia/icons.html"
echo 'icon' > "${HELP}/encyclopedia/pictures/icon.png"
echo 'statue' > "${HELP}/encyclopedia/pictures/statue.jpg"
echo 'using' > "${HELP}/using-interim.html"
echo '<img src="screenshots/games.png" width="606"/><img src="screenshots/missing.png"/>' > "${HELP}/about.html"
echo 'Version 1.0' > "${HELP}/shared/version.html"
echo 'icon' > "${ICON}"
echo 'format' > "${HELP}/README.md"
echo 'body {}' > "${STYLE}"
echo 'main {}' > "$(dirname "${STYLE}")/encyclopedia.css"
echo 'press();' > "$(dirname "${STYLE}")/pressed-buttons.js"
echo 'games' > "${RESTRICTED}/disks/games.dsk"
echo 'xmsmall' > "${RESTRICTED}/contralto2/Disks/xmsmall.dsk"
echo 'st80src' > "${RESTRICTED}/disks/st80src.dsk"
echo 'png' > "${SCREENSHOTS}/games.png"
echo 'unnamed' > "${RESTRICTED}/disks/unnamed.dsk"

STATUS=0
bundle || STATUS=$?
assertEquals "0" "${STATUS}" \
   "bundle-runs.sh succeeds when a pack a run names is missing"
assertEquals "restricted/contralto2/Disks/xmsmall.dsk restricted/disks/games.dsk restricted/disks/st80src.dsk runs/games.json runs/missing.json runs/xmsmall.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the run files, not index.json nor others, the packs they name, in their folders under restricted, and their screenshots"
assertEquals "games" "$(cat "${APP}/restricted/disks/games.dsk")" \
   "bundle-runs.sh bundles a pack as it is"
assertEquals "warning: the run missing.json names disks/missing.dsk, which is not in ${RESTRICTED}: the iOS app shows it as unavailable (./fetch-resources.sh)" "$(cat "${FAKES}/warnings")" \
   "bundle-runs.sh warns, as Xcode shows it, of each pack it does not find, not of a missing screenshot"

echo '{"name": "Spaced", "drive0": "disks/two words.dsk"}' > "${RUNS}/spaced.json"
echo 'spaced' > "${RESTRICTED}/disks/two words.dsk"
bundle || true
assertEquals "spaced" "$(cat "${APP}/restricted/disks/two words.dsk" 2> /dev/null || true)" \
   "bundle-runs.sh bundles a pack whose path has a space"
rm "${RUNS}/spaced.json"

rm "${RUNS}/xmsmall.json"
bundle || true
assertEquals "restricted/disks/games.dsk runs/games.json runs/missing.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles again from nothing, leaving out what a previous build bundled"

mkdir -p "${RESTRICTED}/disks/trident"
echo '{"name": "Spruce", "drive0": "disks/games.dsk", "trident0": "disks/trident/spruce.dsk300", "trident1": "blank T-300", "trident2": null}' > "${RUNS}/spruce.json"
printf 'T-300 image' > "${RESTRICTED}/disks/trident/spruce.dsk300"
bundle || true
assertEquals "T-300 image" "$( (gzip -dc < "${APP}/restricted/disks/trident/spruce.dsk300") 2> /dev/null || true)" \
   "bundle-runs.sh bundles the Trident pack a run names compressed with gzip, under its own name, as TridentPackFile reads it"
assertEquals "warning: the run missing.json names disks/missing.dsk, which is not in ${RESTRICTED}: the iOS app shows it as unavailable (./fetch-resources.sh)" "$(cat "${FAKES}/warnings")" \
   "bundle-runs.sh takes a blank Trident pack for no file"
rm "${RUNS}/spruce.json"

echo '{"name": "Two", "machines": [{"label": "Games", "drive0": "disks/games.dsk"}, {"label": "Blank", "drive0": null}]}' > "${ROOMS}/two.json"
echo '["two.json"]' > "${ROOMS}/index.json"
echo 'rooms' > "${ROOMS}/README"
bundle || true
assertEquals "restricted/disks/games.dsk rooms/two.json runs/games.json runs/missing.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the room files too, not their index.json nor others, in rooms beside runs: a room's machines are runs, already bundled with their packs"
echo '{"name": "Maze", "screenshot": "screenshots/maze.png", "machines": [{"drive0": "disks/games.dsk", "label": "101"}]}' > "${ROOMS}/maze.json"
echo '{"name": "Lost", "screenshot": "screenshots/lost.png", "machines": [{"drive0": "disks/games.dsk", "label": "101"}]}' > "${ROOMS}/lost.json"
echo 'maze png' > "${SCREENSHOTS}/maze.png"
bundle || true
assertEquals "restricted/disks/games.dsk rooms/lost.json rooms/maze.json rooms/two.json runs/games.json runs/missing.json screenshots/games.png screenshots/maze.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the screenshot a room names, as a run's, and leaves out one that is not there"
assertEquals "warning: the run missing.json names disks/missing.dsk, which is not in ${RESTRICTED}: the iOS app shows it as unavailable (./fetch-resources.sh)" "$(cat "${FAKES}/warnings")" \
   "bundle-runs.sh does not warn of a room's missing screenshot, as of a run's"
rm "${ROOMS}/maze.json" "${ROOMS}/lost.json"
rm "${ROOMS}/two.json"
bundle || true
assertEquals "restricted/disks/games.dsk runs/games.json runs/missing.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the rooms again from nothing, leaving out a room a previous build bundled"

echo '{"name": "Own", "machines": [{"label": "One", "drive0": "contralto2/Disks/xmsmall.dsk", "drive1": "disks/st80src.dsk"}, {"label": "Two", "drive0": "disks/lost.dsk", "trident0": "disks/trident/spruce.dsk300"}]}' > "${ROOMS}/own.json"
bundle || true
assertEquals "restricted/contralto2/Disks/xmsmall.dsk restricted/disks/games.dsk restricted/disks/st80src.dsk restricted/disks/trident/spruce.dsk300 rooms/own.json runs/games.json runs/missing.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the packs the machines of a room name, as a run's"
assertEquals "warning: the room own.json names disks/lost.dsk, which is not in ${RESTRICTED}: the iOS app shows it as unavailable (./fetch-resources.sh)" "$(grep own.json "${FAKES}/warnings" || true)" \
   "bundle-runs.sh warns, as of a run's, of a pack it does not find that a machine of a room names"
rm "${ROOMS}/own.json"

mkdir -p "${BACKGROUNDS}" "${RESTRICTED}/backgrounds"
echo 'parc' > "${BACKGROUNDS}/parc 2006.jpg"
echo 'unnamed' > "${BACKGROUNDS}/unnamed.jpg"
echo 'steve' > "${RESTRICTED}/backgrounds/steve.jpg"
echo '{"name": "PARC", "backgroundImage": "backgrounds/parc 2006.jpg", "drive0": null}' > "${RUNS}/parc.json"
echo '{"name": "Steve", "backgroundImage": "restricted/backgrounds/steve.jpg", "drive0": null}' > "${RUNS}/steve.json"
bundle || true
assertEquals "backgrounds/parc 2006.jpg restricted/backgrounds/steve.jpg restricted/disks/games.dsk runs/games.json runs/missing.json runs/parc.json runs/steve.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the backgroundImage a run names, from backgrounds or from restricted, at the path the run says, and no other"
rm "${RUNS}/parc.json" "${BACKGROUNDS}/parc 2006.jpg" "${RESTRICTED}/backgrounds/steve.jpg"
bundle || true
assertEquals "restricted/disks/games.dsk runs/games.json runs/missing.json runs/steve.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the backgrounds again from nothing, and does without a backgroundImage it does not find"
assertEquals "warning: the run steve.json names restricted/backgrounds/steve.jpg, which is not there: the iOS app shows its backgroundColor alone" "$(grep steve "${FAKES}/warnings" || true)" \
   "bundle-runs.sh warns, as Xcode shows it, of a backgroundImage it does not find"
rm "${RUNS}/steve.json"

echo 'parc' > "${BACKGROUNDS}/parc.jpg"
echo '{"name": "PARC", "backgroundImage": "backgrounds/parc.jpg", "machines": [{"drive0": "disks/games.dsk", "label": "Games"}]}' > "${ROOMS}/parc.json"
echo '{"name": "Steve", "backgroundImage": "restricted/backgrounds/steve.jpg", "machines": [{"drive0": "disks/games.dsk", "label": "Games"}]}' > "${ROOMS}/steve.json"
bundle || true
assertEquals "backgrounds/parc.jpg restricted/disks/games.dsk rooms/parc.json rooms/steve.json runs/games.json runs/missing.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the backgroundImage a room names, as a run's"
assertEquals "warning: the room steve.json names restricted/backgrounds/steve.jpg, which is not there: the iOS app shows its backgroundColor alone" "$(grep steve "${FAKES}/warnings" || true)" \
   "bundle-runs.sh warns, as Xcode shows it, of the backgroundImage of a room it does not find"
rm "${ROOMS}/parc.json" "${ROOMS}/steve.json" "${BACKGROUNDS}/parc.jpg"

mkdir -p "${RESTRICTED}/snapshots"
echo 'ready' > "${RESTRICTED}/snapshots/ready.snapshot"
echo 'played' > "${RESTRICTED}/snapshots/played.snapshot"
echo 'unnamed' > "${RESTRICTED}/snapshots/unnamed.snapshot"
echo '{"name": "Demo", "snapshots": [{"label": "Ready", "file": "snapshots/ready.snapshot"}, {"label": "Lost", "file": "snapshots/lost.snapshot"}], "machines": [{"drive0": "disks/games.dsk", "label": "Games"}]}' > "${ROOMS}/demo.json"
echo '{"name": "Play", "snapshots": [{"label": "Played", "file": "snapshots/played.snapshot"}], "drive0": "disks/games.dsk"}' > "${RUNS}/play.json"
bundle || true
assertEquals "restricted/disks/games.dsk restricted/snapshots/played.snapshot restricted/snapshots/ready.snapshot rooms/demo.json runs/games.json runs/missing.json runs/play.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the snapshots a room or a run names, and leaves out one the restricted resources lack"
assertEquals "warning: the run missing.json names disks/missing.dsk, which is not in ${RESTRICTED}: the iOS app shows it as unavailable (./fetch-resources.sh)" "$(cat "${FAKES}/warnings")" \
   "bundle-runs.sh does not warn of a missing snapshot, as of a missing screenshot"
rm "${ROOMS}/demo.json" "${RUNS}/play.json"

mkdir -p "${ROMS}/sieve" "${ROMS}/unnamed"
echo 'u55' > "${ROMS}/sieve/U55"
echo 'c0' > "${ROMS}/sieve/C0"
echo 'unnamed' > "${ROMS}/unnamed/U55"
echo '{"name": "Sieve", "roms": "roms/sieve", "drive0": null}' > "${RUNS}/sieve.json"
echo '{"name": "Both", "machines": [{"label": "Sieve", "roms": "roms/sieve", "drive0": null}, {"label": "Lost", "roms": "roms/lost", "drive0": null}]}' > "${ROOMS}/both.json"
mv "${RESTRICTED}" "${RESTRICTED}-away"
STATUS=0
bundle || STATUS=$?
mv "${RESTRICTED}-away" "${RESTRICTED}"
assertEquals "0 roms/sieve/C0 roms/sieve/U55 rooms/both.json runs/games.json runs/missing.json runs/sieve.json screenshots/games.png " "${STATUS} $(bundledFiles)" \
   "bundle-runs.sh bundles the ROM images that a run or a machine of a room names, and no other, also with no restricted resources"
assertEquals "u55" "$(cat "${APP}/roms/sieve/U55")" \
   "bundle-runs.sh bundles a ROM image as it is"
assertEquals "warning: the room both.json names roms/lost, which is not there: the iOS app cannot start its Alto" "$(grep lost "${FAKES}/warnings" || true)" \
   "bundle-runs.sh warns, as Xcode shows it, of the ROM images it does not find"
rm "${RUNS}/sieve.json" "${ROOMS}/both.json"
bundle || true
assertEquals "restricted/disks/games.dsk runs/games.json runs/missing.json screenshots/games.png " "$(bundledFiles)" \
   "bundle-runs.sh bundles the ROM images again from nothing"

assertEquals "help/about.html help/encyclopedia.css help/encyclopedia/icons.html help/encyclopedia/pictures/icon.png help/encyclopedia/pictures/statue.jpg help/icons/icon-192.png help/interim.css help/pressed-buttons.js help/rooms/two.html help/screenshots/games.png help/shared/disks.html help/shared/version.html help/using-interim.html " "$(cd "${APP}" && find help -type f 2> /dev/null | LC_ALL=C sort | tr '\n' ' ')" \
   "bundle-runs.sh bundles the help texts, not their README, in their folders under help, the general ones beside the web's style sheets and the icon they show, the pictures of the Encyclopedia with its entries and the screenshots that the text on the Alto shows"
git -C "${FAKES}" init -q
git -C "${FAKES}" add resources/help/shared/version.html
git -C "${FAKES}" -c user.name=Ada -c user.email=ada@example.com commit -q -m "First"
bundle || true
assertEquals "Version 1.0 ($(git -C "${FAKES}" log -1 --format='%cs, ')$(git -C "${FAKES}" rev-parse --short=8 HEAD))" "$(cat "${APP}/help/shared/version.html")" \
   "bundle-runs.sh stamps the version with the day and the commit of the build"
echo 'new' > "${HELP}/rooms/new.html"
rm "${HELP}/rooms/two.html" "${HELP}/encyclopedia/pictures/statue.jpg"
bundle || true
assertEquals "help/about.html help/encyclopedia.css help/encyclopedia/icons.html help/encyclopedia/pictures/icon.png help/icons/icon-192.png help/interim.css help/pressed-buttons.js help/rooms/new.html help/screenshots/games.png help/shared/disks.html help/shared/version.html help/using-interim.html " "$(cd "${APP}" && find help -type f 2> /dev/null | LC_ALL=C sort | tr '\n' ' ')" \
   "bundle-runs.sh bundles the help texts again from nothing"

PHASE='"${PROJECT_DIR}/../tools/bundle-runs.sh" "${PROJECT_DIR}/../resources/runs" "${PROJECT_DIR}/../resources/restricted" "${TARGET_BUILD_DIR}/${UNLOCALIZED_RESOURCES_FOLDER_PATH}" "${PROJECT_DIR}/../resources/rooms" "${PROJECT_DIR}/../resources/backgrounds" "${PROJECT_DIR}/../resources/help" "${PROJECT_DIR}/../Emscripten/InterimAppEmscripten/html/interim.css" "${PROJECT_DIR}/../resources/screenshots" "${PROJECT_DIR}/../Emscripten/InterimAppEmscripten/html/icons/icon-192.png" "${PROJECT_DIR}/../resources/roms"'
assertEquals "1" "$(grep -c -F -e "$(printf '%s' "${PHASE}" | sed -e 's/"/\\"/g')" "${ROOT}/iOS/Interim.xcodeproj/project.pbxproj")" \
   "the iOS app's Bundle runs phase bundles the web's runs, rooms, helps, screenshots, backgrounds and ROM images, with the packs of the restricted resources"

[ "${FAILURES}" -eq 0 ]
