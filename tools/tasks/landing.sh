applyPatches() {
   local mbox="${1:-}"
   if [ -z "${mbox}" ]; then
      echo "Usage: ./apply-patches.sh tmp/<name>.mbox"
      return 1
   fi
   local stepSummary status=0
   stepSummary="$(mktemp)" || return
   timedStep "all steps" landPatches "${mbox}" || status=$?
   cat "${stepSummary}"
   rm "${stepSummary}"
   return "${status}"
}

landPatches() {
   local mbox="$1"
   local CONTAINER_RUNTIME="${CONTAINER_RUNTIME:-docker}"
   local -x INTERIM_WARNINGS_STOP_THE_BUILD=yes
   local commitBeforeThePatches commitOfThePatches checkedCommit changedFiles
   checkedCommit="$(pushedCommitOr HEAD)" \
      && timedStep "git fetch" takeCommitsOfTheRemote \
      && commitBeforeThePatches="$(git -C "${ROOT}" rev-parse HEAD)" \
      && timedStep "git am" applyMboxInAWorktree "${mbox}" \
      && commitOfThePatches="$(git -C "${ROOT}" rev-parse HEAD)" \
      && changedFiles="$(git -C "${ROOT}" diff --name-only "${checkedCommit}" HEAD)" \
      && { checkUnlessVerified "${changedFiles}" "${checkedCommit}" || takeBack "${commitOfThePatches}" "${commitBeforeThePatches}"; } \
      && timedStep "git push" git -C "${ROOT}" push
}

takeBack() {
   local patches="$1" before="$2"
   if [ "$(git -C "${ROOT}" rev-parse HEAD)" != "${patches}" ]; then
      echo "A check failed: the branch keeps the patches, as it moved while the checks ran."
   elif retryWhileIndexIsLocked git -C "${ROOT}" reset --keep "${before}"; then
      echo "A check failed: the branch is back at ${before}, without the patches."
   else
      echo "A check failed: the branch keeps the patches, as git could not take it back."
   fi
   return 1
}

pushedCommitOr() {
   pushedCommit || git -C "${ROOT}" rev-parse "$1"
}

pushedCommit() {
   git -C "${ROOT}" rev-parse --verify --quiet '@{upstream}'
}

takeCommitsOfTheRemote() {
   pushedCommit > /dev/null || return 0
   git -C "${ROOT}" fetch && fastForwardTo '@{upstream}' && return
   echo "The branch could not take the commits of the remote: no patch was applied."
   return 1
}

checkUnlessVerified() {
   local changedFiles="$1" checkedCommit="$2" tree
   tree="$(treeOf HEAD)"
   if isVerified "${tree}"; then
      echo "This tree already passed every check on this computer: the tests are skipped."
      buildWasmIfChanged "${changedFiles}"
   else
      runChecksOfChanges "${changedFiles}" && recordVerifiedTree "${tree}" "${changedFiles}" "${checkedCommit}"
   fi
}

runChecksOfChanges() {
   testToolsAndReleaseIfChanged "$1" \
      && testWasmIfChanged "$1"
}

treeOf() {
   git -C "${ROOT}" rev-parse "$1^{tree}"
}

isVerified() {
   [ -n "$1" ] && [ -e "${VERIFIED_TREES}" ] && grep -q -x -F -e "$1" "${VERIFIED_TREES}"
}

recordVerifiedTree() {
   local tree="$1" doubt
   doubt="$(doubtAboutTree "$@")"
   if [ -n "${doubt}" ]; then
      echo "${doubt}: the tree is not recorded as verified."
      return
   fi
   mkdir -p "$(dirname "${VERIFIED_TREES}")" && echo "${tree}" >> "${VERIFIED_TREES}"
}

doubtAboutTree() {
   local tree="$1" changedFiles="$2" checkedCommit="$3"
   if [ -n "$(git -C "${ROOT}" status --porcelain)" ]; then
      echo "The checkout has changes that are not committed"
   elif [ "$(treeOf HEAD)" != "${tree}" ]; then
      echo "The branch moved while the checks ran"
   elif changesNativeTests "${changedFiles}"; then
      [ -z "$(releaseTestsMissingSomething)" ] || echo "Some tests were skipped, as something they need is missing here"
   elif ! isVerified "$(treeOf "${checkedCommit}")"; then
      echo "The changes did not need every check, and the tree before them is not verified"
   fi
}

applyMboxInAWorktree() {
   local mbox worktree status=0
   mbox="$(pathFromRoot "$1")"
   worktree="$(mktemp -d)" || return
   git -C "${ROOT}" worktree add --detach "${worktree}" HEAD \
      && applyMboxOrAbort "${worktree}" "${mbox}" \
      && fastForwardTo "$(git -C "${worktree}" rev-parse HEAD)" \
      || status=$?
   git -C "${ROOT}" worktree remove --force "${worktree}" || rm -rf "${worktree}"
   return "${status}"
}

pathFromRoot() {
   case "$1" in
      /*) echo "$1" ;;
      *) echo "${ROOT}/$1" ;;
   esac
}

applyMboxOrAbort() {
   local worktree="$1" mbox="$2"
   git -C "${worktree}" am "${mbox}" && return
   git -C "${worktree}" am --abort
   return 1
}

fastForwardTo() {
   retryWhileIndexIsLocked git -C "${ROOT}" merge --ff-only "$1"
}

retryWhileIndexIsLocked() {
   local attempt output status
   for attempt in 1 2 3 4 5 6 7 8 9 10; do
      status=0
      output="$("$@" 2>&1)" || status=$?
      [ -z "${output}" ] || echo "${output}"
      if [ "${status}" -eq 0 ] || ! grep -q "index.lock': File exists" <<< "${output}"; then
         return "${status}"
      fi
      sleep 1
   done
   return "${status}"
}

timedStep() {
   local step="$1" started status=0
   shift
   started="$(date +%s)"
   echo "apply-patches: ${step} started at epoch ${started}"
   "$@" || status=$?
   reportStepEnd "${step}" "${started}" "${status}"
   return "${status}"
}

reportStepEnd() {
   local step="$1" started="$2" status="$3" ended outcome result
   ended="$(date +%s)"
   if [ "${status}" -eq 0 ]; then
      outcome="took"
   else
      outcome="FAILED after"
   fi
   result="${step} ${outcome} $(durationText $((ended - started)))"
   echo "apply-patches: ${result}, ended at epoch ${ended}"
   echo "apply-patches summary: ${result}" >> "${stepSummary}"
}

durationText() {
   printf '%d s (%dm%02ds)' "$1" $(($1 / 60)) $(($1 % 60))
}

testToolsAndReleaseIfChanged() {
   if changesNativeTests "$1"; then
      testToolsWhileReleaseTestsRun
   else
      echo "No change in cpp/, resources/runs/, resources/rooms/, resources/roms/ nor resources/help/: the release tests are skipped."
      timedStep "tools tests" runToolsTests
   fi
}

testToolsWhileReleaseTestsRun() {
   local toolsOutput toolsTests status=0
   toolsOutput="$(mktemp)" || return
   echo "The tools tests run while the release tests do; their output comes after."
   timedStep "tools tests" runToolsTests > "${toolsOutput}" 2>&1 &
   toolsTests=$!
   timedStep "release tests" runTests release || status=$?
   wait "${toolsTests}" || status=$?
   cat "${toolsOutput}"
   rm "${toolsOutput}"
   return "${status}"
}

changesNativeTests() {
   changesAny "$1" cpp/ resources/runs/ resources/rooms/ resources/roms/ resources/help/
}

buildWasmIfChanged() {
   if changesWasm "$1"; then
      timedStep "wasm build" buildWasm
   fi
}

changesWasm() {
   changesAny "$1" cpp/ Emscripten/ resources/runs/ resources/rooms/ resources/roms/ resources/help/
}

testWasmIfChanged() {
   if changesWasm "$1"; then
      timedStep "wasm build" buildWasm \
         && timedStep "wasm browser tests" testWasm release
   else
      echo "No change in cpp/, Emscripten/, resources/runs/, resources/rooms/, resources/roms/ nor resources/help/: the wasm is not built nor tested."
   fi
}

changesAny() {
   local changedFiles="$1" folder
   shift
   for folder in "$@"; do
      if grep -q "^${folder}" <<< "${changedFiles}"; then
         return 0
      fi
   done
   return 1
}
