#!/bin/bash

set -euo pipefail

BABEL_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${BABEL_DIR}/../.." && pwd)"
BABEL_HOME="${BABEL_HOME:-$(cd "${ROOT}/.." && pwd)/babel}"
BABEL_CP="${BABEL_HOME}/bin:${BABEL_HOME}/lib/javax.json-1.1.4.jar:${BABEL_HOME}/lib/javax.json-api-1.1.4.jar"
CLASSES="${BABEL_DIR}/bin"

rm -rf "${CLASSES}"
mkdir -p "${CLASSES}"
javac -encoding UTF-8 -cp "${BABEL_CP}" -d "${CLASSES}" $(find "${BABEL_DIR}/src" -name '*.java')
java -cp "${CLASSES}:${BABEL_CP}" com.consultar.altoalan.babel.AltoAlanBabel "${ROOT}"
