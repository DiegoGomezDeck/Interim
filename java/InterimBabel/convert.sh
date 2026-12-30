#!/bin/bash

set -euo pipefail

BABEL_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${BABEL_DIR}/../.." && pwd)"
BABEL_HOME="${BABEL_HOME:-$(cd "${ROOT}/.." && pwd)/babel}"
BABEL_CP="${BABEL_HOME}/bin:${BABEL_HOME}/lib/javax.json-1.1.4.jar:${BABEL_HOME}/lib/javax.json-api-1.1.4.jar"
CLASSES="${BABEL_DIR}/bin"
SDK_PACKAGE="java/InterimSDK/src/com/consultar/interim"
SHARED_PACKAGE="${SDK_PACKAGE}/shared"
HOST_PACKAGE="${SDK_PACKAGE}/host"
PLATFORM_PACKAGE="${SDK_PACKAGE}/platform"
CONVERTED_FOLDERS="cpp/Interim cpp/InterimShared cpp/InterimHost cpp/InterimPlatform"

rm -rf "${CLASSES}"
mkdir -p "${CLASSES}"
javac -encoding UTF-8 -cp "${BABEL_CP}" -d "${CLASSES}" $(find "${BABEL_DIR}/src" -name '*.java')

headerOf() {
   local java="$1" source
   if [[ "${java}" == "${SHARED_PACKAGE}/"* ]]; then
      source="cpp/InterimShared/${java#"${SHARED_PACKAGE}/"}"
   elif [[ "${java}" == "${HOST_PACKAGE}/"* ]]; then
      source="cpp/InterimHost/${java#"${HOST_PACKAGE}/"}"
   elif [[ "${java}" == "${PLATFORM_PACKAGE}/"* ]]; then
      source="cpp/InterimPlatform/${java#"${PLATFORM_PACKAGE}/"}"
   else
      source="cpp/Interim/${java#"${SDK_PACKAGE}/"}"
   fi
   echo "${source%.java}.hpp"
}

removeJavaWithoutHeader() {
   local java header
   (cd "${ROOT}" && find "${SDK_PACKAGE}" -name '*.java' 2>/dev/null | sort) | while read -r java; do
      header="$(headerOf "${java}")"
      if [ ! -e "${ROOT}/${header}" ]; then
         rm "${ROOT}/${java}"
         echo "Removed ${java}: no ${header}"
      fi
   done
}

convertedFoldersWithSources() {
   local folder
   (cd "${ROOT}" && find ${CONVERTED_FOLDERS} -type d | sort) | while read -r folder; do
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

removeJavaWithoutHeader

export CLASSES BABEL_CP ROOT
export -f convertFolder
convertedFoldersWithSources | xargs -n 1 -P "${CONVERSION_JOBS:-$(getconf _NPROCESSORS_ONLN)}" bash -c 'convertFolder "$1"' convertFolder
