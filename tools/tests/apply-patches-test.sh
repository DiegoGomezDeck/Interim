#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
RECORDED_COMMANDS="${FAKES}/commands"
WORKTREE="${FAKES}/worktree"
SANDBOX="${FAKES}/sandbox"
VERIFIED_TREES="${FAKES}/cache/verified-trees"
FAILURES=0

trap 'rm -rf "${FAKES}"' EXIT

installRecordingGit() {
   mkdir -p "${FAKES}/bin"
   cat > "${FAKES}/bin/git" <<SCRIPT
#!/bin/bash
if [ "\$3 \$4" == "rev-parse HEAD^{tree}" ]; then
   echo "\${TREE:-tree-of-the-patches}"
   exit 0
fi
if [ "\$3" == "status" ]; then
   printf '%s' "\${UNCOMMITTED_CHANGES:-}"
   exit 0
fi
if [ "\$3 \$2" == "rev-parse ${ROOT}" ]; then
   echo "commit-before-the-patches"
   exit 0
fi
if [ "\$3" == "rev-parse" ]; then
   echo "commit-of-the-patches"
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

installFakeTemporaryDirectory() {
   cat > "${FAKES}/bin/mktemp" <<SCRIPT
#!/bin/bash
mkdir -p "${WORKTREE}"
echo "${WORKTREE}"
SCRIPT
   chmod +x "${FAKES}/bin/mktemp"
}

landingOf() {
   echo "git -C ${ROOT} worktree add --detach ${WORKTREE} HEAD
git -C ${WORKTREE} am ${ROOT}/$1
git -C ${ROOT} merge --ff-only commit-of-the-patches
git -C ${ROOT} worktree remove --force ${WORKTREE}"
}

recordingStep() {
   echo "$*" >> "${RECORDED_COMMANDS}"
   [ "$*" != "${FAILING_STEP:-}" ]
}

meetTheOtherTests() {
   local attempt
   [ -n "${TESTS_MEET:-}" ] || return 0
   touch "${FAKES}/started-$1"
   for attempt in 1 2 3 4 5 6 7 8 9 10; do
      [ ! -e "${FAKES}/started-$2" ] || { touch "${FAKES}/$1-met-$2"; return 0; }
      sleep 0.5
   done
}

runApplyPatches() {
   [ -n "${KEEP_VERIFIED_TREES:-}" ] || rm -f "${VERIFIED_TREES}"
   rm -f "${RECORDED_COMMANDS}" "${FAKES}"/started-* "${FAKES}"/*-met-*
   touch "${RECORDED_COMMANDS}"
   echo 1000 > "${FAKES}/clock"
   (
      export PATH="${FAKES}/bin:/usr/bin:/bin"
      export INTERIM_VERIFIED_TREES="${VERIFIED_TREES}"
      source "${TESTS_HOME}/../tasks.sh"
      runToolsTests() { meetTheOtherTests tools release; recordingStep runToolsTests "$@"; }
      runTests() { meetTheOtherTests release tools; recordingStep runTests "$@"; }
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

summarySteps() {
   sed -E -n -e '/all steps/d' -e 's/^apply-patches summary: (.*) (took|FAILED after) .*/\1/p' "${FAKES}/output" | sort
}

assertTimedSteps() {
   assertEquals "$1" "$(sed -E -n -e 's/^apply-patches: (.*) (took|FAILED after) .*/\1/p' "${FAKES}/output")" "$2"
}

installRecordingGit
installFakeClock
installFakeTemporaryDirectory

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
assertRecorded "$(landingOf tmp/input-queue.mbox)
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
assertRecorded "$(landingOf tmp/input-queue.mbox)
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
assertEquals "CONTAINER_RUNTIME=podman buildWasm" "$(sed -n 11p "${RECORDED_COMMANDS}")" \
   "applyPatches keeps a CONTAINER_RUNTIME already set"

CHANGED_FILES="resources/README.md\nREADME.md" runApplyPatches tmp/readme.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/readme.mbox)
git -C ${ROOT} push" \
   "applyPatches only applies and pushes patches that change nothing in cpp/, java/, Emscripten/, tools/, iOS/ nor the root scripts"
assertOutput "No change in tools/, iOS/ nor the root scripts: the tools tests are skipped.
No change in cpp/: the release tests are skipped.
No change in cpp/Interim/, cpp/InterimShared/ nor java/: the Java SDK is not regenerated.
No change in cpp/ nor Emscripten/: the wasm is not built nor tested." \
   "applyPatches says which steps it skips"

assertRunsOnlyToolsTestsFor() {
   CHANGED_FILES="$1" runApplyPatches tmp/scripts.mbox "Regenerate the Java SDK"
   assertRecorded "$(landingOf tmp/scripts.mbox)
runToolsTests
git -C ${ROOT} push" \
      "applyPatches only runs the tools tests for patches that change only $1"
}

assertRunsOnlyToolsTestsFor "tools/fetch-resources.sh\nresources/MANIFEST.sha256"
assertRunsOnlyToolsTestsFor "apply-patches.sh"
assertRunsOnlyToolsTestsFor "iOS/Interim/Info.plist"

CHANGED_FILES="Emscripten/InterimEmscripten/InterimEmscripten/AltoIIRunner.cpp" runApplyPatches tmp/web.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/web.mbox)
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
   "applyPatches only builds and tests the wasm for patches that change only Emscripten/"

CHANGED_FILES="java/InterimBabel/src/com/consultar/interim/babel/InterimBabel.java" JAVA_CHANGED_STATUS=1 runApplyPatches tmp/babel.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/babel.mbox)
convertToJava
compileJava
git -C ${ROOT} add java
git -C ${ROOT} diff --cached --quiet -- java
git -C ${ROOT} commit -m Regenerate the Java SDK
git -C ${ROOT} push" \
   "applyPatches only regenerates the Java SDK for patches that change only java/"

CHANGED_FILES="cpp/InterimShared/RunJSON.cpp" JAVA_CHANGED_STATUS=1 runApplyPatches tmp/runs.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/runs.mbox)
runTests release
convertToJava
compileJava
git -C ${ROOT} add java
git -C ${ROOT} diff --cached --quiet -- java
git -C ${ROOT} commit -m Regenerate the Java SDK
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
   "applyPatches regenerates the Java SDK for patches that change cpp/InterimShared/, which Babel converts too"

CHANGED_FILES="cpp/InterimTests/src/cpu/ALUTest.cpp" runApplyPatches tmp/tests.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/tests.mbox)
runTests release
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
   "applyPatches does not regenerate the Java SDK for patches outside cpp/Interim/ and cpp/InterimShared/, which Babel converts"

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

FAILING_STEP="git -C ${WORKTREE} am ${ROOT}/tmp/input-queue.mbox" runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK"
assertRecorded "git -C ${ROOT} worktree add --detach ${WORKTREE} HEAD
git -C ${WORKTREE} am ${ROOT}/tmp/input-queue.mbox
git -C ${WORKTREE} am --abort
git -C ${ROOT} worktree remove --force ${WORKTREE}
exit 1" \
   "applyPatches aborts a failing git am in its worktree, removes the worktree and fails without touching the checkout"

FAILING_STEP="git -C ${ROOT} merge --ff-only commit-of-the-patches" runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/input-queue.mbox)
exit 1" \
   "applyPatches removes the worktree and fails when the checkout cannot fast forward to the patches"

FAILING_STEP="git -C ${ROOT} worktree add --detach ${WORKTREE} HEAD" runApplyPatches tmp/input-queue.mbox "Regenerate the Java SDK"
assertRecorded "git -C ${ROOT} worktree add --detach ${WORKTREE} HEAD
git -C ${ROOT} worktree remove --force ${WORKTREE}
exit 1" \
   "applyPatches fails when it cannot add the worktree"

assertStopsAt "runTests release"
assertStopsAt "convertToJava"
assertStopsAt "compileJava"
assertStopsAt "git -C ${ROOT} add java"
assertStopsAt "git -C ${ROOT} commit -m Regenerate the Java SDK"
assertStopsAt "CONTAINER_RUNTIME=docker buildWasm"
assertStopsAt "CONTAINER_RUNTIME=docker testWasm release"
assertStopsAt "git -C ${ROOT} push"

TOOLS_AND_CORE="tools/tasks.sh\ncpp/InterimTests/src/cpu/ALUTest.cpp"

TESTS_MEET=1 CHANGED_FILES="${TOOLS_AND_CORE}" runApplyPatches tmp/both.mbox "Regenerate the Java SDK"
assertEquals "release-met-tools
tools-met-release" "$(cd "${FAKES}" && ls | grep -e '-met-' || true)" \
   "applyPatches runs the tools tests while the release tests run when the patches change both"
assertEquals "runTests release
runToolsTests" "$(grep '^run' "${RECORDED_COMMANDS}" | sort)" \
   "applyPatches runs the tools tests and the release tests once each"
assertEquals "git am
git push
release tests
tools tests
wasm browser tests
wasm build" "$(summarySteps)" \
   "applyPatches' summary has the time of the tools tests that ran while the release tests did"

assertBothTestsRunAndItStopsWhen() {
   local failingStep="$1"
   FAILING_STEP="${failingStep}" CHANGED_FILES="${TOOLS_AND_CORE}" runApplyPatches tmp/both.mbox "Regenerate the Java SDK"
   assertEquals "exit 1
runTests release
runToolsTests" "$(grep -v '^git' "${RECORDED_COMMANDS}" | sort)" \
      "applyPatches lets both tests end, then stops, when '${failingStep}' fails while the other runs"
}

assertBothTestsRunAndItStopsWhen "runToolsTests"
assertBothTestsRunAndItStopsWhen "runTests release"

verifiedTrees() {
   cat "${VERIFIED_TREES}" 2> /dev/null || true
}

runApplyPatches tmp/verified.mbox "Regenerate the Java SDK"
assertEquals "tree-of-the-patches" "$(verifiedTrees)" \
   "applyPatches records the tree that passed every check"

KEEP_VERIFIED_TREES=1 runApplyPatches tmp/verified.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/verified.mbox)
CONTAINER_RUNTIME=docker buildWasm
git -C ${ROOT} push" \
   "applyPatches only builds the wasm and pushes when the tree already passed every check on this computer"
assertOutput "This tree already passed every check on this computer: the tests and the Java SDK are skipped." \
   "applyPatches says that it skips the checks of a verified tree"

KEEP_VERIFIED_TREES=1 CHANGED_FILES="tools/tasks.sh" runApplyPatches tmp/verified.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/verified.mbox)
git -C ${ROOT} push" \
   "applyPatches builds no wasm for a verified tree whose patches do not change it"

KEEP_VERIFIED_TREES=1 TREE="tree" CHANGED_FILES="tools/tasks.sh" runApplyPatches tmp/other.mbox "Regenerate the Java SDK"
assertRecorded "$(landingOf tmp/other.mbox)
runToolsTests
git -C ${ROOT} push" \
   "applyPatches runs the checks of any other tree, also one whose name is part of a verified one"

FAILING_STEP="CONTAINER_RUNTIME=docker testWasm release" runApplyPatches tmp/failing.mbox "Regenerate the Java SDK"
assertEquals "" "$(verifiedTrees)" "applyPatches records no tree when a check fails"

UNCOMMITTED_CHANGES=" M cpp/Interim/cpu/ALU.cpp" runApplyPatches tmp/dirty.mbox "Regenerate the Java SDK"
assertEquals "" "$(verifiedTrees)" \
   "applyPatches records no tree when the checkout has uncommitted changes, as the checks ran with them"

FAILING_STEP="git -C ${ROOT} push" runApplyPatches tmp/no-remote.mbox "Regenerate the Java SDK"
assertEquals "tree-of-the-patches" "$(verifiedTrees)" \
   "applyPatches records the verified tree before it pushes, as a clone with no remote cannot push"

sandboxGit() {
   git -C "${SANDBOX}/checkout" -c user.name=Tester -c user.email=tester@example.com "$@"
}

makeSandbox() {
   rm -rf "${SANDBOX}"
   mkdir -p "${SANDBOX}/checkout/java"
   git init -q --bare "${SANDBOX}/origin.git"
   git init -q "${SANDBOX}/checkout"
   echo "first line" > "${SANDBOX}/checkout/README.md"
   echo "class Sdk {}" > "${SANDBOX}/checkout/java/Sdk.java"
   sandboxGit add README.md java
   sandboxGit commit -q -m "Start the sandbox"
   sandboxGit remote add origin "${SANDBOX}/origin.git"
   sandboxGit push -q -u origin HEAD 2> /dev/null
}

writeMbox() {
   local name="$1" file="$2" patch
   shift 2
   for patch in "$@"; do
      echo "${patch}" >> "${SANDBOX}/checkout/${file}"
      sandboxGit commit -q -a -m "${patch}"
   done
   sandboxGit format-patch -q --stdout "HEAD~$#" > "${SANDBOX}/${name}"
   sandboxGit reset -q --hard "HEAD~$#"
}

writeUnappliableMbox() {
   writeMbox unappliable.mbox README.md "Add a line" "Add another line"
   sed -e 's/^ first line$/ a line that is not there/' "${SANDBOX}/unappliable.mbox" > "${SANDBOX}/edited.mbox"
   mv "${SANDBOX}/edited.mbox" "${SANDBOX}/unappliable.mbox"
}

lockIndexFor() {
   touch "${SANDBOX}/checkout/.git/index.lock"
   (sleep "$1"; rm -f "${SANDBOX}/checkout/.git/index.lock") > /dev/null 2>&1 &
}

installIndexLockingHook() {
   cat > "${SANDBOX}/checkout/.git/hooks/post-applypatch" <<SCRIPT
#!/bin/bash
if [ ! -e "${SANDBOX}/locked-once" ]; then
   touch "${SANDBOX}/locked-once" "${SANDBOX}/checkout/.git/index.lock"
   (sleep 2; rm -f "${SANDBOX}/checkout/.git/index.lock") > /dev/null 2>&1 &
fi
SCRIPT
   chmod +x "${SANDBOX}/checkout/.git/hooks/post-applypatch"
}

runApplyPatchesInSandbox() {
   echo "exit 0" > "${SANDBOX}/status"
   (
      export INTERIM_VERIFIED_TREES="${SANDBOX}/verified-trees"
      export GIT_AUTHOR_NAME=Tester GIT_AUTHOR_EMAIL=tester@example.com
      export GIT_COMMITTER_NAME=Tester GIT_COMMITTER_EMAIL=tester@example.com
      source "${TESTS_HOME}/../tasks.sh"
      ROOT="${SANDBOX}/checkout"
      runTests() { :; }
      runToolsTests() { echo "ran the tools tests"; }
      convertToJava() { echo "class Sdk { int regenerated; }" > "${ROOT}/java/Sdk.java"; lockIndexFor 2; }
      compileJava() { :; }
      buildWasm() { :; }
      testWasm() { :; }
      applyPatches "$@"
   ) > "${SANDBOX}/output" 2>&1 || echo "exit $?" > "${SANDBOX}/status"
}

sandboxSubjects() {
   sandboxGit log --format=%s
}

makeSandbox
writeMbox patches.mbox README.md "Add a line" "Add another line" "Add a third line"
installIndexLockingHook
runApplyPatchesInSandbox "${SANDBOX}/patches.mbox" "Regenerate the Java SDK"
assertEquals "exit 0" "$(cat "${SANDBOX}/status")" \
   "applyPatches lands an mbox while another process locks the checkout's index during git am"
assertEquals "Add a third line
Add another line
Add a line
Start the sandbox" "$(sandboxSubjects)" \
   "applyPatches applies every patch of the mbox though another process locked the checkout's index during git am"
assertEquals "$(sandboxGit rev-parse HEAD)" "$(git -C "${SANDBOX}/origin.git" rev-parse HEAD)" \
   "applyPatches pushes the patches it applied in its worktree"
assertEquals "1" "$(sandboxGit worktree list | wc -l | tr -d ' ')" \
   "applyPatches leaves no worktree behind after landing an mbox"

makeSandbox
writeMbox patches.mbox README.md "Add a line" "Add another line"
lockIndexFor 2
runApplyPatchesInSandbox "${SANDBOX}/patches.mbox" "Regenerate the Java SDK"
assertEquals "exit 0" "$(cat "${SANDBOX}/status")" \
   "applyPatches waits for the checkout's index to be unlocked to fast forward it"
assertEquals "Add another line
Add a line
Start the sandbox" "$(sandboxSubjects)" \
   "applyPatches fast forwards the checkout once its index is unlocked"

makeSandbox
writeUnappliableMbox
headBefore="$(sandboxGit rev-parse HEAD)"
runApplyPatchesInSandbox "${SANDBOX}/unappliable.mbox" "Regenerate the Java SDK"
assertEquals "failed" "$(grep -q '^exit 0$' "${SANDBOX}/status" && echo "landed" || echo "failed")" \
   "applyPatches fails when git am fails"
assertEquals "${headBefore}" "$(sandboxGit rev-parse HEAD)" \
   "applyPatches leaves the checkout's HEAD where it was when git am fails"
assertEquals "no git am in progress" "$([ -e "${SANDBOX}/checkout/.git/rebase-apply" ] && echo "git am in progress" || echo "no git am in progress")" \
   "applyPatches leaves no git am in progress in the checkout when git am fails"
assertEquals "1" "$(sandboxGit worktree list | wc -l | tr -d ' ')" \
   "applyPatches leaves no worktree behind when git am fails"

makeSandbox
writeMbox java.mbox java/Sdk.java "// Change the SDK sources"
runApplyPatchesInSandbox "${SANDBOX}/java.mbox" "Regenerate the Java SDK"
assertEquals "exit 0" "$(cat "${SANDBOX}/status")" \
   "applyPatches commits the regenerated Java SDK while another process locks the checkout's index"
assertEquals "Regenerate the Java SDK
// Change the SDK sources
Start the sandbox" "$(sandboxSubjects)" \
   "applyPatches commits the regenerated Java SDK once the checkout's index is unlocked"

sandboxGit format-patch -q --stdout HEAD~2 > "${SANDBOX}/verified.mbox"
sandboxGit reset -q --hard HEAD~2
sandboxGit push -q --force origin HEAD 2> /dev/null
runApplyPatchesInSandbox "${SANDBOX}/verified.mbox" "Regenerate the Java SDK"
assertEquals "exit 0 1" "$(cat "${SANDBOX}/status") $(grep -c '^This tree already passed' "${SANDBOX}/output")" \
   "applyPatches skips the checks of an mbox exported, with its Java SDK commit, from the checkout that passed them"
assertEquals "Regenerate the Java SDK
// Change the SDK sources
Start the sandbox" "$(sandboxSubjects)" \
   "applyPatches makes no other Java SDK commit for a verified mbox that has its own"

[ "${FAILURES}" -eq 0 ]
