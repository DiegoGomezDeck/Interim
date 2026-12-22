ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_HOME="${ROOT}/build"
TESTS_DIR="${ROOT}/cpp/InterimTests"
TOOLS_DIR="${ROOT}/cpp/InterimTools"
TOOLS_BUILD="${TOOLS_BUILD:-${BUILD_HOME}/InterimTools}"
SDK_SOURCES="${ROOT}/java/InterimSDK/src"
SDK_CLASSES="${BUILD_HOME}/java/InterimSDK"
HANDWRITTEN_JAVA_SOURCES="${ROOT}/java/InterimBabel/src"
BROWNIELIBS_HOME="${BROWNIELIBS_HOME:-$(cd "${ROOT}/.." && pwd)/brownielibs}"
WASM_BUILD="${WASM_BUILD:-${BUILD_HOME}/InterimEmscripten}"
VERIFIED_TREES="${INTERIM_VERIFIED_TREES:-${HOME}/.cache/interim/verified-trees}"
RESOURCES="${INTERIM_RESOURCES:-${ROOT}/resources}"
IVY_PACK="${ROOT}/tools/ivy-pack"
EMSDK_IMAGE="emscripten/emsdk:6.0.12"
EMSDK_CACHE_VOLUME="emsdk-cache-${EMSDK_IMAGE##*:}"
BROWSER_TESTS_DIR="${ROOT}/Emscripten/test/runner"
BROWSER_TESTS_BUILD="${BROWSER_TESTS_BUILD:-${BUILD_HOME}/InterimBrowserTests/$(uname -s)-$(uname -m)}"
BROWSER_TESTS_IMAGE="interim-browser-tests"
BENCHMARK_TEST_CASE="Alto II screen booting xmsmall.dsk*"
ACCEPTANCE_SUITES="acceptance*"
LONG_ACCEPTANCE_SUITE="acceptance-long"
BENCHMARK_CYCLES="60M"

runToolsTests() {
   local results passed failed failedTests
   results="$(mktemp -d)"
   export -f runToolsTest recordResult
   printf '%s\0' "${ROOT}"/tools/tests/*-test.sh \
      | xargs -0 -n 1 -P "$(processorCount)" bash -c 'runToolsTest "$@"' runToolsTest "${results}"
   showFailedOutputs "${results}"
   passed="$(countResults "${results}" passed)"
   failed="$(countResults "${results}" failed)"
   failedTests="$(failedNames "${results}")"
   rm -r "${results}"
   echo "tools tests: $((passed + failed)) run, ${failed} failed${failedTests:+: ${failedTests}}"
   [ "${failed}" -eq 0 ]
}

runToolsTest() {
   local results="$1" test="$2"
   recordResult "${results}" "${test##*/}" "${test}"
}

failedNames() {
   find "$1" -name '*.failed' -exec cat {} + | sort | tr '\n' ' ' | sed -e 's/ $//'
}

runTests() {
   local mode="${1:-debug}"
   shift || true
   make -C "${TESTS_DIR}" -j"$(processorCount)" MODE="${mode}" build || return
   (cd "${TESTS_DIR}" && runTestCasesInParallel "$(testsExecutable "${mode}")" "$(processorCount)" "$@")
}

testsExecutable() {
   echo "${BUILD_HOME}/InterimTests/native-$1/InterimTests"
}

releaseTestsMissingSomething() {
   (cd "${TESTS_DIR}" && testCasesMissingSomething "$(testsExecutable release)")
}

runUnitTests() {
   runTests "${1:-debug}" "-tse=${ACCEPTANCE_SUITES}"
}

runAcceptanceTests() {
   runTests "${1:-release}" "-ts=${ACCEPTANCE_SUITES}"
}

processorCount() {
   getconf _NPROCESSORS_ONLN
}

listTestCases() {
   "$1" -ltc "${@:2}" | sed -e '1,2d' -e '$d' | sed -e '$d'
}

without() {
   grep -v -F -x -f <(echo "$1") || [ $? -eq 1 ]
}

testCasesMissingSomething() {
   local executable="$1" runnable
   shift
   runnable="$(INTERIM_LONG_TESTS=1 listTestCases "${executable}" "$@")"
   listTestCases "${executable}" "$@" --no-skip | without "${runnable}"
}

longTestCasesNotRequested() {
   local executable="$1" running
   shift
   running="$(listTestCases "${executable}" "$@")"
   INTERIM_LONG_TESTS=1 listTestCases "${executable}" "$@" | without "${running}"
}

skippedTestCases() {
   testCasesMissingSomething "$@" | sed -e 's/^/SKIPPED, as something it needs is missing on this computer: /'
   longTestCasesNotRequested "$@" | sed -e 's/^/SKIPPED, as it runs only with INTERIM_LONG_TESTS set: /'
}

longTestCasesFirst() {
   local executable="$1" names longNames
   names="$(cat)"
   longNames="$(listTestCases "${executable}" "-ts=${LONG_ACCEPTANCE_SUITE}")"
   grep -F -x -e "${longNames}" <<< "${names}" || true
   without "${longNames}" <<< "${names}"
}

escapeCommas() {
   sed -e 's/,/\\,/g'
}

runTestCase() {
   local executable="$1" results="$2" name="$3"
   recordResult "${results}" "${name//\\,/,}" "${executable}" "--test-case=${name}"
}

recordResult() {
   local results="$1" name="$2" result started
   shift 2
   result="${results}/$(printf '%s' "${name}" | cksum | cut -d ' ' -f 1)"
   started="${SECONDS}"
   if "$@" > "${result}.out" 2>&1; then
      echo "${name}" > "${result}.passed"
      echo "ok ($((SECONDS - started)) s) ${name}"
   else
      echo "${name}" > "${result}.failed"
      echo "FAILED ${name}"
   fi
}

countResults() {
   find "$1" -name "*.$2" | wc -l | tr -d ' '
}

showFailedOutputs() {
   local output
   for output in "$1"/*.out; do
      if [ -e "${output%.out}.failed" ]; then
         cat "${output}"
      fi
   done
}

runTestCasesInParallel() {
   local executable="$1" jobs="${2:-$(processorCount)}" results passed failed skipped
   shift 2 || shift $#
   results="$(mktemp -d)"
   export -f runTestCase recordResult
   listTestCases "${executable}" "$@" | longTestCasesFirst "${executable}" | escapeCommas | tr '\n' '\0' \
      | xargs -0 -n 1 -P "${jobs}" bash -c 'runTestCase "$@"' runTestCase "${executable}" "${results}"
   showFailedOutputs "${results}"
   passed="$(countResults "${results}" passed)"
   failed="$(countResults "${results}" failed)"
   rm -r "${results}"
   skipped="$(skippedTestCases "${executable}" "$@")"
   [ -z "${skipped}" ] || echo "${skipped}"
   echo "$((passed + failed)) test cases: ${passed} passed, ${failed} failed, $(grep -c . <<< "${skipped}" || true) skipped"
   [ "${failed}" -eq 0 ]
}

wholeBenchmarkSpeed() {
   grep "^  ${BENCHMARK_CYCLES}/${BENCHMARK_CYCLES} cycles · " | sed 's/^[^·]*· //'
}

benchmark() {
   local output speed
   output="$(make -s -C "${TESTS_DIR}" MODE=release test ARGS="-tc=\"${BENCHMARK_TEST_CASE}\"" | tee /dev/stderr)" || return
   speed="$(wholeBenchmarkSpeed <<< "${output}")" || true
   if [ -z "${speed}" ]; then
      echo "benchmark: the Executive boot did not run; are the resources there? (./fetch-resources.sh)"
      return 1
   fi
   echo "Executive boot from xmsmall.dsk, ${BENCHMARK_CYCLES} microcycles, release: ${speed}"
}

buildTools() {
   make -s -C "${TOOLS_DIR}" BUILD_DIR="${TOOLS_BUILD}" >&2
}

listDiskPackFiles() {
   buildTools || return
   "${TOOLS_BUILD}/dsk-ls" "$@"
}

runAltoWithNoScreen() {
   buildTools || return
   "${TOOLS_BUILD}/alto-run" "${RESOURCES}/restricted" "$@"
}

buildIvyPack() {
   echo "- Building the pack of Ivy takes from 10 to 20 minutes, once"
   buildTools || return
   echo "- 1 of 2: TFU certifies a blank T-300 and IFS makes its file system"
   operateIvyRoom initialise || return
   echo "- 2 of 2: an operator enrols Alan and Adele and starts the mail"
   operateIvyRoom enrol || return
   compressTridentPacks "${RESOURCES}/restricted" || return
   echo "- resources/restricted/disks/trident/ivy.dsk300 is ready"
}

operateIvyRoom() {
   "${TOOLS_BUILD}/room-operator" "${RESOURCES}/restricted" "${IVY_PACK}/$1.room.json" "${IVY_PACK}/$1.operator"
}

convertToJava() {
   "${ROOT}/java/InterimBabel/convert.sh" || return
   formatJava "${SDK_SOURCES}"
}

formatJava() {
   if [ $# -eq 0 ] || { [ "$1" == "--check" ] && [ $# -eq 1 ]; }; then
      "${BROWNIELIBS_HOME}/scripts/format-java.sh" "$@" "${HANDWRITTEN_JAVA_SOURCES}"
   else
      "${BROWNIELIBS_HOME}/scripts/format-java.sh" "$@"
   fi
}

failIfJavaIsNotFormatted() {
   formatJava --check
}

compileJava() {
   rm -rf "${SDK_CLASSES}"
   mkdir -p "${SDK_CLASSES}"
   javac -encoding UTF-8 -Xlint:all -Werror -d "${SDK_CLASSES}" $(find "${SDK_SOURCES}" -name '*.java') || return
   echo "Java SDK compiled into ${SDK_CLASSES}"
}

failIfSdkIsStale() {
   if [ -n "$(git -C "${ROOT}" status --porcelain -- java/InterimSDK)" ]; then
      git -C "${ROOT}" status --short -- java/InterimSDK
      echo "Java SDK changed after conversion: review and commit it."
      exit 1
   fi
   echo "Java SDK is up to date."
}

fetchResources() {
   "${ROOT}/tools/fetch-resources.sh" "$@"
}

buildWasm() {
   if [ -n "${CONTAINER_RUNTIME:-}" ]; then
      buildWasmInContainer "$@"
   elif command -v em++ > /dev/null; then
      make -C "${ROOT}/Emscripten" -j"$(processorCount)" WASM_BUILD="${WASM_BUILD}" "$@"
   else
      echo "- Set CONTAINER_RUNTIME (docker or podman) or activate an emsdk with em++ on the PATH"
      exit 1
   fi
}

buildWasmInContainer() {
   "${CONTAINER_RUNTIME}" run --rm \
      -v "${ROOT}":/src \
      -v "${EMSDK_CACHE_VOLUME}":/emsdk/upstream/emscripten/cache \
      -u "$(id -u):$(id -g)" \
      -w /src/Emscripten \
      "${EMSDK_IMAGE}" \
      make -j"$(processorCount)" FILE_PREFIX_MAP="/src=${ROOT}" "$@"
}

testWasm() {
   local mode="${1:-release}"
   buildWasm MODE="${mode}" tests || return
   if [ -n "${CONTAINER_RUNTIME:-}" ]; then
      runBrowserTestsInContainer "${mode}"
   else
      runBrowserTests "${mode}"
   fi
}

runBrowserTests() {
   make -C "${BROWSER_TESTS_DIR}" -j"$(processorCount)" BUILD_DIR="${BROWSER_TESTS_BUILD}" all unit-test \
      && INTERIM_RESOURCES="${RESOURCES}" "${BROWSER_TESTS_BUILD}/interim-browser-tests" "${WASM_BUILD}/$1"
}

runBrowserTestsInContainer() {
   "${CONTAINER_RUNTIME}" build -q -t "${BROWSER_TESTS_IMAGE}" - < "${BROWSER_TESTS_DIR}/Dockerfile" \
      && "${CONTAINER_RUNTIME}" run --rm \
         -v "${ROOT}":/src:ro \
         -v "${BUILD_HOME}":/src/build \
         -e BROWSER_TESTS_BUILD=/src/build/InterimBrowserTests/container \
         ${INTERIM_CONCURRENT_CHECKS:+-e "INTERIM_CONCURRENT_CHECKS=${INTERIM_CONCURRENT_CHECKS}"} \
         ${INTERIM_RESOURCES:+-v "${INTERIM_RESOURCES}:/resources:ro" -e INTERIM_RESOURCES=/resources} \
         -w /src \
         "${BROWSER_TESTS_IMAGE}" \
         bash -c "source tools/tasks.sh && runBrowserTests $1"
}

compressTridentPacks() {
   local restricted="$1" pack
   while IFS= read -r -d '' pack; do
      if [ ! -f "${pack}.gz" ] || [ "${pack}" -nt "${pack}.gz" ]; then
         gzip -c "${pack}" > "${pack}.gz"
      fi
   done < <(find -H "${restricted}" \( -name '*.dsk80' -o -name '*.dsk300' \) -type f -print0)
}

serveWasm() {
   local mode="${1:-release}" port="${2:-8000}"
   local page="${WASM_BUILD}/${mode}/app"
   if [ ! -d "${page}" ]; then
      echo "- No page in ${page}: run ./build-wasm.sh MODE=${mode} first"
      exit 1
   fi
   ln -sfn "${RESOURCES}/restricted" "${page}/restricted"
   "${ROOT}/tools/list-screenshots.sh" "${RESOURCES}/restricted" > "${page}/screenshots.json"
   compressTridentPacks "${RESOURCES}/restricted"
   echo "Interim: http://127.0.0.1:${port}/"
   python3 -m http.server "${port}" --bind 127.0.0.1 --directory "${page}"
}

applyPatches() {
   local mbox="${1:-}"
   if [ -z "${mbox}" ]; then
      echo "Usage: ./apply-patches.sh tmp/<name>.mbox"
      return 1
   fi
   local stepSummary="" status=0
   timedStep "all steps" landPatches "${mbox}" || status=$?
   printf '%s' "${stepSummary}"
   return "${status}"
}

landPatches() {
   local mbox="$1"
   local CONTAINER_RUNTIME="${CONTAINER_RUNTIME:-docker}"
   local commitBeforeThePatches commitOfThePatches checkedCommit changedFiles
   commitBeforeThePatches="$(git -C "${ROOT}" rev-parse HEAD)" \
      && timedStep "git am" applyMboxInAWorktree "${mbox}" \
      && commitOfThePatches="$(git -C "${ROOT}" rev-parse HEAD)" \
      && checkedCommit="$(pushedCommitOr "${commitBeforeThePatches}")" \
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
   git -C "${ROOT}" rev-parse --verify --quiet '@{upstream}' || echo "$1"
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
   elif changesCpp "${changedFiles}"; then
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
   stepSummary="${stepSummary}apply-patches summary: ${result}"$'\n'
}

durationText() {
   printf '%d s (%dm%02ds)' "$1" $(($1 / 60)) $(($1 % 60))
}

testToolsAndReleaseIfChanged() {
   if changesCpp "$1"; then
      testToolsWhileReleaseTestsRun
   else
      echo "No change in cpp/: the release tests are skipped."
      timedStep "tools tests" runToolsTests
   fi
}

testToolsWhileReleaseTestsRun() {
   local results toolsTests status=0
   results="$(mktemp -d)" || return
   echo "The tools tests run while the release tests do; their output comes after."
   keepSummaryIn "${results}/summary" timedStep "tools tests" runToolsTests > "${results}/output" 2>&1 &
   toolsTests=$!
   timedStep "release tests" runTests release || status=$?
   wait "${toolsTests}" || status=$?
   cat "${results}/output"
   addSummaryFrom "${results}/summary"
   rm -r "${results}"
   return "${status}"
}

keepSummaryIn() {
   local file="$1" stepSummary="" status=0
   shift
   "$@" || status=$?
   printf '%s' "${stepSummary}" > "${file}"
   return "${status}"
}

addSummaryFrom() {
   local line
   while IFS= read -r line; do
      stepSummary="${stepSummary}${line}"$'\n'
   done < "$1"
}

changesCpp() {
   changesAny "$1" cpp/
}

buildWasmIfChanged() {
   if changesWasm "$1"; then
      timedStep "wasm build" buildWasm
   fi
}

changesWasm() {
   changesAny "$1" cpp/ Emscripten/ resources/runs/ resources/rooms/
}

testWasmIfChanged() {
   if changesWasm "$1"; then
      timedStep "wasm build" buildWasm \
         && timedStep "wasm browser tests" testWasm release
   else
      echo "No change in cpp/, Emscripten/, resources/runs/ nor resources/rooms/: the wasm is not built nor tested."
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

updateJavaSdk() {
   convertToJava \
      && compileJava \
      && commitRegeneratedJava \
      && git -C "${ROOT}" push
}

commitRegeneratedJava() {
   retryWhileIndexIsLocked git -C "${ROOT}" add java || return
   if git -C "${ROOT}" diff --cached --quiet -- java; then
      echo "The Java SDK did not change: no commit for it."
   else
      retryWhileIndexIsLocked git -C "${ROOT}" commit -m "Regenerate the Java SDK"
   fi
}

clean() {
   local attempt
   for attempt in 1 2 3 4 5; do
      rm -rf "${ROOT}/build" 2> /dev/null && return 0
      sleep 1
   done
   rm -rf "${ROOT}/build"
}
