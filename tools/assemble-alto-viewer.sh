#!/bin/bash
# Usage: tools/assemble-alto-viewer.sh <folder of the .glb models> <folder of the page>

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
source "${root}/tools/download.sh"
models="$1"
page="$2"
work="$(mktemp -d)"
url="${MODEL_VIEWER_URL:-https://registry.npmjs.org/@google/model-viewer/-/model-viewer-4.4.0.tgz}"
digest="${MODEL_VIEWER_DIGEST:-8b621bd58da86cfa9908aaedf5a263d49770d08fc9e04ca661e3019616565f02}"
DOWNLOAD_OPTIONS="--silent --show-error"
trap 'rm -rf "${work}"' EXIT

downloadLibrary() {
   download_verified "${url}" "${work}/model-viewer.tgz" has_digest 256 "${digest}"
   tar xzf "${work}/model-viewer.tgz" -C "${work}" package/dist/model-viewer.min.js package/LICENSE
}

assemblePage() {
   local model
   mkdir -p "${page}"
   cp "${root}/models/viewer/index.html" "${page}/index.html"
   cp "${work}/package/dist/model-viewer.min.js" "${page}/model-viewer.min.js"
   cp "${work}/package/LICENSE" "${page}/model-viewer.LICENSE"
   for model in "${models}"/*.glb; do
      gzip -9nc "${model}" > "${page}/$(basename "${model}").gz"
   done
}

downloadLibrary
rm -rf "${page}"
assemblePage
