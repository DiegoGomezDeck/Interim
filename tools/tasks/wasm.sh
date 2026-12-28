runWeb() {
   if isPort "${1:-8000}"; then
      runWebWith "" "${1:-8000}"
   else
      runWebWith "$1" "${2:-8000}"
   fi
}

isPort() {
   [[ "$1" =~ ^[0-9]+$ ]]
}

runWebWith() {
   local demo="$1" port="$2"
   fetchResources ${demo:+"${demo}"} \
      && buildWasm MODE=release \
      && serveWasm release "${port}"
}

buildWasm() {
   compileWasm "$@" && stampThePage "$@"
}

stampThePage() {
   local page="${WASM_BUILD}/$(modeOf "$@")/app"
   if [ -d "${page}" ]; then
      "${ROOT}/tools/stamp-version.sh" "${ROOT}/resources/help/shared/version.html" "${page}/help/shared/version.html"
   fi
}

modeOf() {
   local argument mode="release"
   for argument in "$@"; do
      case "${argument}" in
         MODE=*) mode="${argument#MODE=}" ;;
      esac
   done
   echo "${mode}"
}

compileWasm() {
   local CONTAINER_RUNTIME="$(containerRuntime)"
   if [ -n "${CONTAINER_RUNTIME:-}" ]; then
      buildWasmInContainer "$@"
   elif isInstalled em++; then
      make -C "${ROOT}/Emscripten" -j"$(processorCount)" WASM_BUILD="${WASM_BUILD}" "$@"
   else
      echo "- Install Docker and start it, or activate an emsdk with em++ on the PATH"
      return 1
   fi
}

containerRuntime() {
   if [ -n "${CONTAINER_RUNTIME:-}" ]; then
      echo "${CONTAINER_RUNTIME}"
   elif ! isInstalled em++ && isInstalled docker; then
      echo docker
   fi
}

isInstalled() {
   command -v "$1" > /dev/null
}

buildWasmInContainer() {
   "${CONTAINER_RUNTIME}" run --rm \
      -v "${ROOT}":/src \
      -v "${EMSDK_CACHE_VOLUME}":/emsdk/upstream/emscripten/cache \
      -u "$(id -u):$(id -g)" \
      ${INTERIM_WARNINGS_STOP_THE_BUILD:+-e "INTERIM_WARNINGS_STOP_THE_BUILD=${INTERIM_WARNINGS_STOP_THE_BUILD}"} \
      -w /src/Emscripten \
      "${EMSDK_IMAGE}" \
      make -j"$(processorCount)" FILE_PREFIX_MAP="/src=${ROOT}" "$@"
}

testWasm() {
   local mode="${1:-release}" CONTAINER_RUNTIME="$(containerRuntime)"
   buildWasm MODE="${mode}" tests || return
   if [ -n "${CONTAINER_RUNTIME:-}" ]; then
      runBrowserTestsInContainer "${mode}"
   else
      runBrowserTests "${mode}"
   fi
}

runBrowserTests() {
   make -C "${BROWSER_TESTS_DIR}" -j"$(processorCount)" BUILD_DIR="${BROWSER_TESTS_BUILD}" all unit-test \
      && INTERIM_RESOURCES="${RESOURCES}" "${BROWSER_TESTS_BUILD}/interim-browser-tests" "${WASM_BUILD}/$1"
}

runBrowserTestsInContainer() {
   "${CONTAINER_RUNTIME}" build -q -t "${BROWSER_TESTS_IMAGE}" - < "${BROWSER_TESTS_DIR}/Dockerfile" \
      && "${CONTAINER_RUNTIME}" run --rm \
         -v "${ROOT}":/src:ro \
         -v "${BUILD_HOME}":/src/build \
         -e BROWSER_TESTS_BUILD=/src/build/InterimBrowserTests/container \
         ${INTERIM_CONCURRENT_CHECKS:+-e "INTERIM_CONCURRENT_CHECKS=${INTERIM_CONCURRENT_CHECKS}"} \
         ${INTERIM_RESOURCES:+-v "${INTERIM_RESOURCES}:/resources:ro" -e INTERIM_RESOURCES=/resources} \
         ${INTERIM_WARNINGS_STOP_THE_BUILD:+-e "INTERIM_WARNINGS_STOP_THE_BUILD=${INTERIM_WARNINGS_STOP_THE_BUILD}"} \
         -w /src \
         "${BROWSER_TESTS_IMAGE}" \
         bash -c "source tools/tasks.sh && runBrowserTests $1"
}

serveWasm() {
   local mode="${1:-release}" port="${2:-8000}"
   local page="${WASM_BUILD}/${mode}/app"
   if [ ! -d "${page}" ]; then
      echo "- No page in ${page}: run ./build-wasm.sh MODE=${mode} first"
      return 1
   fi
   ln -sfn "${RESOURCES}/restricted" "${page}/restricted"
   "${ROOT}/tools/list-restricted.sh" "${RESOURCES}/restricted" 'snapshots/*.snapshot' > "${page}/snapshots.json"
   echo "Interim: http://127.0.0.1:${port}/"
   python3 "${ROOT}/tools/serve-page.py" "${port}" "${page}"
}
