ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
TESTS_DIR="${ROOT}/cpp/AltoAlanTests"
SDK_SOURCES="${ROOT}/java/AltoAlanSDK/src"
SDK_CLASSES="${ROOT}/build/java/AltoAlanSDK"
HANDWRITTEN_JAVA_SOURCES="${ROOT}/java/AltoAlanBabel/src"
BROWNIELIBS_HOME="${BROWNIELIBS_HOME:-$(cd "${ROOT}/.." && pwd)/brownielibs}"

runToolsTests() {
   "${ROOT}/tools/tests/format-java-test.sh"
}

runTests() {
   make -C "${TESTS_DIR}" MODE="${1:-debug}"
}

convertToJava() {
   "${ROOT}/java/AltoAlanBabel/convert.sh"
   formatJava "${SDK_SOURCES}"
}

formatJava() {
   if [ $# -eq 0 ] || { [ "$1" == "--check" ] && [ $# -eq 1 ]; }; then
      "${BROWNIELIBS_HOME}/scripts/format-java.sh" "$@" "${HANDWRITTEN_JAVA_SOURCES}"
   else
      "${BROWNIELIBS_HOME}/scripts/format-java.sh" "$@"
   fi
}

failIfJavaIsNotFormatted() {
   formatJava --check
}

compileJava() {
   rm -rf "${SDK_CLASSES}"
   mkdir -p "${SDK_CLASSES}"
   javac -encoding UTF-8 -Xlint:all -Werror -d "${SDK_CLASSES}" $(find "${SDK_SOURCES}" -name '*.java')
   echo "Java SDK compiled into ${SDK_CLASSES}"
}

failIfSdkIsStale() {
   if [ -n "$(git -C "${ROOT}" status --porcelain -- java/AltoAlanSDK)" ]; then
      git -C "${ROOT}" status --short -- java/AltoAlanSDK
      echo "Java SDK changed after conversion: review and commit it."
      exit 1
   fi
   echo "Java SDK is up to date."
}

fetchResources() {
   "${ROOT}/tools/fetch-resources.sh" "$@"
}

clean() {
   rm -rf "${ROOT}/build"
}
