#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
PROJECT="${SANDBOX}/iOS/Interim.xcodeproj"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

if ! command -v xcodebuild > /dev/null; then
   echo "skipped: the signing team of the iOS project, there is no Xcode here"
   exit 0
fi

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

copyProject() {
   mkdir -p "${PROJECT}"
   cp "${ROOT}/iOS/Interim.xcodeproj/project.pbxproj" "${PROJECT}/"
   cp "${ROOT}"/iOS/*.xcconfig "${SANDBOX}/iOS/"
   rm -f "${SANDBOX}/iOS/Team.xcconfig"
}

teamOf() {
   local target="$1" configuration="$2"
   xcodebuild -project "${PROJECT}" -target "${target}" -configuration "${configuration}" -showBuildSettings 2> /dev/null \
      | sed -n 's/^ *DEVELOPMENT_TEAM = //p'
}

copyProject
assertEquals "" "$(teamOf Interim Release)" "without iOS/Team.xcconfig the app has no signing team"

echo "DEVELOPMENT_TEAM = ATEAM12345" > "${SANDBOX}/iOS/Team.xcconfig"
for target in Interim InterimTests; do
   for configuration in Debug Release; do
      assertEquals "ATEAM12345" "$(teamOf "${target}" "${configuration}")" \
         "${target}, ${configuration}, is signed by the team iOS/Team.xcconfig names"
   done
done

assertEquals "iOS/Team.xcconfig" "$(git -C "${ROOT}" check-ignore iOS/Team.xcconfig)" "git ignores iOS/Team.xcconfig"

[ "${FAILURES}" -eq 0 ]
