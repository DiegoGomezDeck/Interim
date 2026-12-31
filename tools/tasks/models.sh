MODELS="${ROOT}/models"
MODELS_PROGRAM="${MODELS}/program"
MODELS_BUILD="${MODELS_BUILD:-${BUILD_HOME}/models}"
MODELS_PYTHON="${MODELS_BUILD}/python/bin/python"
MODELS_SCREENSHOT="${ROOT}/resources/screenshots/smalltalk-76-dragon-curve.png"
ALTO_VIEWER="${ALTO_VIEWER:-${BUILD_HOME}/sites/alto-3d}"

buildModels() {
   installModelLibraries &&
   "${MODELS_PYTHON}" "${MODELS_PROGRAM}/build.py" "${MODELS_SCREENSHOT}" "${MODELS}" &&
   exportModels
}

buildAltoViewer() {
   installModelLibraries &&
   exportModels &&
   assembleAltoViewer "${MODELS_BUILD}" "${ALTO_VIEWER}"
}

assembleAltoViewer() {
   "${ROOT}/tools/assemble-alto-viewer.sh" "$@"
}

exportModels() {
   "${MODELS_PYTHON}" "${MODELS_PROGRAM}/export.py" "${MODELS_BUILD}" "${MODELS}/alto-ii-textures.blend" "${MODELS}/alto-ii-colors.blend" "${MODELS}/hytype-textures.blend" "${MODELS}/hytype-colors.blend" "${MODELS}/dover-textures.blend" "${MODELS}/dover-colors.blend"
}

testModels() {
   installModelLibraries &&
   "${MODELS_PYTHON}" -m unittest discover --start-directory "${MODELS_PROGRAM}" --top-level-directory "${MODELS_PROGRAM}"
}

installModelLibraries() {
   local installed="${MODELS_BUILD}/python/requirements.txt"
   cmp -s "${MODELS_PROGRAM}/requirements.txt" "${installed}" && return
   "${INTERIM_PYTHON:-python3.13}" -m venv "${MODELS_BUILD}/python" &&
   "${MODELS_PYTHON}" -m pip install --quiet --requirement "${MODELS_PROGRAM}/requirements.txt" &&
   cp "${MODELS_PROGRAM}/requirements.txt" "${installed}"
}
