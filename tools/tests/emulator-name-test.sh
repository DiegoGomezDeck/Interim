#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
OLD_NAME="alto""[ _]\?alan"

assertNothingFound "$(git -C "${ROOT}" ls-files | grep -i -e "${OLD_NAME}" || true)" "no tracked path keeps the old name of the emulator"
assertNothingFound "$(git -C "${ROOT}" grep -I -i -l -e "${OLD_NAME}" || true)" "no tracked file keeps the old name of the emulator"

[ "${FAILURES}" -eq 0 ]
