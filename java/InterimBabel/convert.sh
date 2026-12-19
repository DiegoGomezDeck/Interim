#!/bin/bash

set -euo pipefail

BABEL_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${BABEL_DIR}/../.." && pwd)"
BABEL_HOME="${BABEL_HOME:-$(cd "${ROOT}/.." && pwd)/babel}"
BABEL_CP="${BABEL_HOME}/bin:${BABEL_HOME}/lib/javax.json-1.1.4.jar:${BABEL_HOME}/lib/javax.json-api-1.1.4.jar"
CLASSES="${BABEL_DIR}/bin"
SDK_PACKAGE="java/InterimSDK/src/com/consultar/interim"

rm -rf "${CLASSES}"
mkdir -p "${CLASSES}"
javac -encoding UTF-8 -cp "${BABEL_CP}" -d "${CLASSES}" $(find "${BABEL_DIR}/src" -name '*.java')

removeJavaWithoutCoreHeader() {
   local java header
   (cd "${ROOT}" && find "${SDK_PACKAGE}" -name '*.java' 2>/dev/null | sort) | while read -r java; do
      header="cpp/Interim/${java#"${SDK_PACKAGE}/"}"
      header="${header%.java}.hpp"
      if [ ! -e "${ROOT}/${header}" ]; then
         rm "${ROOT}/${java}"
         echo "Removed ${java}: no ${header}"
      fi
   done
}

coreFoldersWithSources() {
   local folder
   (cd "${ROOT}" && find cpp/Interim -type d | sort) | while read -r folder; do
      if [ -n "$(find "${ROOT}/${folder}" -maxdepth 1 -name '*.[ch]pp' | head -1)" ]; then
         echo "${folder}"
      fi
   done
}

convertFolder() {
   local output status=0
   output="$(java -cp "${CLASSES}:${BABEL_CP}" com.consultar.interim.babel.InterimBabel "${ROOT}" "$1" 2>&1)" || status=$?
   echo "${output}"
   return "${status}"
}

removeJavaWithoutCoreHeader

export CLASSES BABEL_CP ROOT
export -f convertFolder
coreFoldersWithSources | xargs -n 1 -P "${CONVERSION_JOBS:-$(getconf _NPROCESSORS_ONLN)}" bash -c 'convertFolder "$1"' convertFolder
