#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
RAN="${FAKES}/ran"
DERIVED_DATA="${FAKES}/build/DerivedData-iOS-tests"
PROJECT="-project ${ROOT}/iOS/Interim.xcodeproj -scheme Interim"
IPAD_TESTS="xcodebuild test-without-building ${PROJECT} -destination platform=iOS Simulator,id=NEW-IPAD -derivedDataPath ${DERIVED_DATA} -parallel-testing-enabled NO -collect-test-diagnostics never"
IPHONE_TESTS="xcodebuild test-without-building ${PROJECT} -destination platform=iOS Simulator,id=IPHONE -derivedDataPath ${DERIVED_DATA} -parallel-testing-enabled NO -collect-test-diagnostics never"

trap 'rm -rf "${FAKES}"' EXIT

installFakeXcrun() {
   cat > "${FAKES}/bin/xcrun" <<SCRIPT
#!/bin/bash
if [ "\$*" != "simctl list devices available" ]; then
   echo "xcrun \$*" >> "${RAN}"
   exit 0
fi
cat <<DEVICES
== Devices ==
-- iOS 18.6 --
    iPad Pro 13-inch (M5) (OLD-IPAD) (Shutdown) 
-- iOS 26.1 --
    iPhone 17 Pro (IPHONE-PRO) (Shutdown) 
    iPhone 17 (IPHONE) (\${IPHONE_STATE:-Shutdown}) 
    iPad Pro 13-inch (M5) (NEW-IPAD) (Shutdown) 
DEVICES
SCRIPT
}

installFakeXcodebuild() {
   cat > "${FAKES}/bin/xcodebuild" <<SCRIPT
#!/bin/bash
echo "xcodebuild \$*" >> "${RAN}"
if [[ "\$*" == *"\${ABORTING_ON:-none}"* ]]; then
   echo "Restarting after unexpected exit, crash, or test timeout in SceneDelegateTests.testOpensARoom(); summary will include totals from previous launches."
   exec sleep 60
fi
if [[ "\$*" == *"\${FAILING_ON:-none}"* ]]; then
   echo "Test Case '-[HelpViewTests testShowsTheHelp]' failed (0.100 seconds)."
   echo "	 Executed 521 tests, with 5 tests skipped and 1 failure (0 unexpected) in 90.000 (90.100) seconds"
   exit 65
fi
[ "\$1" != "test-without-building" ] || echo "	 Executed 521 tests, with 5 tests skipped and 0 failures (0 unexpected) in 90.000 (90.100) seconds"
SCRIPT
}

testIOSWithFakes() {
   rm -f "${RAN}"
   touch "${RAN}"
   status=0
   output="$(
      export PATH="${FAKES}/bin:${PATH}"
      source "${TESTS_HOME}/../tasks.sh"
      BUILD_HOME="${FAKES}/build"
      testIOS "$@" 2>&1
   )" || status=$?
}

ranTests() {
   grep -e ' test-without-building ' "${RAN}" | sed -e 's/ -only-testing:.*//' || true
}

testsAskedOfTheIPhone() {
   grep -F -e 'id=IPHONE ' "${RAN}" | tr ' ' '\n' | sed -n -e 's/^-only-testing://p'
}

mkdir "${FAKES}/bin"
installFakeXcrun
installFakeXcodebuild
chmod +x "${FAKES}"/bin/*

testIOSWithFakes
assertEquals "0" "${status}" "testIOS passes when the tests of both devices pass"
assertEquals "xcodebuild build-for-testing ${PROJECT} -destination platform=iOS Simulator,id=NEW-IPAD -derivedDataPath ${DERIVED_DATA} GCC_OPTIMIZATION_LEVEL=2" "$(head -1 "${RAN}")" \
   "testIOS builds once, optimised, as the tests that boot an Alto take six times longer without"
assertEquals "${IPAD_TESTS}
${IPHONE_TESTS}" "$(ranTests)" \
   "testIOS runs the tests on the iPad and then on the iPhone, never at once, each on the newest simulator of its name"
assertNothingFound "$(grep -F -e 'id=NEW-IPAD ' "${RAN}" | grep -e '-only-testing' || true)" \
   "testIOS runs the whole suite on the iPad"
assertEquals "InterimTests/AltoScreenViewTests
InterimTests/TouchMouseTests
InterimTests/SceneDelegateTests/testOpensTheHelpByItselfEachTimeARunOrARoomStarts
InterimTests/RunListViewControllerTests/testShowsItsWholeTitleInTheBarOfAnIPadAndOfAnIPhone" "$(testsAskedOfTheIPhone)" \
   "testIOS runs on the iPhone only the tests that depend on the device"
assertEquals "xcrun simctl shutdown NEW-IPAD
xcrun simctl shutdown IPHONE" "$(grep -e '^xcrun' "${RAN}")" \
   "testIOS shuts down the simulators it booted"
assertContains "${output}" "iPhone 17: Executed 521 tests, with 5 tests skipped and 0 failures (0 unexpected) in 90.000 (90.100) seconds" \
   "testIOS says how many tests ran on each device and how long they took"

missingTests() {
   local test class method
   for test in $(testsAskedOfTheIPhone); do
      IFS=/ read -r _ class method <<< "${test}"
      grep -q -e "^@implementation ${class} {" "${ROOT}/iOS/InterimTests/${class}".m* 2> /dev/null \
         && { [ -z "${method}" ] || grep -q -e "^- (void)${method} {" "${ROOT}/iOS/InterimTests/${class}".m*; } \
         || echo "${test}"
   done
}

assertNothingFound "$(missingTests)" "every test that testIOS names for the iPhone is in iOS/InterimTests, as Xcode runs none for a name that is not there"

testIOSWithFakes whole
assertEquals "${IPAD_TESTS}
${IPHONE_TESTS}" "$(ranTests)" "testIOS whole runs the tests on both devices"
assertNothingFound "$(grep -e '-only-testing' "${RAN}" || true)" "testIOS whole runs the whole suite on both"

IPHONE_STATE=Booted testIOSWithFakes
assertEquals "xcrun simctl shutdown NEW-IPAD" "$(grep -e '^xcrun' "${RAN}")" \
   "testIOS leaves on a simulator that was on"

FAILING_ON="id=NEW-IPAD -derivedDataPath ${DERIVED_DATA} -parallel" testIOSWithFakes
assertFails "${status}" "testIOS fails when a test fails on the iPad"
assertEquals "2" "$(ranTests | wc -l | tr -d ' ')" "testIOS runs the tests of the iPhone though one of the iPad failed"
assertContains "${output}" "iPad Pro 13-inch (M5): Test Case '-[HelpViewTests testShowsTheHelp]' failed (0.100 seconds)." \
   "testIOS names the tests that failed"

FAILING_ON="build-for-testing" testIOSWithFakes
assertFails "${status}" "testIOS fails when the build fails"
assertEquals "" "$(ranTests)" "testIOS runs no test when the build fails"

started="${SECONDS}"
ABORTING_ON="id=NEW-IPAD -derivedDataPath ${DERIVED_DATA} -parallel" testIOSWithFakes
assertFails "${status}" "testIOS fails when the app aborts"
assertEquals "${IPAD_TESTS}" "$(ranTests)" "testIOS stops at the first abort of the app, each of which opens a dialog on the Mac"
assertEquals "yes" "$(passes [ $((SECONDS - started)) -lt 30 ])" "testIOS does not wait for the tests that come after an abort"
assertEquals "xcrun simctl shutdown NEW-IPAD" "$(grep -e '^xcrun' "${RAN}")" "testIOS shuts down the simulator it booted after an abort too"

INTERIM_IPHONE="iPhone 12" testIOSWithFakes
assertFails "${status}" "testIOS fails when there is no simulator of the name in INTERIM_IPHONE"
assertContains "${output}" "- No simulator is called iPhone 12: set INTERIM_IPHONE to one of \`xcrun simctl list devices available\`" \
   "testIOS says how to choose a simulator that is there"
assertEquals "" "$(cat "${RAN}")" "testIOS builds nothing when a simulator is missing"

INTERIM_IPHONE="iPhone 17 Pro" testIOSWithFakes
assertEquals "1" "$(grep -c -F -e 'id=IPHONE-PRO -derived' "${RAN}")" "testIOS runs on the simulator that INTERIM_IPHONE names"

[ "${FAILURES}" -eq 0 ]
