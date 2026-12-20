#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
PROJECT="${ROOT}/iOS/Interim.xcodeproj/project.pbxproj"
INFO="${ROOT}/iOS/Info.plist"
BONJOUR_PEERS="${ROOT}/iOS/Interim/BonjourPeers_iOS.hpp"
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

settingOf() {
   local configuration="$1" key="$2"
   blockOf "${configuration}" | sed -n "s/^[[:space:]]*${key} = \(.*\);$/\1/p"
}

infoKey() {
   [ -f "${INFO}" ] || return 0
   python3 -I -c '
import plistlib, sys
value = plistlib.load(open(sys.argv[1], "rb")).get(sys.argv[2], "")
print(" ".join(value) if isinstance(value, list) else value)
' "${INFO}" "$1"
}

serviceType() {
   [ -f "${BONJOUR_PEERS}" ] || return 0
   sed -n 's/.*SERVICE_TYPE = "\([^"]*\)";.*/\1/p' "${BONJOUR_PEERS}"
}

while read -r configuration name; do
   assertEquals "Info.plist" "$(settingOf "${configuration}" INFOPLIST_FILE)" \
      "the app, ${name}, adds iOS/Info.plist, outside the folders Xcode copies, to the Info.plist it generates"
done < <(appConfigurations)

assertEquals "_interim-alto._udp" "$(serviceType)" \
   "BonjourPeers_iOS advertises and browses the Bonjour service _interim-alto._udp"
assertEquals "$(serviceType)" "$(infoKey NSBonjourServices)" \
   "the app declares the Bonjour service of its peer cable, as Local Network privacy asks"
assertEquals "true" "$([ -n "$(infoKey NSLocalNetworkUsageDescription)" ] && echo true || echo false)" \
   "the app tells why it asks for the local network, in the prompt iOS shows the first time"

[ "${FAILURES}" -eq 0 ]
