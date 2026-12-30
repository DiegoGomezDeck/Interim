#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
WORKFLOW="${ROOT}/.github/workflows/pages.yml"

workflow() {
   cat "${WORKFLOW}" 2> /dev/null || true
}

job() {
   workflow | awk -v start="  $1:" '$0 == start { inside = 1; next } /^  [a-z]+:$/ { inside = 0 } inside'
}

rights() {
   grep -o 'permissions: {.*}' || true
}

assertContains "$(workflow)" "    branches: [main]" \
   "only what reaches main is published"
assertNothingFound "$(workflow | grep -n -e 'pull_request' -e 'secrets\.' || true)" \
   "no pull request publishes, and the site needs no secret"
assertEquals "permissions: { contents: read }" "$(workflow | grep '^permissions' | rights)" \
   "the workflow can only read the repository"
assertEquals "" "$(job build | rights)" \
   "the job that builds the pages gets no more rights"
assertEquals "permissions: { pages: write, id-token: write }" "$(job deploy | rights)" \
   "the job that publishes gets the two rights that GitHub Pages asks for, and runs no code of the repository"
assertEquals "" "$(job deploy | grep -e 'run:' -e 'checkout' || true)" \
   "the job that publishes runs no code of the repository"
assertContains "$(job build)" "        run: ./build-alto-viewer.sh" \
   "the site has the viewer of the Alto in 3D"
assertContains "$(job build)" "        run: ./build-demo-site.sh prime-sieve" \
   "the site has the demo of the prime sieve"
assertContains "$(job build)" "          path: build/sites" \
   "the site is every page built in build/sites, each in its folder"

for source in cpp/Interim cpp/InterimHost cpp/InterimPlatform cpp/InterimShared Emscripten/InterimAppEmscripten Emscripten/InterimEmscripten resources/roms/sieve; do
   assertContains "$(workflow)" "      - ${source}/**" "a change in ${source} publishes the prime sieve again"
done

[ "${FAILURES}" -eq 0 ]
