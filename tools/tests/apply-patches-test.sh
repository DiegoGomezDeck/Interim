#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
RECORDED_COMMANDS="${FAKES}/commands"
FAILURES=0

trap 'rm -rf "${FAKES}"' EXIT

installRecordingGit() {
   mkdir -p "${FAKES}/bin"
   cat > "${FAKES}/bin/git" <<SCRIPT
#!/bin/bash
if [ "\$3" == "rev-parse" ]; then
   echo "commit-before-the-patches"
   exit 0
fi
if [ "\$3 \$4 \$5 \$6" == "diff --name-only commit-before-the-patches HEAD" ]; then
   printf '%b\\n' "\${CHANGED_FILES:-cpp/Interim/cpu/ALU.cpp}"
   exit 0
fi
echo "git \$*" >> "${RECORDED_COMMANDS}"
if [ "git \$*" == "\${FAILING_STEP:-}" ]; then
   exit 1
fi
if [ "\$3" == "diff" ]; then
   exit "\${JAVA_CHANGED_STATUS:-1}"
fi
SCRIPT
   chmod +x "${FAKES}/bin/git"
}

installFakeClock() {
   cat > "${FAKES}/bin/date" <<SCRIPT
#!/bin/bash
now="\$(cat "${FAKES}/clock")"
echo "\$((now + \${CLOCK_STEP:-10}))" > "${FAKES}/clock"
echo "\${now}"
SCRIPT
   chmod +x "${FAKES}/bin/date"
}

recordingStep() {
   echo "$*" >> "${RECORDED_COMMANDS}"
   [ "$*" != "${FAILING_STEP:-}" ]
}

runApplyPatches() {
   rm -f "${RECORDED_COMMANDS}"
   touch "${RECORDED_COMMANDS}"
   echo 1000 > "${FAKES}/clock"
   (
      export PATH="${FAKES}/bin:/usr/bin:/bin"
      source "${TESTS_HOME}/../tasks.sh"
      runToolsTests() { recordingStep runToolsTests "$@"; }
      runTests() { recordingStep runTests "$@"; }
      convertToJava() { recordingStep convertToJava "$@"; }
      compileJava() { recordingStep compileJava "$@"; }
      buildWasm() { recordingStep "CONTAINER_RUNTIME=${CONTAINER_RUNTIME:-}" buildWasm "$@"; }
      testWasm() { recordingStep "CONTAINER_RUNTIME=${CONTAINER_RUNTIME:-}" testWasm "$@"; }
      applyPatches "$@"
   ) > "${FAKES}/output" 2>&1 || echo "exit $?" >> "${RECORDED_COMMANDS}"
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

assertRecorded() {
   assertEquals "$1" "$(cat "${RECORDED_COMMANDS}")" "$2"
}

assertOutput() {
   assertEquals "$1" "$(grep -v -E '^apply-patches( summary)?: ' "${FAKES}/output")" "$2"
}

assertSummary() {
   assertEquals "$1" "$(grep '^apply-patches summary: ' "${FAKES}/output")" "$2"
}

assertTimes() {
   assertEquals "$1" "$(grep '^apply-patches: ' "${FAKES}/output")" "$2"
}

assertTimedSteps() {
   assertEquals "$1" "$(sed -E -n -e 's/^apply-patches: (.*) (took|FAILED after) .*/\1/p' "${FAKES}/output")" "$2"
}

installRecordingGit
installFakeClock

USAGE="Usage: ./apply-patches.sh tmp/<name>.mbox \"<commit message for the regenerated Java SDK>\""

runApplyPatches
assertRecorded "exit 1" "applyPatches without arguments runs nothing"
assertOutput "${USAGE}" "applyPatches without arguments says how to call it"

runApplyPatches tmp/input-queue.mbox
assertRecorded "exit 1" "applyPatches without the Java SDK commit message runs nothing"
assertOutput "${USAGE}" "applyPatches without the Java SDK commit message says how to call it"

runApplyPatches tmp/input-queue.mbox ""
assertRecorded "exit 1" "applyPatches with an empty Java SDK commit message runs nothing"

JAVA_CHANGED_STATUS=1 runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK for the input pacing"
assertRecorded "git -C ${ROOT} am tmp/input-queue.mbox
runTests release
convertToJava
compileJava
git -C ${ROOT} add java
git -C ${ROOT} diff --cached --quiet -- java
git -C ${ROOT} commit -m Regenerate the Java SDK for the input pacing
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
   "applyPatches applies the mbox, tests release, regenerates and compiles the Java SDK, commits it, builds and tests the wasm in docker and pushes"

JAVA_CHANGED_STATUS=0 runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK for the input pacing"
assertRecorded "git -C ${ROOT} am tmp/input-queue.mbox
runTests release
convertToJava
compileJava
git -C ${ROOT} add java
git -C ${ROOT} diff --cached --quiet -- java
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
   "applyPatches makes no Java SDK commit when the conversion changed nothing in java/"

CONTAINER_RUNTIME=podman runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK"
assertEquals "CONTAINER_RUNTIME=podman buildWasm" "$(sed -n 8p "${RECORDED_COMMANDS}")" \
   "applyPatches keeps a CONTAINER_RUNTIME already set"

CHANGED_FILES="resources/README.md\nREADME.md" runApplyPatches tmp/readme.mbox "Regenerate the Java SDK"
assertRecorded "git -C ${ROOT} am tmp/readme.mbox
git -C ${ROOT} push" \
   "applyPatches only applies and pushes patches that change nothing in cpp/, java/, Emscripten/, tools/, iOS/ nor the root scripts"
assertOutput "No change in tools/, iOS/ nor the root scripts: the tools tests are skipped.
No change in cpp/: the release tests are skipped.
No change in cpp/Interim/ nor java/: the Java SDK is not regenerated.
No change in cpp/ nor Emscripten/: the wasm is not built nor tested." \
   "applyPatches says which steps it skips"

assertRunsOnlyToolsTestsFor() {
   CHANGED_FILES="$1" runApplyPatches tmp/scripts.mbox "Regenerate the Java SDK"
   assertRecorded "git -C ${ROOT} am tmp/scripts.mbox
runToolsTests
git -C ${ROOT} push" \
      "applyPatches only runs the tools tests for patches that change only $1"
}

assertRunsOnlyToolsTestsFor "tools/fetch-resources.sh\nresources/MANIFEST.sha256"
assertRunsOnlyToolsTestsFor "apply-patches.sh"
assertRunsOnlyToolsTestsFor "iOS/Interim/Info.plist"

CHANGED_FILES="Emscripten/InterimEmscripten/InterimEmscripten/AltoIIRunner.cpp" runApplyPatches tmp/web.mbox "Regenerate the Java SDK"
assertRecorded "git -C ${ROOT} am tmp/web.mbox
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
   "applyPatches only builds and tests the wasm for patches that change only Emscripten/"

CHANGED_FILES="java/InterimBabel/src/com/consultar/interim/babel/InterimBabel.java" JAVA_CHANGED_STATUS=1 runApplyPatches tmp/babel.mbox "Regenerate the Java SDK"
assertRecorded "git -C ${ROOT} am tmp/babel.mbox
convertToJava
compileJava
git -C ${ROOT} add java
git -C ${ROOT} diff --cached --quiet -- java
git -C ${ROOT} commit -m Regenerate the Java SDK
git -C ${ROOT} push" \
   "applyPatches only regenerates the Java SDK for patches that change only java/"

CHANGED_FILES="cpp/InterimTests/src/cpu/ALUTest.cpp" runApplyPatches tmp/tests.mbox "Regenerate the Java SDK"
assertRecorded "git -C ${ROOT} am tmp/tests.mbox
runTests release
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
   "applyPatches does not regenerate the Java SDK for patches outside cpp/Interim/, which Babel converts"

CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox "Regenerate the Java SDK"
assertTimes "apply-patches: all steps started at epoch 1000
apply-patches: git am started at epoch 1010
apply-patches: git am took 10 s (0m10s), ended at epoch 1020
apply-patches: git push started at epoch 1030
apply-patches: git push took 10 s (0m10s), ended at epoch 1040
apply-patches: all steps took 50 s (0m50s), ended at epoch 1050" \
   "applyPatches logs the epoch when each step and the whole run start and end, and how long they took"

CLOCK_STEP=377 CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox "Regenerate the Java SDK"
assertEquals "apply-patches: all steps took 1885 s (31m25s), ended at epoch 2885" "$(grep '^apply-patches: all steps took' "${FAKES}/output")" \
   "applyPatches tells long durations in minutes and seconds too"

JAVA_CHANGED_STATUS=1 runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK"
assertTimedSteps "git am
release tests
Java conversion
Java compile
Java SDK commit
wasm build
wasm browser tests
git push
all steps" \
   "applyPatches times each step it runs"

FAILING_STEP="runTests release" runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK"
assertEquals "apply-patches: release tests FAILED after 10 s (0m10s), ended at epoch 1040
apply-patches: all steps FAILED after 50 s (0m50s), ended at epoch 1050" \
   "$(grep '^apply-patches: .*FAILED after' "${FAKES}/output")" \
   "applyPatches logs how long the failing step and the whole run took"

CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox "Regenerate the Java SDK"
assertSummary "apply-patches summary: git am took 10 s (0m10s)
apply-patches summary: git push took 10 s (0m10s)
apply-patches summary: all steps took 50 s (0m50s)" \
   "applyPatches ends with a summary of how long each step took, easy to find in a long output"
assertEquals "apply-patches summary: all steps took 50 s (0m50s)" "$(tail -n 1 "${FAKES}/output")" \
   "applyPatches prints the summary last"

FAILING_STEP="runTests release" runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK"
assertSummary "apply-patches summary: git am took 10 s (0m10s)
apply-patches summary: release tests FAILED after 10 s (0m10s)
apply-patches summary: all steps FAILED after 50 s (0m50s)" \
   "applyPatches ends with the summary also when a step fails"

runApplyPatches
assertTimes "" "applyPatches without arguments times nothing"
assertSummary "" "applyPatches without arguments prints no summary"

assertStopsAt() {
   local failingStep="$1"
   FAILING_STEP="${failingStep}" runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK"
   assertEquals "${failingStep}" "$(tail -n 2 "${RECORDED_COMMANDS}" | head -n 1)" \
      "applyPatches stops right after '${failingStep}' fails"
   assertEquals "exit 1" "$(tail -n 1 "${RECORDED_COMMANDS}")" \
      "applyPatches fails when '${failingStep}' fails"
}

assertStopsAt "git -C ${ROOT} am tmp/input-queue.mbox"
assertStopsAt "runTests release"
assertStopsAt "convertToJava"
assertStopsAt "compileJava"
assertStopsAt "git -C ${ROOT} add java"
assertStopsAt "git -C ${ROOT} commit -m Regenerate the Java SDK"
assertStopsAt "CONTAINER_RUNTIME=docker buildWasm"
assertStopsAt "CONTAINER_RUNTIME=docker testWasm release"
assertStopsAt "git -C ${ROOT} push"

[ "${FAILURES}" -eq 0 ]
