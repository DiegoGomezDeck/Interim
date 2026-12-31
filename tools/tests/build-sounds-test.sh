#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
STEPS="${SANDBOX}/steps"
BUILT="${SANDBOX}/build"
PROGRAM="${ROOT}/sounds/program"

trap 'rm -rf "${SANDBOX}"' EXIT

installFakePython() {
   cat > "${SANDBOX}/python" <<SCRIPT
#!/bin/bash
echo "\$*" >> "${STEPS}"
case "\$*" in
   "-m venv "*) mkdir -p "\$3/bin" && cp "\$0" "\$3/bin/python" ;;
   "-m pip "*)  exit "\$(cat "${SANDBOX}/pip-status")" ;;
esac
SCRIPT
   chmod +x "${SANDBOX}/python"
}

answer() {
   echo "$1" > "${SANDBOX}/pip-status"
   : > "${STEPS}"
}

runTask() {
   (
      export INTERIM_PYTHON="${SANDBOX}/python"
      export SOUNDS_BUILD="${BUILT}"
      source "${ROOT}/tools/tasks.sh"
      "$1"
   ) > "${SANDBOX}/output" 2>&1 && echo done || echo failed
}

installFakePython
SETUP="-m venv ${BUILT}/python
-m pip install --quiet --requirement ${PROGRAM}/requirements.txt"
BUILDING="${PROGRAM}/build.py ${ROOT}/sounds"

answer 1
assertEquals "failed" "$(runTask buildSounds)" "buildSounds fails when the libraries do not install"
assertEquals "${SETUP}" "$(cat "${STEPS}")" "buildSounds builds nothing without its libraries"

answer 0
assertEquals "done" "$(runTask buildSounds)" "buildSounds builds the sounds"
assertEquals "${SETUP}
${BUILDING}" "$(cat "${STEPS}")" "buildSounds installs its libraries again after a failure, and makes the sounds of the repository"

answer 0
assertEquals "done" "$(runTask buildSounds)" "buildSounds builds the sounds again"
assertEquals "${BUILDING}" "$(cat "${STEPS}")" "buildSounds installs its libraries once"

answer 0
assertEquals "done" "$(runTask testSounds)" "testSounds runs the tests of the program"
assertEquals "-m unittest discover --start-directory ${PROGRAM} --top-level-directory ${PROGRAM}" "$(cat "${STEPS}")" "testSounds finds every test of the program"

exit "${FAILURES}"
