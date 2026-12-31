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
   testPythonProgram "${MODELS_PROGRAM}" "${MODELS_BUILD}"
}

installModelLibraries() {
   installPythonLibraries "${MODELS_PROGRAM}" "${MODELS_BUILD}"
}
