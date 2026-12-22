#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"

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

mkdir -p "${SANDBOX}/repo/build/InterimTests/native-release"
touch "${SANDBOX}/repo/build/InterimTests/.DS_Store"
installRmThatFinderRacesFirst
status=0
runClean 2> /dev/null || status=$?
[ "${status}" -eq 0 ] && [ ! -e "${SANDBOX}/repo/build" ] && passed=yes || passed=no
report "${passed}" "clean removes build/ even when Finder writes a .DS_Store into it while rm runs"

exit "${FAILURES}"
