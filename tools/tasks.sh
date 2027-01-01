ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD_HOME="${ROOT}/build"
TESTS_DIR="${ROOT}/cpp/InterimTests"
TOOLS_DIR="${ROOT}/cpp/InterimTools"
TOOLS_BUILD="${TOOLS_BUILD:-${BUILD_HOME}/InterimTools}"
SDK_SOURCES="${ROOT}/java/InterimSDK/src"
SDK_SOURCES_BY_HAND="${ROOT}/java/InterimSDK/src-by-hand"
SDK_CLASSES="${BUILD_HOME}/java/InterimSDK"
HANDWRITTEN_JAVA_SOURCES="${ROOT}/java/InterimBabel/src"
DESKTOP_SOURCES="${ROOT}/java/InterimJavaDesktop/src"
DESKTOP_TESTS="${ROOT}/java/InterimJavaDesktop/test"
DESKTOP_CLASSES="${BUILD_HOME}/java/InterimJavaDesktop"
DESKTOP_TEST_CLASSES="${BUILD_HOME}/java/InterimJavaDesktopTests"
BROWNIELIBS_HOME="${BROWNIELIBS_HOME:-$(cd "${ROOT}/.." && pwd)/brownielibs}"
WASM_BUILD="${WASM_BUILD:-${BUILD_HOME}/InterimEmscripten}"
DEMO_SITES="${BUILD_HOME}/sites"
VERIFIED_TREES="${INTERIM_VERIFIED_TREES:-${HOME}/.cache/interim/verified-trees}"
PUBLISH_DESTINATION_FILE="${INTERIM_PUBLISH_DESTINATION_FILE:-${HOME}/.config/interim/publish-destination}"
RESOURCES="${INTERIM_RESOURCES:-${ROOT}/resources}"
JUNIT_CONSOLE_URL="https://repo1.maven.org/maven2/org/junit/platform/junit-platform-console-standalone/1.13.4/junit-platform-console-standalone-1.13.4.jar"
JUNIT_CONSOLE_SHA256="3fdfc37e29744a9a67dd5365e81467e26fbde0b7aa204e6f8bbe79eeaa7ae892"
JUNIT_CONSOLE_JAR="${RESOURCES}/.cache/java/junit-platform-console-standalone-1.13.4.jar"
IVY_PACK="${ROOT}/tools/ivy-pack"
IVY="${RESOURCES}/restricted/disks/trident/ivy.dsk300"
IVY_IN_PROGRESS="${RESOURCES}/restricted/disks/trident/ivy-in-progress.dsk300"
INDIGO_PACK="${ROOT}/tools/indigo-pack"
INDIGO="${RESOURCES}/restricted/disks/trident/indigo.dsk300"
INDIGO_IN_PROGRESS="${RESOURCES}/restricted/disks/trident/indigo-in-progress.dsk300"
DIABLO_PACKS="${RESOURCES}/restricted/disks/diablo"
POPPY_ON_IVY=(store-poppy 'oPpp>yoPpp.yeHpl!+' "the documents of Poppy")
PHOTOS_ON_IVY=(store-photos 'IA>Ssumcoo.nia!s' "the photographs")
LAST_PROGRAM_ON_INDIGO='lAotoFtn>srAorsw01a.!l'
EMSDK_IMAGE="emscripten/emsdk:6.0.12"
EMSDK_CACHE_VOLUME="emsdk-cache-${EMSDK_IMAGE##*:}"
BROWSER_TESTS_DIR="${ROOT}/Emscripten/test/runner"
BROWSER_TESTS_BUILD="${BROWSER_TESTS_BUILD:-${BUILD_HOME}/InterimBrowserTests/$(uname -s)-$(uname -m)}"
BROWSER_TESTS_IMAGE="interim-browser-tests"
BENCHMARK_TEST_CASE="Alto II screen booting xmsmall.dsk*"
ACCEPTANCE_SUITES="acceptance*"
LONG_ACCEPTANCE_SUITE="acceptance-long"
BENCHMARK_CYCLES="60M"
IOS_SCHEME=(-project "${ROOT}/iOS/Interim.xcodeproj" -scheme Interim)
INTERIM_IPAD="${INTERIM_IPAD:-iPad Pro 13-inch (M5)}"
INTERIM_IPHONE="${INTERIM_IPHONE:-iPhone 17}"
IPHONE_TESTS=(
   InterimTests/AltoScreenViewTests
   InterimTests/TouchMouseTests
   InterimTests/SceneDelegateTests/testOpensTheHelpByItselfEachTimeARunOrARoomStarts
   InterimTests/RunListViewControllerTests/testShowsItsWholeTitleInTheBarOfAnIPadAndOfAnIPhone
)
APP_ABORTED=134

source "${ROOT}/tools/tasks/testing.sh"
source "${ROOT}/tools/tasks/native-tools.sh"
source "${ROOT}/tools/tasks/java-sdk.sh"
source "${ROOT}/tools/tasks/java-desktop.sh"
source "${ROOT}/tools/tasks/wasm.sh"
source "${ROOT}/tools/tasks/publishing.sh"
source "${ROOT}/tools/tasks/ios.sh"
source "${ROOT}/tools/tasks/landing.sh"
source "${ROOT}/tools/tasks/python.sh"
source "${ROOT}/tools/tasks/models.sh"
source "${ROOT}/tools/tasks/sounds.sh"

fetchResources() {
   case "${1:-}" in
      "" | --*) "${ROOT}/tools/fetch-resources.sh" "$@" ;;
      *)        "${ROOT}/tools/fetch-demo.sh" "$@" ;;
   esac
}

fetchDocumentation() {
   "${ROOT}/tools/fetch-preservation.sh" schematics-manuals
}

clean() {
   local attempt
   for attempt in 1 2 3 4 5; do
      rm -rf "${ROOT}/build" 2> /dev/null && return 0
      sleep 1
   done
   rm -rf "${ROOT}/build"
}
