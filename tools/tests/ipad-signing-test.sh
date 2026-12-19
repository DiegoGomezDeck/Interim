#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
PROJECT="${SANDBOX}/iPad/AltoAlan.xcodeproj"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

if ! command -v xcodebuild > /dev/null; then
   echo "skipped: the signing team of the iPad project, there is no Xcode here"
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
   cp "${ROOT}/iPad/AltoAlan.xcodeproj/project.pbxproj" "${PROJECT}/"
   cp "${ROOT}"/iPad/*.xcconfig "${SANDBOX}/iPad/"
   rm -f "${SANDBOX}/iPad/Team.xcconfig"
}

teamOf() {
   local target="$1" configuration="$2"
   xcodebuild -project "${PROJECT}" -target "${target}" -configuration "${configuration}" -showBuildSettings 2> /dev/null \
      | sed -n 's/^ *DEVELOPMENT_TEAM = //p'
}

copyProject
assertEquals "" "$(teamOf AltoAlan Release)" "without iPad/Team.xcconfig the app has no signing team"

echo "DEVELOPMENT_TEAM = ATEAM12345" > "${SANDBOX}/iPad/Team.xcconfig"
for target in AltoAlan AltoAlanTests; do
   for configuration in Debug Release; do
      assertEquals "ATEAM12345" "$(teamOf "${target}" "${configuration}")" \
         "${target}, ${configuration}, is signed by the team iPad/Team.xcconfig names"
   done
done

assertEquals "iPad/Team.xcconfig" "$(git -C "${ROOT}" check-ignore iPad/Team.xcconfig)" "git ignores iPad/Team.xcconfig"

[ "${FAILURES}" -eq 0 ]
