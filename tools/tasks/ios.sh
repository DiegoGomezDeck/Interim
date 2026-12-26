testIOS() {
   local extent="${1:-}" ipad iphone status=0 iphoneStatus=0
   local iphoneTests=()
   ipad="$(simulatorOrExplain INTERIM_IPAD "${INTERIM_IPAD}")" \
      && iphone="$(simulatorOrExplain INTERIM_IPHONE "${INTERIM_IPHONE}")" \
      && buildIOSTests "${ipad}" \
      || return
   if [ "${extent}" != "whole" ]; then
      iphoneTests=("${IPHONE_TESTS[@]/#/-only-testing:}")
   fi
   testOnSimulator "${INTERIM_IPAD}" "${ipad}" || status=$?
   [ "${status}" -ne "${APP_ABORTED}" ] || return "${status}"
   testOnSimulator "${INTERIM_IPHONE}" "${iphone}" ${iphoneTests[@]+"${iphoneTests[@]}"} || iphoneStatus=$?
   [ "${status}" -eq 0 ] && [ "${iphoneStatus}" -eq 0 ]
}

simulatorOrExplain() {
   local variable="$1" name="$2" simulator
   simulator="$(simulatorNamed "${name}")"
   if [ -z "${simulator}" ]; then
      echo "- No simulator is called ${name}: set ${variable} to one of \`xcrun simctl list devices available\`" >&2
      return 1
   fi
   echo "${simulator}"
}

simulatorNamed() {
   linesOfSimulator "$1" | tail -1 | sed -E -e 's/^.*\(([^()]*)\) \([^()]*\) *$/\1/'
}

linesOfSimulator() {
   xcrun simctl list devices available | grep -E -e '^ .*\([^()]*\) \([^()]*\) *$' | while IFS= read -r line; do
      [ "$(sed -E -e 's/^ *(.*) \([^()]*\) \([^()]*\) *$/\1/' <<< "${line}")" != "$1" ] || echo "${line}"
   done
}

isSimulatorOn() {
   xcrun simctl list devices available | grep -q -F -e "($1) (Booted)"
}

buildIOSTests() {
   xcodebuild build-for-testing "${IOS_SCHEME[@]}" -destination "platform=iOS Simulator,id=$1" \
      -derivedDataPath "$(iosDerivedData)" GCC_OPTIMIZATION_LEVEL=2
}

iosDerivedData() {
   echo "${BUILD_HOME}/DerivedData-iOS-tests"
}

testOnSimulator() {
   local name="$1" simulator="$2" log status=0 wasOn=no
   shift 2
   log="$(mktemp)" || return
   ! isSimulatorOn "${simulator}" || wasOn=yes
   runTestsUntilAnAbort "${log}" "${simulator}" "$@" || status=$?
   [ "${wasOn}" == "yes" ] || xcrun simctl shutdown "${simulator}" || true
   resultsIn "${log}" | sed -e "s/^/${name}: /"
   if [ "${status}" -eq 0 ]; then
      rm "${log}"
   else
      echo "${name}: the tests FAILED, their whole output is in ${log}"
   fi
   return "${status}"
}

runTestsUntilAnAbort() {
   local log="$1" simulator="$2" tests
   shift 2
   xcodebuild test-without-building "${IOS_SCHEME[@]}" -destination "platform=iOS Simulator,id=${simulator}" \
      -derivedDataPath "$(iosDerivedData)" -parallel-testing-enabled NO -collect-test-diagnostics never "$@" > "${log}" 2>&1 &
   tests=$!
   while kill -0 "${tests}" 2> /dev/null; do
      if hasAborted "${log}"; then
         kill "${tests}" 2> /dev/null || true
         wait "${tests}" 2> /dev/null || true
         return "${APP_ABORTED}"
      fi
      sleep 1
   done
   wait "${tests}"
}

hasAborted() {
   grep -q -e '^Restarting after unexpected exit' "$1"
}

resultsIn() {
   grep -e "^Test Case .* failed (" -e '^Restarting after unexpected exit' "$1" || true
   grep -e 'Executed [0-9]* tests\{0,1\}, with' "$1" | tail -1 | sed -E -e 's/^[[:space:]]*//' || true
}
