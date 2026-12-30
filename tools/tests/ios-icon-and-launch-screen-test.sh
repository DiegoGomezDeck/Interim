#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
PROJECT="${ROOT}/iOS/Interim.xcodeproj/project.pbxproj"
ASSETS="${ROOT}/iOS/Interim/Assets.xcassets"
LAUNCH_SCREEN="${ROOT}/iOS/Interim/AltoAtRestScreen.storyboard"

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
   python3 -I -c '
import struct, sys
width, height = struct.unpack(">II", open(sys.argv[1], "rb").read(24)[16:24])
print(f"{width}x{height}")
' "$1"
}

pngColourType() {
   [ -f "$1" ] || return 0
   od -An -tu1 -j25 -N1 "$1" | tr -d ' '
}

firstPixel() {
   [ -f "$1" ] || return 0
   python3 -I -c '
import struct, sys, zlib
png, place, data = open(sys.argv[1], "rb").read(), 8, b""
while place < len(png):
    size = struct.unpack(">I", png[place:place + 4])[0]
    if png[place + 4:place + 8] == b"IDAT":
        data += png[place + 8:place + 8 + size]
    place += size + 12
print("#" + zlib.decompress(data)[1:4].hex())
' "$1"
}

blockOf() {
   awk -v id="$1" 'index($0, "\t\t" id " ") == 1 { inside = 1 } inside { print } inside && /^\t\t};$/ { exit }' "${PROJECT}"
}

appTarget() {
   awk '/^\t\t[0-9A-F]+ \/\* Interim \*\/ = {$/ { id = $1 } id != "" && /isa = PBXNativeTarget;/ { print id; exit } /^\t\t};$/ { id = "" }' "${PROJECT}"
}

appConfigurations() {
   local list
   list="$(blockOf "$(appTarget)" | sed -n 's/^[[:space:]]*buildConfigurationList = \([0-9A-F]*\)[^;]*;$/\1/p')"
   blockOf "${list}" | sed -n 's/^[[:space:]]*\([0-9A-F]\{24\}\) \/\* \(.*\) \*\/,$/\1 \2/p'
}

launchScreenImage() {
   [ -f "${LAUNCH_SCREEN}" ] || return 0
   sed -n 's/.*<imageView .* image="\([^"]*\)".*/\1/p' "${LAUNCH_SCREEN}"
}

launchScreenAttribute() {
   local pattern="$1"
   [ -f "${LAUNCH_SCREEN}" ] || return 0
   grep -c -e "${pattern}" "${LAUNCH_SCREEN}" || true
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
assertEquals "#ffffff" "$(firstPixel "${ICON}")" \
   "the app icon is white up to its corners, which iOS rounds"

assertEquals "Debug Release " "$(appConfigurations | cut -d ' ' -f 2 | tr '\n' ' ')" \
   "the app target of the project has a Debug and a Release configuration"

while read -r configuration name; do
   assertEquals "AppIcon" "$(settingOf "${configuration}" ASSETCATALOG_COMPILER_APPICON_NAME)" \
      "the app, ${name}, takes its icon from the AppIcon set"
   assertEquals "AltoAtRestScreen" "$(settingOf "${configuration}" INFOPLIST_KEY_UILaunchStoryboardName)" \
      "the app, ${name}, shows AltoAtRestScreen.storyboard while it launches"
   assertEquals "" "$(settingOf "${configuration}" INFOPLIST_KEY_UILaunchScreen_Generation)" \
      "the app, ${name}, asks for no generated, empty, launch screen"
done < <(appConfigurations)

SPLASH_NAME="$(launchScreenImage)"
assertEquals "AltoAtRest" "${SPLASH_NAME}" \
   "the launch screen shows the AltoAtRest image"
for scale in 2 3; do
   SPLASH="${ASSETS}/${SPLASH_NAME}.imageset/$(imageNamed "${ASSETS}/${SPLASH_NAME}.imageset/Contents.json" "{\"idiom\": \"universal\", \"scale\": \"${scale}x\"}")"
   assertEquals "$((768 * scale))x$((1024 * scale))" "$(pngSize "${SPLASH}")" \
      "the AltoAtRest set of the app's asset catalog names the splash of 768 by 1024 points at ${scale}x, the Alto and Interim on a white page"
   assertEquals "2" "$(pngColourType "${SPLASH}")" \
      "the splash at ${scale}x is an RGB PNG, the plastic of its Alto in beige"
   assertEquals "#ffffff" "$(firstPixel "${SPLASH}")" \
      "the page of the splash at ${scale}x is white"
done
assertEquals "1" "$(launchScreenAttribute '<imageView .*contentMode="scaleAspectFit"')" \
   "the launch screen fits the splash in the page, in its proportions"
assertEquals "1" "$(launchScreenAttribute '<color key="backgroundColor" white="1" alpha="1"')" \
   "the launch screen is white around the splash, as the splash's page"

TITLE_ICONS="${ASSETS}/TitleIcon.imageset"
assertEquals "72x72" "$(pngSize "${TITLE_ICONS}/$(imageNamed "${TITLE_ICONS}/Contents.json" '{"idiom": "universal", "scale": "2x"}')")" \
   "the TitleIcon set of the app's asset catalog names the app icon of 36 points at 2x, 72 by 72 pixels, for the run list's bar"
assertEquals "108x108" "$(pngSize "${TITLE_ICONS}/$(imageNamed "${TITLE_ICONS}/Contents.json" '{"idiom": "universal", "scale": "3x"}')")" \
   "the TitleIcon set of the app's asset catalog names the app icon of 36 points at 3x, 108 by 108 pixels"
assertEquals "6" "$(pngColourType "${TITLE_ICONS}/$(imageNamed "${TITLE_ICONS}/Contents.json" '{"idiom": "universal", "scale": "2x"}')")" \
   "the title icon is an RGBA PNG, its corners rounded as the app icon's on the home screen"

[ "${FAILURES}" -eq 0 ]
