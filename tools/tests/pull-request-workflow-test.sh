#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
WORKFLOW="${ROOT}/.github/workflows/tests.yml"

workflow() {
   cat "${WORKFLOW}" 2> /dev/null || true
}

testCommands() {
   workflow | sed -n -e 's/^ *run: //p' | grep -v -e 'apt-get' || true
}

assertContains "$(workflow)" "on: pull_request" \
   "the tests run on GitHub for every pull request, with the rights of its author and no more"
assertContains "$(workflow)" "permissions: { contents: read }" \
   "the code of a pull request gets a token that can only read the repository"
assertNothingFound "$(workflow | grep -n -e 'secrets\.' || true)" \
   "the code of a pull request sees no secret"
assertEquals './test.sh release
source tools/tasks.sh && runToolsTests
./test-wasm.sh release' "$(testCommands)" \
   "a pull request runs the C++ unit tests, the tools tests and the browser tests, which need no ROM nor disk"

[ "${FAILURES}" -eq 0 ]
