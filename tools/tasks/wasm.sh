buildWasm() {
   if [ -n "${CONTAINER_RUNTIME:-}" ]; then
      buildWasmInContainer "$@"
   elif command -v em++ > /dev/null; then
      make -C "${ROOT}/Emscripten" -j"$(processorCount)" WASM_BUILD="${WASM_BUILD}" "$@"
   else
      echo "- Set CONTAINER_RUNTIME (docker or podman) or activate an emsdk with em++ on the PATH"
      return 1
   fi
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
   local mode="${1:-release}"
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

compressTridentPacks() {
   local restricted="$1" pack
   while IFS= read -r -d '' pack; do
      if [ ! -f "${pack}.gz" ] || [ "${pack}" -nt "${pack}.gz" ]; then
         gzip -c "${pack}" > "${pack}.gz"
      fi
   done < <(find -H "${restricted}" \( -name '*.dsk80' -o -name '*.dsk300' \) -type f -print0)
}

serveWasm() {
   local mode="${1:-release}" port="${2:-8000}"
   local page="${WASM_BUILD}/${mode}/app"
   if [ ! -d "${page}" ]; then
      echo "- No page in ${page}: run ./build-wasm.sh MODE=${mode} first"
      return 1
   fi
   ln -sfn "${RESOURCES}/restricted" "${page}/restricted"
   "${ROOT}/tools/list-screenshots.sh" "${RESOURCES}/restricted" > "${page}/screenshots.json"
   "${ROOT}/tools/list-restricted.sh" "${RESOURCES}/restricted" 'snapshots/*.snapshot' > "${page}/snapshots.json"
   compressTridentPacks "${RESOURCES}/restricted"
   echo "Interim: http://127.0.0.1:${port}/"
   python3 -m http.server "${port}" --bind 127.0.0.1 --directory "${page}"
}
