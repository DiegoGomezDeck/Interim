#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
OLD_FOLDER="i""Pad/"
OLD_SUFFIX="_i""Pad"
OLD_BUNDLE="consultar.interim.i""Pad"
APPLE_KEY="UISupportedInterfaceOrientations${OLD_SUFFIX}"
FAILURES=0

report() {
   local found="$1" test="$2"
   if [ -z "${found}" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "${found}" | head -5 | sed -e 's/^/   /'
      FAILURES=$((FAILURES + 1))
   fi
}

report "$(git -C "${ROOT}" ls-files | grep -e "^${OLD_FOLDER}" -e "/${OLD_FOLDER}" -e "${OLD_SUFFIX}" || true)" "no tracked path is under the old folder of the iOS app or carries its old suffix"
report "$(git -C "${ROOT}" grep -I -n -e "${OLD_SUFFIX}" -e "${OLD_FOLDER}" -e "${OLD_BUNDLE}" | grep -v -e "${APPLE_KEY}" || true)" "no tracked file names the old folder, suffix or bundle identifier of the iOS app"

[ "${FAILURES}" -eq 0 ]
