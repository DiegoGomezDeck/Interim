#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
INFO="$(cd "${TESTS_HOME}/../.." && pwd)/iOS/Info.plist"

reasonToAddToPhotos() {
   python3 -I -c '
import plistlib, sys
print(plistlib.load(open(sys.argv[1], "rb")).get("NSPhotoLibraryAddUsageDescription", ""))
' "${INFO}"
}

assertEquals "true" "$([ -n "$(reasonToAddToPhotos)" ] && echo true || echo false)" \
   "the app tells why it adds to Photos, or iOS closes it when Save Image is chosen for a screenshot"

[ "${FAILURES}" -eq 0 ]
