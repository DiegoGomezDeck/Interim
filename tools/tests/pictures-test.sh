#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
RESOURCES="$(cd "${TESTS_HOME}/../.." && pwd)/resources"

namedPictures() {
   local key="$1"
   grep -hoE "\"${key}\" *: *\"[^\"]+\"" "${RESOURCES}"/runs/*.json "${RESOURCES}"/rooms/*.json | sed -e 's/.*: *"\(.*\)"/\1/' | LC_ALL=C sort -u
}

picturesIn() {
   local folder="$1"
   (cd "${RESOURCES}" && ls "${folder}"/*.{jpg,png} 2>/dev/null) | LC_ALL=C sort
}

roomsWithNoScreenshot() {
   (cd "${RESOURCES}/rooms" && grep -L -e '^  "screenshot": ' -- *.json) || true
}

uncredited() {
   local picture
   while IFS= read -r picture; do
      grep -q -F -e "\`$(basename "${picture}")\`" "${RESOURCES}/backgrounds/README.md" || echo "${picture}"
   done < <(picturesIn backgrounds)
}

assertEquals "" "$(comm -13 <(namedPictures screenshot) <(picturesIn screenshots))" \
   "resources/screenshots/ has only screenshots that a run or a room names"
assertEquals "" "$(comm -23 <(namedPictures screenshot) <(picturesIn screenshots))" \
   "each screenshot that a run or a room names is in resources/screenshots/"
assertEquals "" "$(grep -L -e '"screenshot": ' "${RESOURCES}"/runs/*.json || true)" \
   "each run names a screenshot"
assertEquals "" "$(roomsWithNoScreenshot)" \
   "each room names a screenshot of its own, apart from those of its machines"
assertEquals "" "$(namedPictures screenshot | grep -v -E -e '^screenshots/[a-z0-9]+(-[a-z0-9]+)*\.png$' || true)" \
   "each run and each room names a screenshot with words in lowercase joined by dashes"
assertEquals "" "$(grep -ohE '"screenshot" *: *"[^"]+"' "${RESOURCES}"/runs/*.json | sort | uniq -d)" \
   "each run names a screenshot of its own"
assertEquals "$(namedPictures backgroundImage | grep -e '^backgrounds/')" "$(picturesIn backgrounds)" \
   "resources/backgrounds/ has each background image the runs and the rooms name in backgrounds/, and no other"
assertEquals "" "$(namedPictures backgroundImage | grep -v -e '^backgrounds/' || true)" \
   "each background image that a run or a room names is in git"
assertEquals "" "$(uncredited)" \
   "resources/backgrounds/README.md says where each background image comes from"

[ "${FAILURES}" -eq 0 ]
