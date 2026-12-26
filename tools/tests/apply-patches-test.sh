#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
RECORDED_COMMANDS="${FAKES}/commands"
WORKTREE="${FAKES}/worktree"
SANDBOX="${FAKES}/sandbox"
VERIFIED_TREES="${FAKES}/cache/verified-trees"

trap 'rm -rf "${FAKES}"' EXIT
unset INTERIM_WARNINGS_STOP_THE_BUILD

installRecordingGit() {
   mkdir -p "${FAKES}/bin"
   cat > "${FAKES}/bin/git" <<SCRIPT
#!/bin/bash
if [ "\$3 \$4" == "rev-parse commit-before-the-patches^{tree}" ]; then
   echo "tree-before-the-patches"
   exit 0
fi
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
[ "\$*" == "-d" ] || exec /usr/bin/mktemp "\$@"
mkdir -p "${WORKTREE}"
echo "${WORKTREE}"
SCRIPT
   chmod +x "${FAKES}/bin/mktemp"
}

takingCommitsOfTheRemote() {
   echo "git -C ${ROOT} fetch
git -C ${ROOT} merge --ff-only @{upstream}"
}

landingOf() {
   takingCommitsOfTheRemote
   echo "git -C ${ROOT} worktree add --detach ${WORKTREE} HEAD
git -C ${WORKTREE} am ${ROOT}/$1
git -C ${ROOT} merge --ff-only commit-of-the-patches
git -C ${ROOT} worktree remove --force ${WORKTREE}"
}

warningsStopTheBuild() {
   bash -c 'echo "${INTERIM_WARNINGS_STOP_THE_BUILD:-no}"'
}

recordingStep() {
   echo "$1 $(warningsStopTheBuild)" >> "${FAKES}/warnings-stop-each-step"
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

waitUntilRecorded() {
   local attempt
   for attempt in $(seq 1 50); do
      ! grep -q -x -F -e "$1" "${RECORDED_COMMANDS}" || return 0
      sleep 0.1
   done
}

runApplyPatches() {
   [ -n "${KEEP_VERIFIED_TREES:-}" ] || rm -f "${VERIFIED_TREES}"
   rm -f "${RECORDED_COMMANDS}" "${FAKES}"/warnings-stop-* "${FAKES}"/started-* "${FAKES}"/*-met-*
   touch "${RECORDED_COMMANDS}"
   echo 1000 > "${FAKES}/clock"
   (
      export PATH="${FAKES}/bin:/usr/bin:/bin"
      export INTERIM_VERIFIED_TREES="${VERIFIED_TREES}"
      source "${TESTS_HOME}/../tasks.sh"
      runToolsTests() { meetTheOtherTests tools release; recordingStep runToolsTests "$@"; }
      runTests() { meetTheOtherTests release tools; waitUntilRecorded runToolsTests; recordingStep runTests "$@"; }
      releaseTestsMissingSomething() { printf '%s' "${MISSING_TESTS:-}"; }
      buildWasm() { recordingStep "CONTAINER_RUNTIME=${CONTAINER_RUNTIME:-}" buildWasm "$@"; }
      testWasm() { recordingStep "CONTAINER_RUNTIME=${CONTAINER_RUNTIME:-}" testWasm "$@"; }
      applyPatches "$@" || exit
      warningsStopTheBuild > "${FAKES}/warnings-stop-later-builds"
   ) > "${FAKES}/output" 2>&1 || echo "exit $?" >> "${RECORDED_COMMANDS}"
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

USAGE="Usage: ./apply-patches.sh tmp/<name>.mbox"

runApplyPatches
assertRecorded "exit 1" "applyPatches without arguments runs nothing"
assertOutput "${USAGE}" "applyPatches without arguments says how to call it"

runApplyPatches tmp/input-queue.mbox
assertRecorded "$(landingOf tmp/input-queue.mbox)
runToolsTests
runTests release
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
   "applyPatches applies the mbox, tests the tools and release, builds and tests the wasm in docker and pushes"

assertEquals "CONTAINER_RUNTIME=docker yes
runTests yes
runToolsTests yes" "$(LC_ALL=C sort -u "${FAKES}/warnings-stop-each-step")" \
   "applyPatches makes a C++ warning stop every build of its checks"
assertEquals "no" "$(cat "${FAKES}/warnings-stop-later-builds")" \
   "applyPatches leaves the builds that come after it as they were, going on after a warning"

CONTAINER_RUNTIME=podman runApplyPatches tmp/input-queue.mbox
assertEquals "CONTAINER_RUNTIME=podman buildWasm" "$(sed -n 9p "${RECORDED_COMMANDS}")" \
   "applyPatches keeps a CONTAINER_RUNTIME already set"

assertRunsOnlyToolsTestsFor() {
   CHANGED_FILES="$1" runApplyPatches tmp/scripts.mbox
   assertRecorded "$(landingOf tmp/scripts.mbox)
runToolsTests
git -C ${ROOT} push" \
      "applyPatches only runs the tools tests, which watch every folder, for patches that change only $1"
}

assertRunsOnlyToolsTestsFor "tools/fetch-resources.sh\nresources/MANIFEST.sha256"
assertRunsOnlyToolsTestsFor "apply-patches.sh"
assertRunsOnlyToolsTestsFor "iOS/Interim/Info.plist"
assertRunsOnlyToolsTestsFor "java/InterimBabel/convert.sh"
assertRunsOnlyToolsTestsFor "resources/README.md\nREADME.md"
assertOutput "No change in cpp/, resources/runs/, resources/rooms/ nor resources/help/: the release tests are skipped.
No change in cpp/, Emscripten/, resources/runs/, resources/rooms/ nor resources/help/: the wasm is not built nor tested.
The changes did not need every check, and the tree before them is not verified: the tree is not recorded as verified." \
   "applyPatches says which steps it skips, and that the tree is not recorded"

assertTestsToolsAndWasmFor() {
   CHANGED_FILES="$1" runApplyPatches tmp/web.mbox
   assertRecorded "$(landingOf tmp/web.mbox)
runToolsTests
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
      "applyPatches tests the tools and builds and tests the wasm for patches that change only $1"
}

assertTestsToolsAndWasmFor "Emscripten/InterimEmscripten/InterimEmscripten/AltoIIRunner.cpp"

assertTestsAllFor() {
   CHANGED_FILES="$1" runApplyPatches tmp/tests.mbox
   assertRecorded "$(landingOf tmp/tests.mbox)
runToolsTests
runTests release
CONTAINER_RUNTIME=docker buildWasm
CONTAINER_RUNTIME=docker testWasm release
git -C ${ROOT} push" \
      "applyPatches tests the tools, release and the wasm for patches that change only $1"
}

assertTestsAllFor "cpp/InterimTests/src/cpu/ALUTest.cpp"
assertTestsAllFor "resources/runs/xmsmall.json"
assertTestsAllFor "resources/rooms/two-stations.json"
assertTestsAllFor "resources/help/rooms/two-stations.html"

CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox
assertTimes "apply-patches: all steps started at epoch 1000
apply-patches: git fetch started at epoch 1010
apply-patches: git fetch took 10 s (0m10s), ended at epoch 1020
apply-patches: git am started at epoch 1030
apply-patches: git am took 10 s (0m10s), ended at epoch 1040
apply-patches: tools tests started at epoch 1050
apply-patches: tools tests took 10 s (0m10s), ended at epoch 1060
apply-patches: git push started at epoch 1070
apply-patches: git push took 10 s (0m10s), ended at epoch 1080
apply-patches: all steps took 90 s (1m30s), ended at epoch 1090" \
   "applyPatches logs the epoch when each step and the whole run start and end, and how long they took"

CLOCK_STEP=377 CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox
assertEquals "apply-patches: all steps took 3393 s (56m33s), ended at epoch 4393" "$(grep '^apply-patches: all steps took' "${FAKES}/output")" \
   "applyPatches tells long durations in minutes and seconds too"

runApplyPatches tmp/input-queue.mbox
assertTimedSteps "git fetch
git am
release tests
tools tests
wasm build
wasm browser tests
git push
all steps" \
   "applyPatches times each step it runs"

FAILING_STEP="runToolsTests" CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox
assertEquals "apply-patches: tools tests FAILED after 10 s (0m10s), ended at epoch 1060
apply-patches: all steps FAILED after 70 s (1m10s), ended at epoch 1070" \
   "$(grep '^apply-patches: .*FAILED after' "${FAKES}/output")" \
   "applyPatches logs how long the failing step and the whole run took"

CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox
assertSummary "apply-patches summary: git fetch took 10 s (0m10s)
apply-patches summary: git am took 10 s (0m10s)
apply-patches summary: tools tests took 10 s (0m10s)
apply-patches summary: git push took 10 s (0m10s)
apply-patches summary: all steps took 90 s (1m30s)" \
   "applyPatches ends with a summary of how long each step took, easy to find in a long output"
assertEquals "apply-patches summary: all steps took 90 s (1m30s)" "$(tail -n 1 "${FAKES}/output")" \
   "applyPatches prints the summary last"

FAILING_STEP="runToolsTests" CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox
assertSummary "apply-patches summary: git fetch took 10 s (0m10s)
apply-patches summary: git am took 10 s (0m10s)
apply-patches summary: tools tests FAILED after 10 s (0m10s)
apply-patches summary: all steps FAILED after 70 s (1m10s)" \
   "applyPatches ends with the summary also when a step fails"

runApplyPatches
assertTimes "" "applyPatches without arguments times nothing"
assertSummary "" "applyPatches without arguments prints no summary"

assertStopsAt() {
   local failingStep="$1" ending="$2"
   FAILING_STEP="${failingStep}" runApplyPatches tmp/input-queue.mbox
   assertEquals "${ending}" "$(sed -e "1,/^${failingStep//\//\\/}\$/d" "${RECORDED_COMMANDS}")" \
      "applyPatches stops right after '${failingStep}' fails, and fails"
}

TAKEN_BACK="git -C ${ROOT} reset --keep commit-before-the-patches
exit 1"

FAILING_STEP="git -C ${WORKTREE} am ${ROOT}/tmp/input-queue.mbox" runApplyPatches tmp/input-queue.mbox
assertRecorded "$(takingCommitsOfTheRemote)
git -C ${ROOT} worktree add --detach ${WORKTREE} HEAD
git -C ${WORKTREE} am ${ROOT}/tmp/input-queue.mbox
git -C ${WORKTREE} am --abort
git -C ${ROOT} worktree remove --force ${WORKTREE}
exit 1" \
   "applyPatches aborts a failing git am in its worktree, removes the worktree and fails without touching the checkout"

FAILING_STEP="git -C ${ROOT} merge --ff-only commit-of-the-patches" runApplyPatches tmp/input-queue.mbox
assertRecorded "$(landingOf tmp/input-queue.mbox)
exit 1" \
   "applyPatches removes the worktree and fails when the checkout cannot fast forward to the patches"

FAILING_STEP="git -C ${ROOT} worktree add --detach ${WORKTREE} HEAD" runApplyPatches tmp/input-queue.mbox
assertRecorded "$(takingCommitsOfTheRemote)
git -C ${ROOT} worktree add --detach ${WORKTREE} HEAD
git -C ${ROOT} worktree remove --force ${WORKTREE}
exit 1" \
   "applyPatches fails when it cannot add the worktree"

assertStopsAt "CONTAINER_RUNTIME=docker buildWasm" "${TAKEN_BACK}"
assertStopsAt "CONTAINER_RUNTIME=docker testWasm release" "${TAKEN_BACK}"
assertStopsAt "git -C ${ROOT} push" "exit 1"

TESTS_MEET=1 runApplyPatches tmp/both.mbox
assertEquals "release-met-tools
tools-met-release" "$(cd "${FAKES}" && ls | grep -e '-met-' || true)" \
   "applyPatches runs the tools tests while the release tests run"
assertEquals "runTests release
runToolsTests" "$(grep '^run' "${RECORDED_COMMANDS}" | sort)" \
   "applyPatches runs the tools tests and the release tests once each"
assertEquals "git am
git fetch
git push
release tests
tools tests
wasm browser tests
wasm build" "$(summarySteps)" \
   "applyPatches' summary has the time of the tools tests that ran while the release tests did"

assertBothTestsRunAndItStopsWhen() {
   local failingStep="$1"
   FAILING_STEP="${failingStep}" runApplyPatches tmp/both.mbox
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

runApplyPatches tmp/verified.mbox
assertEquals "tree-of-the-patches" "$(verifiedTrees)" \
   "applyPatches records the tree that passed every check"

KEEP_VERIFIED_TREES=1 runApplyPatches tmp/verified.mbox
assertRecorded "$(landingOf tmp/verified.mbox)
CONTAINER_RUNTIME=docker buildWasm
git -C ${ROOT} push" \
   "applyPatches only builds the wasm and pushes when the tree already passed every check on this computer"
assertOutput "This tree already passed every check on this computer: the tests are skipped." \
   "applyPatches says that it skips the checks of a verified tree"

KEEP_VERIFIED_TREES=1 CHANGED_FILES="tools/tasks.sh" runApplyPatches tmp/verified.mbox
assertRecorded "$(landingOf tmp/verified.mbox)
git -C ${ROOT} push" \
   "applyPatches builds no wasm for a verified tree whose patches do not change it"

KEEP_VERIFIED_TREES=1 TREE="tree" CHANGED_FILES="tools/tasks.sh" runApplyPatches tmp/other.mbox
assertRecorded "$(landingOf tmp/other.mbox)
runToolsTests
git -C ${ROOT} push" \
   "applyPatches runs the checks of any other tree, also one whose name is part of a verified one"

FAILING_STEP="CONTAINER_RUNTIME=docker testWasm release" runApplyPatches tmp/failing.mbox
assertEquals "" "$(verifiedTrees)" "applyPatches records no tree when a check fails"

UNCOMMITTED_CHANGES=" M cpp/Interim/cpu/ALU.cpp" runApplyPatches tmp/dirty.mbox
assertEquals "" "$(verifiedTrees)" \
   "applyPatches records no tree when the checkout has uncommitted changes, as the checks ran with them"

assertEquals "The checkout has changes that are not committed: the tree is not recorded as verified." "$(grep 'not recorded' "${FAKES}/output" || true)" \
   "applyPatches says that uncommitted changes keep the tree from the record"

MISSING_TESTS="Smalltalk-80 boots" runApplyPatches tmp/missing.mbox
assertEquals "" "$(verifiedTrees)" \
   "applyPatches records no tree when something missing on this computer skipped a test"
assertEquals "Some tests were skipped, as something they need is missing here: the tree is not recorded as verified." "$(grep 'not recorded' "${FAKES}/output" || true)" \
   "applyPatches says that skipped tests keep the tree from the record"
assertEquals "git -C ${ROOT} push" "$(tail -n 1 "${RECORDED_COMMANDS}")" \
   "applyPatches pushes the patches though something missing skipped a test"

CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox
assertEquals "" "$(verifiedTrees)" \
   "applyPatches records no tree when its patches did not need every check and the tree before them is not verified"
assertEquals "The changes did not need every check, and the tree before them is not verified: the tree is not recorded as verified." "$(grep 'not recorded' "${FAKES}/output" || true)" \
   "applyPatches says that the tree before the patches keeps theirs from the record"

echo "tree-before-the-patches" > "${VERIFIED_TREES}"
KEEP_VERIFIED_TREES=1 MISSING_TESTS="Smalltalk-80 boots" CHANGED_FILES="README.md" runApplyPatches tmp/readme.mbox
assertEquals "tree-before-the-patches
tree-of-the-patches" "$(verifiedTrees)" \
   "applyPatches records the tree of patches that did not need every check over a tree that passed them all"

FAILING_STEP="git -C ${ROOT} push" runApplyPatches tmp/no-remote.mbox
assertEquals "tree-of-the-patches" "$(verifiedTrees)" \
   "applyPatches records the verified tree before it pushes, as a clone with no remote cannot push"

sandboxGit() {
   git -C "${SANDBOX}/checkout" -c user.name=Tester -c user.email=tester@example.com "$@"
}

makeSandbox() {
   rm -rf "${SANDBOX}"
   mkdir -p "${SANDBOX}/checkout"
   git init -q --bare "${SANDBOX}/origin.git"
   git init -q "${SANDBOX}/checkout"
   echo "first line" > "${SANDBOX}/checkout/README.md"
   mkdir "${SANDBOX}/checkout/cpp"
   echo "first line" > "${SANDBOX}/checkout/cpp/core.cpp"
   sandboxGit add README.md cpp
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
      runTests() { echo "ran the release tests"; ${WHILE_RELEASE_TESTS_RUN:-true}; }
      runToolsTests() { echo "ran the tools tests"; }
      releaseTestsMissingSomething() { :; }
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
runApplyPatchesInSandbox "${SANDBOX}/patches.mbox"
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
runApplyPatchesInSandbox "${SANDBOX}/patches.mbox"
assertEquals "exit 0" "$(cat "${SANDBOX}/status")" \
   "applyPatches waits for the checkout's index to be unlocked to fast forward it"
assertEquals "Add another line
Add a line
Start the sandbox" "$(sandboxSubjects)" \
   "applyPatches fast forwards the checkout once its index is unlocked"

makeSandbox
writeUnappliableMbox
headBefore="$(sandboxGit rev-parse HEAD)"
runApplyPatchesInSandbox "${SANDBOX}/unappliable.mbox"
assertEquals "failed" "$(grep -q '^exit 0$' "${SANDBOX}/status" && echo "landed" || echo "failed")" \
   "applyPatches fails when git am fails"
assertEquals "${headBefore}" "$(sandboxGit rev-parse HEAD)" \
   "applyPatches leaves the checkout's HEAD where it was when git am fails"
assertEquals "no git am in progress" "$([ -e "${SANDBOX}/checkout/.git/rebase-apply" ] && echo "git am in progress" || echo "no git am in progress")" \
   "applyPatches leaves no git am in progress in the checkout when git am fails"
assertEquals "1" "$(sandboxGit worktree list | wc -l | tr -d ' ')" \
   "applyPatches leaves no worktree behind when git am fails"

makeSandbox
writeMbox verified.mbox cpp/core.cpp "Change the core"
runApplyPatchesInSandbox "${SANDBOX}/verified.mbox"
sandboxGit reset -q --hard HEAD~1
sandboxGit push -q --force origin HEAD 2> /dev/null
runApplyPatchesInSandbox "${SANDBOX}/verified.mbox"
assertEquals "exit 0 1" "$(cat "${SANDBOX}/status") $(grep -c '^This tree already passed' "${SANDBOX}/output")" \
   "applyPatches skips the checks of an mbox that gives a tree that already passed them"

makeSandbox
echo "a line nobody checked" >> "${SANDBOX}/checkout/cpp/core.cpp"
sandboxGit commit -q -a -m "Change the core"
writeMbox readme.mbox README.md "Add a line"
runApplyPatchesInSandbox "${SANDBOX}/readme.mbox"
assertEquals "ran the release tests" "$(grep '^ran the release' "${SANDBOX}/output" || true)" \
   "applyPatches checks every change it is about to push, also the ones of earlier commits that the remote does not have"

makeSandbox
writeMbox core.mbox cpp/core.cpp "Change the core"
headBefore="$(sandboxGit rev-parse HEAD)"
echo "a line of the user" >> "${SANDBOX}/checkout/README.md"
WHILE_RELEASE_TESTS_RUN=false runApplyPatchesInSandbox "${SANDBOX}/core.mbox"
assertEquals "exit 1" "$(cat "${SANDBOX}/status")" \
   "applyPatches fails when a check of the patches fails"
assertEquals "${headBefore}" "$(sandboxGit rev-parse HEAD)" \
   "applyPatches takes the branch back to where it was when a check fails"
assertEquals " M README.md" "$(sandboxGit status --porcelain)" \
   "applyPatches keeps the changes that are not committed when it takes the branch back"
assertEquals "A check failed: the branch is back at ${headBefore}, without the patches." "$(grep '^A check failed' "${SANDBOX}/output" || true)" \
   "applyPatches says that it took the branch back"

commitWhileTheTestsRun() {
   echo "a line of the user" >> "${SANDBOX}/checkout/README.md"
   sandboxGit commit -q -a -m "Commit while the tests run"
}

commitThenFail() {
   commitWhileTheTestsRun
   return 1
}

makeSandbox
writeMbox core.mbox cpp/core.cpp "Change the core"
WHILE_RELEASE_TESTS_RUN=commitWhileTheTestsRun runApplyPatchesInSandbox "${SANDBOX}/core.mbox"
assertEquals "" "$(cat "${SANDBOX}/verified-trees" 2> /dev/null || true)" \
   "applyPatches records no tree when a commit moved the branch while the checks ran"
assertEquals "The branch moved while the checks ran: the tree is not recorded as verified." "$(grep 'not recorded' "${SANDBOX}/output" || true)" \
   "applyPatches says that a moved branch keeps the tree from the record"

makeSandbox
writeMbox core.mbox cpp/core.cpp "Change the core"
WHILE_RELEASE_TESTS_RUN=commitThenFail runApplyPatchesInSandbox "${SANDBOX}/core.mbox"
assertEquals "exit 1
Commit while the tests run
Change the core
Start the sandbox" "$(cat "${SANDBOX}/status"; sandboxSubjects)" \
   "applyPatches never drops a commit made while the checks ran: it leaves the branch as it is"
assertEquals "A check failed: the branch keeps the patches, as it moved while the checks ran." "$(grep '^A check failed' "${SANDBOX}/output" || true)" \
   "applyPatches says that it left the patches in the branch"

editWhileTheTestsRun() {
   echo "a line of the user" >> "${SANDBOX}/checkout/cpp/core.cpp"
   return 1
}

makeSandbox
writeMbox core.mbox cpp/core.cpp "Change the core"
WHILE_RELEASE_TESTS_RUN=editWhileTheTestsRun runApplyPatchesInSandbox "${SANDBOX}/core.mbox"
assertEquals "a line of the user" "$(tail -n 1 "${SANDBOX}/checkout/cpp/core.cpp")" \
   "applyPatches never drops an edit of a patched file made while the checks ran"
assertEquals "A check failed: the branch keeps the patches, as git could not take it back." "$(grep '^A check failed' "${SANDBOX}/output" || true)" \
   "applyPatches says that git could not take the branch back"

makeSandbox
sandboxGit branch -q --unset-upstream
writeMbox core.mbox cpp/core.cpp "Change the core"
runApplyPatchesInSandbox "${SANDBOX}/core.mbox"
assertEquals "ran the release tests" "$(grep '^ran the release' "${SANDBOX}/output" || true)" \
   "applyPatches checks the changes of the patches in a branch that follows no remote"

mergeAPullRequestOnTheRemote() {
   git clone -q "${SANDBOX}/origin.git" "${SANDBOX}/contributor"
   echo "a line of a contributor" >> "${SANDBOX}/contributor/cpp/core.cpp"
   git -C "${SANDBOX}/contributor" -c user.name=Contributor -c user.email=contributor@example.com \
      commit -q -a -m "Merge a pull request"
   git -C "${SANDBOX}/contributor" push -q 2> /dev/null
}

remoteSubjects() {
   git -C "${SANDBOX}/origin.git" log --format=%s
}

makeSandbox
writeMbox readme.mbox README.md "Add a line"
mergeAPullRequestOnTheRemote
runApplyPatchesInSandbox "${SANDBOX}/readme.mbox"
assertEquals "exit 0
Add a line
Merge a pull request
Start the sandbox" "$(cat "${SANDBOX}/status"; remoteSubjects)" \
   "applyPatches lands the patches on top of a pull request merged on the remote"
assertEquals "ran the release tests" "$(grep '^ran the release' "${SANDBOX}/output" || true)" \
   "applyPatches checks the commits it takes from the remote, as this computer has the ROMs and disks that the checks of a pull request lack"

makeSandbox
sandboxGit commit -q --allow-empty -m "Commit without pushing"
writeMbox readme.mbox README.md "Add a line"
mergeAPullRequestOnTheRemote
runApplyPatchesInSandbox "${SANDBOX}/readme.mbox"
assertEquals "exit 1
Commit without pushing
Start the sandbox" "$(cat "${SANDBOX}/status"; sandboxSubjects)" \
   "applyPatches applies nothing when both the branch and the remote have commits that the other lacks"
assertEquals "The branch could not take the commits of the remote: no patch was applied." "$(grep '^The branch could not' "${SANDBOX}/output" || true)" \
   "applyPatches says that it applied nothing, as the branch could not take the commits of the remote"

makeSandbox
writeMbox readme.mbox README.md "Add a line"
mv "${SANDBOX}/origin.git" "${SANDBOX}/unreachable.git"
runApplyPatchesInSandbox "${SANDBOX}/readme.mbox"
assertEquals "exit 1
Start the sandbox" "$(cat "${SANDBOX}/status"; sandboxSubjects)" \
   "applyPatches applies nothing when it cannot reach the remote, as it could not push at the end"

makeSandbox
sandboxGit commit -q --allow-empty -m "Commit without pushing"
writeMbox readme.mbox README.md "Add a line"
runApplyPatchesInSandbox "${SANDBOX}/readme.mbox"
assertEquals "exit 0
Add a line
Commit without pushing
Start the sandbox" "$(cat "${SANDBOX}/status"; remoteSubjects)" \
   "applyPatches lands the patches on commits that were not pushed when the remote has nothing new"

[ "${FAILURES}" -eq 0 ]
