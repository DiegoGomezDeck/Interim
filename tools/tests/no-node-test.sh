#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"

REPOSITORY="$(mktemp -d)"
trap 'rm -rf "${REPOSITORY}"' EXIT

makeARepositoryWithAnIgnoredReadme() {
   git -C "${REPOSITORY}" init -q
   mkdir "${REPOSITORY}/tmp"
   echo "/tmp/" > "${REPOSITORY}/.gitignore"
   echo "npm install" | tee "${REPOSITORY}/README.md" > "${REPOSITORY}/tmp/README.md"
   mkdir "${REPOSITORY}/docs"
   echo "npm test" > "${REPOSITORY}/docs/maintaining.md"
   git -C "${REPOSITORY}" add .
}

scriptsMakefilesAndImagesNaming() {
   git -C "${ROOT}" grep -n -w "$@" -- '*.sh' '*Makefile' '*.mk' '*Dockerfile' ':!resources' ':!tools/tests' || true
}

documentsNaming() {
   git -C "${ROOT}" grep -n "$@" -- '*.md' ':!resources' || true
}

makeARepositoryWithAnIgnoredReadme
assertEquals "README.md:1:npm install
docs/maintaining.md:1:npm test" "$(ROOT="${REPOSITORY}" documentsNaming -e npm)" \
   "every document that git tracks is searched, in docs/ too, and not the ones that each computer keeps in tmp/"

assertEquals "" "$(scriptsMakefilesAndImagesNaming -e node -e nodejs -e npm -e npx -e playwright -e playwright-core)" \
   "no script, Makefile or Dockerfile of the repository runs node, npm or Playwright"

assertEquals "" "$(documentsNaming -e '`node`' -e 'node --test' -e npm -e playwright -e NODE_PATH -e run-tests.js)" \
   "no document asks for node, npm or Playwright to run the tests, nor names the JavaScript runner"

assertEquals "" "$(find "${ROOT}/Emscripten/test" -name '*.js' | sed "s|${ROOT}/||")" \
   "the browser tests keep no JavaScript runner: every check, and the unit tests of its runner, is C++"

[ "${FAILURES}" -eq 0 ]
