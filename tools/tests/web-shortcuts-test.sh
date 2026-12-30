#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
STEPS="${SANDBOX}/steps"
DESTINATION_FILE="${SANDBOX}/config/publish-destination"
STALE_PAGE="${SANDBOX}/wasm/release/app/removed.html"

trap 'rm -rf "${SANDBOX}"' EXIT

record() {
   echo "$*" >> "${STEPS}"
   [ "$1" != "${FAILING_STEP:-}" ]
}

runWithFakeSteps() {
   : > "${STEPS}"
   mkdir -p "$(dirname "${STALE_PAGE}")"
   touch "${STALE_PAGE}"
   (
      export INTERIM_PUBLISH_DESTINATION_FILE="${DESTINATION_FILE}"
      export INTERIM_RESOURCES="${SANDBOX}/resources"
      export WASM_BUILD="${SANDBOX}/wasm"
      source "${ROOT}/tools/tasks.sh"
      fetchResources() { record fetchResources "$@"; }
      buildPacks()     { record buildPacks; }
      buildWasm()      { record buildWasm "$@"; }
      serveWasm()      { record serveWasm "$@"; }
      publishPage()    { record publishPage "$@"; }
      makeDemoSite()   { record makeDemoSite "$@"; }
      "$@"
   ) > "${SANDBOX}/output" 2>&1 && echo done || echo failed
}

steps() {
   cat "${STEPS}"
}

assertEquals "done" "$(runWithFakeSteps runWeb 8001)" "runWeb does all the steps"
assertEquals "fetchResources
buildWasm MODE=release
serveWasm release 8001" "$(steps)" "runWeb fetches the disks, builds the page and serves it on the port it is given"

runWithFakeSteps runWeb > /dev/null
assertEquals "serveWasm release 8000" "$(tail -n 1 "${STEPS}")" "runWeb serves on the port 8000 by default"

runWithFakeSteps runWeb pinball > /dev/null
assertEquals "fetchResources pinball
buildWasm MODE=release
serveWasm release 8000" "$(steps)" "runWeb fetches only the demo it is given"

runWithFakeSteps runWeb pinball 8001 > /dev/null
assertEquals "fetchResources pinball
buildWasm MODE=release
serveWasm release 8001" "$(steps)" "runWeb serves one demo on the port it is given after the demo"

assertEquals "failed" "$(FAILING_STEP=fetchResources runWithFakeSteps runWeb griffin)" "runWeb fails when the demo cannot be fetched"
assertEquals "fetchResources griffin" "$(steps)" "runWeb builds nothing when the demo cannot be fetched"

assertEquals "failed" "$(FAILING_STEP=buildWasm runWithFakeSteps runWeb)" "runWeb fails when the build does"
assertEquals "fetchResources
buildWasm MODE=release" "$(steps)" "runWeb serves nothing when the build fails"

assertEquals "failed" "$(runWithFakeSteps publishWeb < /dev/null)" "publishWeb fails when nobody says where to publish"
assertEquals "" "$(steps)" "publishWeb does nothing without a destination"
assertMissing "${DESTINATION_FILE}" "publishWeb remembers no destination when none is given"

assertEquals "done" "$(runWithFakeSteps publishWeb <<< "me@server:/interim/")" "publishWeb asks where to publish the first time"
assertEquals "fetchResources
buildPacks
buildWasm MODE=release
publishPage me@server:/interim/" "$(steps)" "publishWeb fetches the disks, makes the packs, builds the page and publishes it there"
assertMissing "${STALE_PAGE}" "publishWeb builds from scratch, with no file that left the repository"

assertEquals "done" "$(runWithFakeSteps publishWeb < /dev/null)" "publishWeb asks only the first time"
assertEquals "publishPage me@server:/interim/" "$(tail -n 1 "${STEPS}")" "publishWeb remembers where to publish"

for step in fetchResources buildPacks buildWasm; do
   assertEquals "failed" "$(FAILING_STEP="${step}" runWithFakeSteps publishWeb)" "publishWeb fails when ${step} does"
   assertEquals "${step}" "$(tail -n 1 "${STEPS}" | cut -d ' ' -f 1)" "publishWeb stops at ${step} when it fails"
done

assertEquals "done" "$(runWithFakeSteps buildDemoSite prime-sieve)" "buildDemoSite does all the steps"
assertEquals "buildWasm MODE=release
makeDemoSite prime-sieve" "$(steps)" "buildDemoSite builds the page and makes the site of the demo, and fetches nothing"
assertEquals "failed" "$(FAILING_STEP=buildWasm runWithFakeSteps buildDemoSite prime-sieve)" "buildDemoSite fails when the build does"
assertEquals "buildWasm MODE=release" "$(steps)" "buildDemoSite makes no site when the build fails"

assertEquals 'buildDemoSite "$1"' "$(tail -n 1 "${ROOT}/build-demo-site.sh" 2> /dev/null)" "build-demo-site.sh builds the site of a demo"
assertEquals 'runWeb "$@"' "$(tail -n 1 "${ROOT}/run-web.sh" 2> /dev/null)" "run-web.sh runs the web page"
assertEquals "publishWeb" "$(tail -n 1 "${ROOT}/publish-web.sh" 2> /dev/null)" "publish-web.sh publishes the web page"

[ "${FAILURES}" -eq 0 ]
