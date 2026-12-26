#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
OLD_NAME="alto""[ _]\?alan"
OLD_FOLDER="i""Pad/"
OLD_SUFFIX="_i""Pad"
OLD_BUNDLE="consultar.interim.i""Pad"
APPLE_KEY="UISupportedInterfaceOrientations${OLD_SUFFIX}"

assertNothingFound "$(git -C "${ROOT}" ls-files | grep -i -e "${OLD_NAME}" || true)" "no tracked path keeps the old name of the emulator"
assertNothingFound "$(git -C "${ROOT}" grep -I -i -l -e "${OLD_NAME}" || true)" "no tracked file keeps the old name of the emulator"
assertNothingFound "$(git -C "${ROOT}" ls-files | grep -e "^${OLD_FOLDER}" -e "/${OLD_FOLDER}" -e "${OLD_SUFFIX}" || true)" "no tracked path is under the old folder of the iOS app or carries its old suffix"
assertNothingFound "$(git -C "${ROOT}" grep -I -n -e "${OLD_SUFFIX}" -e "${OLD_FOLDER}" -e "${OLD_BUNDLE}" | grep -v -e "${APPLE_KEY}" || true)" "no tracked file names the old folder, suffix or bundle identifier of the iOS app"

[ "${FAILURES}" -eq 0 ]
