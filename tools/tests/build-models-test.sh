#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
STEPS="${SANDBOX}/steps"
BUILT="${SANDBOX}/build"
PROGRAM="${ROOT}/models/program"
SITE="${SANDBOX}/site"

trap 'rm -rf "${SANDBOX}"' EXIT

installFakePython() {
   cat > "${SANDBOX}/python" <<SCRIPT
#!/bin/bash
echo "\$*" >> "${STEPS}"
case "\$*" in
   "-m venv "*)     mkdir -p "\$3/bin" && cp "\$0" "\$3/bin/python" ;;
   "-m pip "*)      exit "\$(cat "${SANDBOX}/pip-status")" ;;
   *"/build.py "*)  exit "\$(cat "${SANDBOX}/build-status")" ;;
esac
SCRIPT
   chmod +x "${SANDBOX}/python"
}

answer() {
   echo "$1" > "${SANDBOX}/pip-status"
   echo "$2" > "${SANDBOX}/build-status"
   : > "${STEPS}"
}

runTask() {
   (
      export INTERIM_PYTHON="${SANDBOX}/python"
      export MODELS_BUILD="${BUILT}"
      export ALTO_VIEWER="${SITE}"
      source "${ROOT}/tools/tasks.sh"
      assembleAltoViewer() { echo "assemble $*" >> "${STEPS}"; }
      "$1"
   ) > "${SANDBOX}/output" 2>&1 && echo done || echo failed
}

installFakePython
SETUP="-m venv ${BUILT}/python
-m pip install --quiet --requirement ${PROGRAM}/requirements.txt"
EXPORTING="${PROGRAM}/export.py ${BUILT} ${ROOT}/models/alto-ii-textures.blend ${ROOT}/models/alto-ii-colors.blend ${ROOT}/models/hytype-textures.blend ${ROOT}/models/hytype-colors.blend ${ROOT}/models/dover-textures.blend ${ROOT}/models/dover-colors.blend"
BUILDING="${PROGRAM}/build.py ${ROOT}/resources/screenshots/smalltalk-76-dragon-curve.png ${ROOT}/models
${EXPORTING}"

answer 1 0
assertEquals "failed" "$(runTask buildModels)" "buildModels fails when the libraries do not install"
assertEquals "${SETUP}" "$(cat "${STEPS}")" "buildModels builds nothing without its libraries"

answer 0 0
assertEquals "done" "$(runTask buildModels)" "buildModels builds the models"
assertEquals "${SETUP}
${BUILDING}" "$(cat "${STEPS}")" "buildModels installs its libraries again after a failure, builds the Blender files and exports them"

answer 0 0
assertEquals "done" "$(runTask buildModels)" "buildModels builds the models again"
assertEquals "${BUILDING}" "$(cat "${STEPS}")" "buildModels installs its libraries once"

answer 0 1
assertEquals "failed" "$(runTask buildModels)" "buildModels fails when the program does"
assertEquals "${BUILDING%%$'\n'*}" "$(cat "${STEPS}")" "buildModels exports nothing when the program fails"

answer 0 0
assertEquals "done" "$(runTask testModels)" "testModels runs the tests of the program"
assertEquals "-m unittest discover --start-directory ${PROGRAM} --top-level-directory ${PROGRAM}" "$(cat "${STEPS}")" "testModels finds every test of the program"

answer 0 0
assertEquals "done" "$(runTask buildAltoViewer)" "buildAltoViewer builds the page of the Alto in 3D"
assertEquals "${EXPORTING}
assemble ${BUILT} ${SITE}" "$(cat "${STEPS}")" "buildAltoViewer exports the Blender files of the repository, without building them again, and assembles the page with them"

exit "${FAILURES}"
