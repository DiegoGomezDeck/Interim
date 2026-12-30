#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
source "${TESTS_HOME}/../download.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
MODELS="${SANDBOX}/models"
SITE="${SANDBOX}/sites/alto-3d"
PACKAGE="${SANDBOX}/model-viewer.tgz"

trap 'rm -rf "${SANDBOX}"' EXIT

write() {
   mkdir -p "$(dirname "$1")"
   printf '%s' "$2" > "$1"
}

makeModels() {
   write "${MODELS}/alto-ii-textures.glb" textures
   write "${MODELS}/alto-ii-colors.glb" colors
   write "${MODELS}/alto-ii-colors.usdz" usdz
}

makePackage() {
   write "${SANDBOX}/package/dist/model-viewer.min.js" viewer
   write "${SANDBOX}/package/dist/model-viewer.js" unused
   write "${SANDBOX}/package/LICENSE" license
   tar czf "${PACKAGE}" -C "${SANDBOX}" package
}

assemble() {
   MODEL_VIEWER_URL="file://${PACKAGE}" MODEL_VIEWER_DIGEST="$1" \
      "${ROOT}/tools/assemble-alto-viewer.sh" "${MODELS}" "${SITE}" > "${SANDBOX}/output" 2>&1 && echo done || echo failed
}

contentOf() {
   cat "${SITE}/$1" 2> /dev/null || echo nothing
}

unpacked() {
   gzip -dc "${SITE}/$1" 2> /dev/null || echo nothing
}

filesOf() {
   (cd "$1" 2> /dev/null && find . -type f | sed 's|^\./||' | LC_ALL=C sort)
}

makeModels
makePackage

write "${SITE}/index.html" previous
assertEquals "failed" "$(assemble 0000)" "assemble-alto-viewer fails when the library is not the one it expects"
assertEquals "previous" "$(contentOf index.html)" "assemble-alto-viewer leaves the page as it was when it fails"

write "${SITE}/old.html" old
write "${SANDBOX}/sites/another/index.html" another
assertEquals "done" "$(assemble "$(digest_of 256 "${PACKAGE}")")" "assemble-alto-viewer assembles the page"
assertEquals "alto-ii-colors.glb.gz
alto-ii-textures.glb.gz
index.html
model-viewer.LICENSE
model-viewer.min.js" "$(filesOf "${SITE}")" "the page has its models, its library and the license of the library, and nothing else"
assertEquals "textures" "$(unpacked alto-ii-textures.glb.gz)" "the model with textures travels compressed"
assertEquals "colors" "$(unpacked alto-ii-colors.glb.gz)" "the model in plain colors travels compressed"
assertEquals "viewer" "$(contentOf model-viewer.min.js)" "the library is the one of the package"
assertEquals "$(cat "${ROOT}/models/viewer/index.html")" "$(contentOf index.html)" "the page is the one of the repository"
assertEquals "another" "$(cat "${SANDBOX}/sites/another/index.html")" "assemble-alto-viewer leaves the other pages of the site alone"

[ "${FAILURES}" -eq 0 ]
