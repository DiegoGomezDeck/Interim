#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
SANDBOX="$(mktemp -d)"
CHECKOUT="${SANDBOX}/checkout"
SDK="java/InterimSDK/src/Sdk.java"
CORE="cpp/Interim/Core.hpp"
HOST="cpp/InterimHost/Session.hpp"
CONVERTER="java/InterimBabel/convert.sh"

trap 'rm -rf "${SANDBOX}"' EXIT

export GIT_AUTHOR_NAME=Tester GIT_AUTHOR_EMAIL=tester@example.com
export GIT_COMMITTER_NAME=Tester GIT_COMMITTER_EMAIL=tester@example.com

makeCheckout() {
   rm -rf "${CHECKOUT}" "${SANDBOX}/origin.git"
   mkdir -p "$(dirname "${CHECKOUT}/${SDK}")"
   echo "class Sdk {}" > "${CHECKOUT}/${SDK}"
   mkdir -p "$(dirname "${CHECKOUT}/${CONVERTER}")"
   echo "convert" > "${CHECKOUT}/${CONVERTER}"
   mkdir -p "$(dirname "${CHECKOUT}/${CORE}")"
   echo "class Core {};" > "${CHECKOUT}/${CORE}"
   mkdir -p "$(dirname "${CHECKOUT}/${HOST}")"
   echo "class Session {};" > "${CHECKOUT}/${HOST}"
   echo "Read me" > "${CHECKOUT}/README.md"
   git init -q --bare "${SANDBOX}/origin.git"
   git init -q "${CHECKOUT}"
   git -C "${CHECKOUT}" add .
   git -C "${CHECKOUT}" commit -q -m "Start the sandbox"
   git -C "${CHECKOUT}" remote add origin "${SANDBOX}/origin.git"
   git -C "${CHECKOUT}" push -q -u origin HEAD 2> /dev/null
}

lockIndexFor() {
   touch "${CHECKOUT}/.git/index.lock"
   (sleep "$1"; rm -f "${CHECKOUT}/.git/index.lock") > /dev/null 2>&1 &
}

runUpdateJavaSdk() {
   local status=0 regenerated="class Sdk { int regenerated; }"
   (
      source "${TESTS_HOME}/../tasks.sh"
      ROOT="${CHECKOUT}"
      convertToJava() { echo "${CONVERTED:-${regenerated}}" > "${CHECKOUT}/${SDK}"; [ "${FAILING_STEP:-}" != "convertToJava" ]; }
      compileJava() { [ "${FAILING_STEP:-}" != "compileJava" ]; }
      updateJavaSdk
   ) > "${SANDBOX}/output" 2>&1 || status=$?
   echo "${status}" > "${SANDBOX}/status"
}

subjectsIn() {
   git -C "$1" log --format=%s
}

assertCommitsNothingWhenFails() {
   makeCheckout
   FAILING_STEP="$1" runUpdateJavaSdk
   assertEquals "1" "$(cat "${SANDBOX}/status")" "updateJavaSdk fails when $1 fails"
   assertEquals "Start the sandbox" "$(subjectsIn "${CHECKOUT}")" "updateJavaSdk commits nothing when $1 fails"
}

makeCheckout
runUpdateJavaSdk
assertEquals "0" "$(cat "${SANDBOX}/status")" "updateJavaSdk converts, compiles, commits and pushes the Java SDK"
assertEquals "Regenerate the Java SDK
Start the sandbox" "$(subjectsIn "${SANDBOX}/origin.git")" "updateJavaSdk pushes the commit of the regenerated Java SDK"

makeCheckout
CONVERTED="class Sdk {}" runUpdateJavaSdk
assertEquals "0 Start the sandbox" "$(cat "${SANDBOX}/status") $(subjectsIn "${CHECKOUT}")" \
   "updateJavaSdk makes no commit when the conversion changed nothing"

makeCheckout
lockIndexFor 2
runUpdateJavaSdk
assertEquals "0 Regenerate the Java SDK" "$(cat "${SANDBOX}/status") $(subjectsIn "${CHECKOUT}" | head -n 1)" \
   "updateJavaSdk commits the Java SDK once another process unlocks the checkout's index"

makeCheckout
echo "a change in the index" >> "${CHECKOUT}/README.md"
git -C "${CHECKOUT}" add README.md
echo "a change by hand" >> "${CHECKOUT}/${CONVERTER}"
runUpdateJavaSdk
assertEquals "${SDK}" "$(git -C "${CHECKOUT}" show --name-only --format= HEAD)" \
   "updateJavaSdk commits the Java SDK alone, not what the index holds nor what changed by hand in the converter"
assertEquals "M  README.md
 M ${CONVERTER}" "$(git -C "${CHECKOUT}" status --porcelain)" \
   "updateJavaSdk leaves those changes as they were"

makeCheckout
echo "class Core { int uncommitted; };" > "${CHECKOUT}/${CORE}"
runUpdateJavaSdk
assertEquals "1 Start the sandbox" "$(cat "${SANDBOX}/status") $(subjectsIn "${CHECKOUT}")" \
   "updateJavaSdk commits no Java SDK of C++ that is not committed"
assertContains "$(cat "${SANDBOX}/output")" " M ${CORE}" "updateJavaSdk names the C++ that is not committed"
assertEquals "class Sdk {}" "$(cat "${CHECKOUT}/${SDK}")" "updateJavaSdk converts nothing while there is C++ that is not committed"

makeCheckout
echo "class Session { int uncommitted; };" > "${CHECKOUT}/${HOST}"
runUpdateJavaSdk
assertEquals "1 Start the sandbox" "$(cat "${SANDBOX}/status") $(subjectsIn "${CHECKOUT}")" \
   "updateJavaSdk commits no Java SDK of C++ of cpp/InterimHost that is not committed"

goOnAfterCheckingTheSdk() {
   (
      source "${TESTS_HOME}/../tasks.sh"
      ROOT="${CHECKOUT}"
      failIfSdkIsStale || echo "went on after status $?"
   ) 2>&1
}

makeCheckout
echo "class Sdk { int stale; }" > "${CHECKOUT}/${SDK}"
assertEquals "went on after status 1" "$(goOnAfterCheckingTheSdk | tail -n 1)" \
   "failIfSdkIsStale fails without ending the script that calls it when the committed Java SDK is stale"

assertCommitsNothingWhenFails convertToJava
assertCommitsNothingWhenFails compileJava

assertEquals "updateJavaSdk" "$(tail -n 1 "${TESTS_HOME}/../../update-java-sdk.sh" 2> /dev/null || true)" \
   "./update-java-sdk.sh runs updateJavaSdk"

[ "${FAILURES}" -eq 0 ]
