runToolsTests() {
   runTestFiles "tools tests" "${ROOT}"/tools/tests/*-test.sh
}

runRecoveriesTests() {
   local tests=() test
   while IFS= read -r test; do
      tests+=("${test}")
   done < <(find "${ROOT}/recoveries" -path '*/tests/*' \( -name '*-test.sh' -o -name '*_test.py' \) | sort)
   runTestFiles "recoveries tests" "${tests[@]}"
}

runTestFiles() {
   local name="$1" results passed failed failedTests
   shift
   results="$(mktemp -d)"
   export -f runTestFile recordResult
   printf '%s\0' "$@" \
      | xargs -0 -n 1 -P "$(processorCount)" bash -c 'runTestFile "$@"' runTestFile "${results}"
   showFailedOutputs "${results}"
   passed="$(countResults "${results}" passed)"
   failed="$(countResults "${results}" failed)"
   failedTests="$(failedNames "${results}")"
   rm -r "${results}"
   echo "${name}: $((passed + failed)) run, ${failed} failed${failedTests:+: ${failedTests}}"
   [ "${failed}" -eq 0 ]
}

runTestFile() {
   local results="$1" test="$2"
   local interpreter="bash"
   [ "${test##*.}" != "py" ] || interpreter="python3"
   recordResult "${results}" "${test##*/}" "${interpreter}" "${test}"
}

failedNames() {
   find "$1" -name '*.failed' -exec cat {} + | sort | tr '\n' ' ' | sed -e 's/ $//'
}

runTests() {
   local mode="${1:-debug}"
   shift || true
   make -C "${TESTS_DIR}" -j"$(processorCount)" MODE="${mode}" build || return
   (offerPdfimagesInContainer && acceptMismatchedFreeOfLibcxx && cd "${TESTS_DIR}" && runTestCasesInParallel "$(testsExecutable "${mode}")" "$(processorCount)" "$@")
}

offerPdfimagesInContainer() {
   if [ -n "${CONTAINER_RUNTIME:-}" ]; then
      export CONTAINER_RUNTIME PATH="${PATH}:${ROOT}/tools/pdfimages-in-container"
   fi
}

acceptMismatchedFreeOfLibcxx() {
   export ASAN_OPTIONS="alloc_dealloc_mismatch=0${ASAN_OPTIONS:+:${ASAN_OPTIONS}}"
}

testsExecutable() {
   echo "${BUILD_HOME}/InterimTests/native-$1/InterimTests"
}

releaseTestsMissingSomething() {
   (offerPdfimagesInContainer && cd "${TESTS_DIR}" && testCasesMissingSomething "$(testsExecutable release)")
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
