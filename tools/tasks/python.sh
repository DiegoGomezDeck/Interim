installPythonLibraries() {
   local program="$1" build="$2"
   local installed="${build}/python/requirements.txt"
   cmp -s "${program}/requirements.txt" "${installed}" && return
   "${INTERIM_PYTHON:-python3.13}" -m venv "${build}/python" &&
   "${build}/python/bin/python" -m pip install --quiet --requirement "${program}/requirements.txt" &&
   cp "${program}/requirements.txt" "${installed}"
}

testPythonProgram() {
   local program="$1" build="$2"
   installPythonLibraries "${program}" "${build}" &&
   "${build}/python/bin/python" -m unittest discover --start-directory "${program}" --top-level-directory "${program}"
}
