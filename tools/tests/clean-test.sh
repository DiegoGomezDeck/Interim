#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAILURES=0

trap 'rm -rf "${SANDBOX}"' EXIT

installRmThatFinderRacesFirst() {
   mkdir -p "${FAKE_BIN}"
   cat > "${FAKE_BIN}/rm" <<SCRIPT
#!/bin/bash
if [ ! -e "${FAKE_BIN}/raced" ]; then
   touch "${FAKE_BIN}/raced"
   echo "rm: \${@: -1}: Directory not empty" >&2
   exit 1
fi
exec /bin/rm "\$@"
SCRIPT
   chmod +x "${FAKE_BIN}/rm"
}

runClean() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      source "${TESTS_HOME}/../tasks.sh"
      ROOT="${SANDBOX}/repo"
      clean
   )
}

report() {
   local passed="$1" test="$2"
   if [ "${passed}" == "yes" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      FAILURES=$((FAILURES + 1))
   fi
}

mkdir -p "${SANDBOX}/repo/build/AltoAlanTests/native-release"
touch "${SANDBOX}/repo/build/AltoAlanTests/.DS_Store"
installRmThatFinderRacesFirst
status=0
runClean 2> /dev/null || status=$?
[ "${status}" -eq 0 ] && [ ! -e "${SANDBOX}/repo/build" ] && passed=yes || passed=no
report "${passed}" "clean removes build/ even when Finder writes a .DS_Store into it while rm runs"

exit "${FAILURES}"
