SOUNDS="${ROOT}/sounds"
SOUNDS_PROGRAM="${SOUNDS}/program"
SOUNDS_BUILD="${SOUNDS_BUILD:-${BUILD_HOME}/sounds}"

buildSounds() {
   installPythonLibraries "${SOUNDS_PROGRAM}" "${SOUNDS_BUILD}" &&
   "${SOUNDS_BUILD}/python/bin/python" "${SOUNDS_PROGRAM}/build.py" "${SOUNDS}"
}

testSounds() {
   testPythonProgram "${SOUNDS_PROGRAM}" "${SOUNDS_BUILD}"
}
