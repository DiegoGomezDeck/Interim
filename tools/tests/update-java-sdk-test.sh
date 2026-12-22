#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SANDBOX="$(mktemp -d)"
CHECKOUT="${SANDBOX}/checkout"
SDK="java/InterimSDK/src/Sdk.java"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

export GIT_AUTHOR_NAME=Tester GIT_AUTHOR_EMAIL=tester@example.com
export GIT_COMMITTER_NAME=Tester GIT_COMMITTER_EMAIL=tester@example.com

makeCheckout() {
   rm -rf "${CHECKOUT}" "${SANDBOX}/origin.git"
   mkdir -p "$(dirname "${CHECKOUT}/${SDK}")"
   echo "class Sdk {}" > "${CHECKOUT}/${SDK}"
   git init -q --bare "${SANDBOX}/origin.git"
   git init -q "${CHECKOUT}"
   git -C "${CHECKOUT}" add java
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

assertCommitsNothingWhenFails convertToJava
assertCommitsNothingWhenFails compileJava

assertEquals "updateJavaSdk" "$(tail -n 1 "${TESTS_HOME}/../../update-java-sdk.sh" 2> /dev/null || true)" \
   "./update-java-sdk.sh runs updateJavaSdk"

[ "${FAILURES}" -eq 0 ]
