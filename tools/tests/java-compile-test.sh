#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
FAKES="$(mktemp -d)"
FAILURES=0

trap 'rm -rf "${FAKES}"' EXIT

installFakeJavac() {
   mkdir -p "${FAKES}/bin"
   cat > "${FAKES}/bin/javac" <<'SCRIPT'
#!/bin/bash
echo "LeaderPage.java:41: error: cannot find symbol BABEL_CANT_CONVERT"
exit "${JAVAC_STATUS:-0}"
SCRIPT
   chmod +x "${FAKES}/bin/javac"
}

runCompileJava() {
   local status=0
   (
      export PATH="${FAKES}/bin:/usr/bin:/bin"
      source "${TESTS_HOME}/../tasks.sh"
      SDK_CLASSES="${FAKES}/classes"
      compileJava
   ) > "${FAKES}/output" 2>&1 || status=$?
   echo "${status}"
}

runConvertToJava() {
   local status=0
   mkdir -p "${FAKES}/root/java/AltoAlanBabel"
   printf '#!/bin/bash\necho "ConversionFailed in cpp/AltoAlan/filesystem"\nexit 1\n' > "${FAKES}/root/java/AltoAlanBabel/convert.sh"
   chmod +x "${FAKES}/root/java/AltoAlanBabel/convert.sh"
   (
      source "${TESTS_HOME}/../tasks.sh"
      ROOT="${FAKES}/root"
      formatJava() { echo "formatted"; }
      convertToJava
   ) > "${FAKES}/output" 2>&1 || status=$?
   echo "${status}"
}

report() {
   local passed="$1" test="$2" detail="${3:-}"
   if [ "${passed}" == "yes" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   ${detail}"
      FAILURES=$((FAILURES + 1))
   fi
}

installFakeJavac

status="$(JAVAC_STATUS=1 runCompileJava)"
[ "${status}" -ne 0 ] && passed=yes || passed=no
report "${passed}" "compileJava fails when javac fails, so applyPatches stops before it commits and pushes the Java SDK" "status ${status}: $(cat "${FAKES}/output")"

! grep -q "Java SDK compiled" "${FAKES}/output" && passed=yes || passed=no
report "${passed}" "compileJava does not say the Java SDK compiled when javac fails" "$(cat "${FAKES}/output")"

status="$(JAVAC_STATUS=0 runCompileJava)"
[ "${status}" -eq 0 ] && grep -q "Java SDK compiled" "${FAKES}/output" && passed=yes || passed=no
report "${passed}" "compileJava succeeds and says so when javac succeeds" "status ${status}: $(cat "${FAKES}/output")"

status="$(runConvertToJava)"
[ "${status}" -ne 0 ] && ! grep -q "formatted" "${FAKES}/output" && passed=yes || passed=no
report "${passed}" "convertToJava fails, and formats nothing, when Babel's conversion fails" "status ${status}: $(cat "${FAKES}/output")"

exit "${FAILURES}"
