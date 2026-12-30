fetchJUnitConsole() {
   if [ -f "${JUNIT_CONSOLE_JAR}" ] && [ "$(shasum -a 256 "${JUNIT_CONSOLE_JAR}" | cut -d ' ' -f 1)" == "${JUNIT_CONSOLE_SHA256}" ]; then
      return 0
   fi
   (
      DOWNLOAD_OPTIONS="-s -S"
      source "${ROOT}/tools/download.sh"
      download_verified "${JUNIT_CONSOLE_URL}" "${JUNIT_CONSOLE_JAR}" has_digest 256 "${JUNIT_CONSOLE_SHA256}"
   ) || {
      echo "The JUnit console launcher could not be downloaded from ${JUNIT_CONSOLE_URL}"
      return 1
   }
}

compileJavaDesktop() {
   compileJavaInto "${DESKTOP_CLASSES}" "${SDK_CLASSES}" "${DESKTOP_SOURCES}"
}

compileJavaDesktopTests() {
   compileJavaInto "${DESKTOP_TEST_CLASSES}" "${DESKTOP_CLASSES}:${SDK_CLASSES}:${JUNIT_CONSOLE_JAR}" "${DESKTOP_TESTS}"
}

compileJavaInto() {
   local classes="$1" classPath="$2" sources="$3"
   rm -rf "${classes}"
   mkdir -p "${classes}"
   javac -encoding UTF-8 -Xlint:all -Werror -cp "${classPath}" -d "${classes}" $(find "${sources}" -name '*.java')
}

testJavaDesktop() {
   fetchJUnitConsole \
      && compileJava \
      && compileJavaDesktop \
      && compileJavaDesktopTests \
      && java -Djava.awt.headless=true -Dinterim.resources="${RESOURCES}" -jar "${JUNIT_CONSOLE_JAR}" execute \
         --disable-banner --fail-if-no-tests \
         --class-path "${DESKTOP_TEST_CLASSES}:${DESKTOP_CLASSES}:${SDK_CLASSES}" \
         --scan-class-path "${DESKTOP_TEST_CLASSES}"
}

runJavaDesktop() {
   compileJava \
      && compileJavaDesktop \
      && java -Dinterim.resources="${RESOURCES}" -cp "${DESKTOP_CLASSES}:${SDK_CLASSES}" com.consultar.interim.javadesktop.Interim_JavaDesktop "$@"
}
