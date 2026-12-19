#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
PROJECT="${ROOT}/iOS/Interim.xcodeproj/project.pbxproj"
ASSETS="${ROOT}/iOS/Interim/Assets.xcassets"
FAILURES=0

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

imageNamed() {
   local contents="$1" wanted="$2"
   [ -f "${contents}" ] || return 0
   python3 -I -c '
import json, sys
wanted = json.loads(sys.argv[2])
for image in json.load(open(sys.argv[1]))["images"]:
    if all(image.get(key) == value for key, value in wanted.items()):
        print(image.get("filename", ""))
' "${contents}" "${wanted}"
}

pngSize() {
   [ -f "$1" ] || return 0
   od -An -tu1 -j16 -N8 "$1" | awk '{ print ($1 * 16777216 + $2 * 65536 + $3 * 256 + $4) "x" ($5 * 16777216 + $6 * 65536 + $7 * 256 + $8) }'
}

pngColourType() {
   [ -f "$1" ] || return 0
   od -An -tu1 -j25 -N1 "$1" | tr -d ' '
}

blockOf() {
   awk -v id="$1" 'index($0, "\t\t" id " ") == 1 { inside = 1 } inside { print } inside && /^\t\t};$/ { exit }' "${PROJECT}"
}

appTarget() {
   awk '/^\t\t[0-9A-F]+ \/\* Interim \*\/ = {$/ { id = $1 } id != "" && /isa = PBXNativeTarget;/ { print id; exit } /^\t\t};$/ { id = "" }' "${PROJECT}"
}

appConfigurations() {
   local list
   list="$(blockOf "$(appTarget)" | sed -n 's/^[[:space:]]*buildConfigurationList = \([0-9A-F]*\);$/\1/p')"
   blockOf "${list}" | sed -n 's/^[[:space:]]*\([0-9A-F]\{24\}\) \/\* \(.*\) \*\/,$/\1 \2/p'
}

settingOf() {
   local configuration="$1" key="$2"
   blockOf "${configuration}" | sed -n "s/^[[:space:]]*${key} = \(.*\);$/\1/p"
}

ICON="${ASSETS}/AppIcon.appiconset/$(imageNamed "${ASSETS}/AppIcon.appiconset/Contents.json" '{"idiom": "universal", "platform": "ios", "size": "1024x1024"}')"
assertEquals "1024x1024" "$(pngSize "${ICON}")" \
   "the AppIcon set of the app's asset catalog names a 1024 by 1024 PNG for every iOS device, which Xcode scales to each size"
assertEquals "2" "$(pngColourType "${ICON}")" \
   "the app icon is an opaque RGB PNG, as the App Store asks"

assertEquals "Debug Release " "$(appConfigurations | cut -d ' ' -f 2 | tr '\n' ' ')" \
   "the app target of the project has a Debug and a Release configuration"

while read -r configuration name; do
   assertEquals "AppIcon" "$(settingOf "${configuration}" ASSETCATALOG_COMPILER_APPICON_NAME)" \
      "the app, ${name}, takes its icon from the AppIcon set"
done < <(appConfigurations)

[ "${FAILURES}" -eq 0 ]
