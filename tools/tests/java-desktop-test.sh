#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
SANDBOX="$(mktemp -d)"
FAKES="${SANDBOX}/bin"
CALLS="${SANDBOX}/calls"
LAUNCHER_BYTES="the JUnit console launcher"
LAUNCHER_DIGEST="$(printf '%s' "${LAUNCHER_BYTES}" | shasum -a 256 | cut -d ' ' -f 1)"

trap 'rm -rf "${SANDBOX}"' EXIT

installFake() {
   local name="$1" body="${2:-}"
   mkdir -p "${FAKES}"
   cat > "${FAKES}/${name}" <<SCRIPT
#!/bin/bash
echo "${name} \$*" >> "${CALLS}"
${body}
SCRIPT
   chmod +x "${FAKES}/${name}"
}

installFakeCurl() {
   installFake curl "while [ \$# -gt 0 ]; do
   if [ \"\$1\" == \"-o\" ]; then printf '%s' \"\${DOWNLOADED:-${LAUNCHER_BYTES}}\" > \"\$2\"; fi
   shift
done
exit \${CURL_STATUS:-0}"
}

installFakeJava() {
   installFake javac "[ -n \"\${FAILING_TOOL:-}\" ] && [[ \"javac \$*\" == \"\${FAILING_TOOL}\"* ]] && exit 1
exit 0"
   installFake java "exit \${JAVA_STATUS:-0}"
}

runTask() {
   local status=0
   rm -f "${CALLS}"
   (
      export PATH="${FAKES}:${PATH}"
      source "${TESTS_HOME}/../tasks.sh"
      BUILD_HOME="${SANDBOX}/build"
      RESOURCES="${SANDBOX}/resources"
      JUNIT_CONSOLE_JAR="${SANDBOX}/cache/junit-platform-console-standalone.jar"
      JUNIT_CONSOLE_SHA256="${LAUNCHER_DIGEST}"
      SDK_SOURCES="${SANDBOX}/repo/java/InterimSDK/src"
      SDK_SOURCES_BY_HAND="${SANDBOX}/repo/java/InterimSDK/src-by-hand"
      DESKTOP_SOURCES="${SANDBOX}/repo/java/InterimJavaDesktop/src"
      DESKTOP_TESTS="${SANDBOX}/repo/java/InterimJavaDesktop/test"
      SDK_CLASSES="${BUILD_HOME}/java/InterimSDK"
      DESKTOP_CLASSES="${BUILD_HOME}/java/InterimJavaDesktop"
      DESKTOP_TEST_CLASSES="${BUILD_HOME}/java/InterimJavaDesktopTests"
      "$@"
   ) > "${SANDBOX}/output" 2>&1 || status=$?
   echo "${status}"
}

callsOf() {
   cut -d ' ' -f 1 "${CALLS}" 2> /dev/null | tr '\n' ' ' | sed -e 's/ $//'
}

installSources() {
   local folder
   for folder in InterimSDK/src InterimSDK/src-by-hand InterimJavaDesktop/src InterimJavaDesktop/test; do
      mkdir -p "${SANDBOX}/repo/java/${folder}"
      echo "class Source {}" > "${SANDBOX}/repo/java/${folder}/Source.java"
   done
}

installFakeCurl
installFakeJava
installSources

status="$(runTask fetchJUnitConsole)"
assertEquals "0 ${LAUNCHER_BYTES}" "${status} $(cat "${SANDBOX}/cache/junit-platform-console-standalone.jar" 2> /dev/null)" \
   "fetchJUnitConsole downloads the JUnit console launcher into its cache when it is not there"
assertContains "$(cat "${CALLS}")" "curl -f -L --retry 3 --connect-timeout 20 --speed-time 60 -s -S -o ${SANDBOX}/cache/junit-platform-console-standalone.jar.part https://repo1.maven.org/maven2/org/junit/platform/junit-platform-console-standalone/1.13.4/junit-platform-console-standalone-1.13.4.jar" \
   "fetchJUnitConsole downloads the launcher of JUnit 1.13.4 from Maven Central"

status="$(runTask fetchJUnitConsole)"
assertEquals "0 " "${status} $(callsOf)" "fetchJUnitConsole downloads nothing when its cache has the launcher"

rm -rf "${SANDBOX}/cache"
status="$(DOWNLOADED="another jar" runTask fetchJUnitConsole)"
assertFails "${status}" "fetchJUnitConsole fails when the download is not the launcher it pins"
assertMissing "${SANDBOX}/cache/junit-platform-console-standalone.jar" "fetchJUnitConsole keeps no download that is not the launcher it pins"
assertContains "$(cat "${SANDBOX}/output")" "The JUnit console launcher could not be downloaded from https://repo1.maven.org/maven2/org/junit/platform/junit-platform-console-standalone/1.13.4/junit-platform-console-standalone-1.13.4.jar" \
   "fetchJUnitConsole says where it could not download the launcher from"

rm -rf "${SANDBOX}/cache"
status="$(runTask testJavaDesktop)"
assertEquals "0 curl javac javac javac java" "${status} $(callsOf)" \
   "testJavaDesktop fetches the launcher, compiles the SDK, the desktop sources and their tests, then runs the tests"
assertContains "$(cat "${CALLS}")" "javac -encoding UTF-8 -Xlint:all -Werror -d ${SANDBOX}/build/java/InterimSDK ${SANDBOX}/repo/java/InterimSDK/src/Source.java ${SANDBOX}/repo/java/InterimSDK/src-by-hand/Source.java" \
   "testJavaDesktop compiles the converted sources of the SDK together with those written by hand"
assertContains "$(cat "${CALLS}")" "java -Djava.awt.headless=true -Dinterim.resources=${SANDBOX}/resources -jar ${SANDBOX}/cache/junit-platform-console-standalone.jar execute --disable-banner --fail-if-no-tests --class-path ${SANDBOX}/build/java/InterimJavaDesktopTests:${SANDBOX}/build/java/InterimJavaDesktop:${SANDBOX}/build/java/InterimSDK --scan-class-path ${SANDBOX}/build/java/InterimJavaDesktopTests" \
   "testJavaDesktop runs every JUnit test of the desktop, headless, with the resources of the repository"

status="$(FAILING_TOOL="javac -encoding UTF-8 -Xlint:all -Werror -cp ${SANDBOX}/build/java/InterimSDK -d ${SANDBOX}/build/java/InterimJavaDesktop" runTask testJavaDesktop)"
assertEquals "1 javac javac" "${status} $(callsOf)" "testJavaDesktop stops when the desktop sources do not compile"

status="$(JAVA_STATUS=1 runTask testJavaDesktop)"
assertFails "${status}" "testJavaDesktop fails when a JUnit test fails"

assertEquals "testJavaDesktop" "$(tail -n 1 "${TESTS_HOME}/../../test-java-desktop.sh" 2> /dev/null || true)" \
   "./test-java-desktop.sh runs testJavaDesktop"

status="$(runTask runJavaDesktop)"
assertEquals "0 javac javac java" "${status} $(callsOf)" "runJavaDesktop compiles the SDK and the desktop sources, not their tests, then runs the desktop"
assertContains "$(cat "${CALLS}")"$'\n' "java -Dinterim.resources=${SANDBOX}/resources -cp ${SANDBOX}/build/java/InterimJavaDesktop:${SANDBOX}/build/java/InterimSDK com.consultar.interim.javadesktop.Interim_JavaDesktop"$'\n' \
   "runJavaDesktop starts with no run, which opens the lobby, when it is given none"

status="$(runTask runJavaDesktop games)"
assertContains "$(cat "${CALLS}")" "java -Dinterim.resources=${SANDBOX}/resources -cp ${SANDBOX}/build/java/InterimJavaDesktop:${SANDBOX}/build/java/InterimSDK com.consultar.interim.javadesktop.Interim_JavaDesktop games" \
   "runJavaDesktop opens the run it is given"

status="$(runTask runJavaDesktop some/pack.dsk)"
assertContains "$(cat "${CALLS}")" "java -Dinterim.resources=${SANDBOX}/resources -cp ${SANDBOX}/build/java/InterimJavaDesktop:${SANDBOX}/build/java/InterimSDK com.consultar.interim.javadesktop.Interim_JavaDesktop some/pack.dsk" \
   "runJavaDesktop boots the pack it is given"

status="$(FAILING_TOOL="javac -encoding UTF-8 -Xlint:all -Werror -d" runTask runJavaDesktop)"
assertEquals "1 javac" "${status} $(callsOf)" "runJavaDesktop runs nothing when the SDK does not compile"

assertEquals 'runJavaDesktop "$@"' "$(tail -n 1 "${TESTS_HOME}/../../run-java-desktop.sh" 2> /dev/null || true)" \
   "./run-java-desktop.sh runs runJavaDesktop with its arguments"

[ "${FAILURES}" -eq 0 ]
