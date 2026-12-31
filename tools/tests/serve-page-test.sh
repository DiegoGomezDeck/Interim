#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
WORK="$(mktemp -d)"
SERVER=""

trap '[ -z "${SERVER}" ] || kill "${SERVER}" 2> /dev/null || true; rm -rf "${WORK}"' EXIT

freePort() {
   python3 -I -c 'import socket; s = socket.socket(); s.bind(("127.0.0.1", 0)); print(s.getsockname()[1])'
}

interruptibly() {
   exec python3 -I -c 'import os, signal, sys; signal.signal(signal.SIGINT, signal.SIG_DFL); os.execvp(sys.argv[1], sys.argv[1:])' "$@"
}

startServer() {
   interruptibly python3 "${TESTS_HOME}/../serve-page.py" "${PORT}" "${WORK}/page" > "${WORK}/output" 2>&1 &
   SERVER=$!
   waitForServer
}

waitForServer() {
   local attempts=100
   while [ "${attempts}" -gt 0 ] && kill -0 "${SERVER}" 2> /dev/null && [ "$(answerTo "")" == "000" ]; do
      sleep 0.1
      attempts=$((attempts - 1))
   done
}

answerTo() {
   local path="$1"
   shift
   curl -s --noproxy '*' -D "${WORK}/headers" -o "${WORK}/body" -w '%{http_code}' \
      "$@" "http://127.0.0.1:${PORT}/${path}" || true
}

header() {
   (tr -d '\r' < "${WORK}/headers" | sed -n "s/^$1: //p") 2> /dev/null || true
}

mkdir "${WORK}/page"
printf 'first build' > "${WORK}/page/index.html"
touch -t 202001010000 "${WORK}/page/index.html"
PORT="$(freePort)"
startServer

assertEquals "200" "$(answerTo "")" "serve-page serves the folder it is given"
assertEquals "first build" "$(cat "${WORK}/body" 2>&1)" "serve-page serves the page's index.html"
assertEquals "no-cache" "$(header Cache-Control)" "serve-page makes the browser ask before it uses its copy of a file"

assertEquals "same-origin require-corp" "$(header Cross-Origin-Opener-Policy) $(header Cross-Origin-Embedder-Policy)" \
   "serve-page isolates the page from other origins, which browsers ask for to let it share memory among its threads"

SERVED_AT="$(header Last-Modified)"
assertEquals "304" "$(answerTo "" -H "If-Modified-Since: ${SERVED_AT}")" "serve-page sends no file again that has not changed"
assertEquals "no-cache" "$(header Cache-Control)" "serve-page makes the browser ask again after a file that has not changed"

printf 'second build' > "${WORK}/page/index.html"
assertEquals "200" "$(answerTo "" -H "If-Modified-Since: ${SERVED_AT}")" "serve-page sends a file again once it changes"
assertEquals "second build" "$(cat "${WORK}/body" 2>&1)" "serve-page sends the changed file"

assertEquals "404" "$(answerTo missing.json)" "serve-page answers 404 for a file that is not there"
assertEquals "no-cache" "$(header Cache-Control)" "serve-page makes the browser ask again for a file that was not there"

unzippedBody() {
   (gzip -dc < "${WORK}/body") 2> /dev/null || true
}

PACKS="${WORK}/page/restricted/disks/trident"
mkdir -p "${PACKS}"
printf 'T-300 image' > "${PACKS}/ivy.dsk300"
touch -t 202001010000 "${PACKS}/ivy.dsk300"
printf 'T-80 image' > "${PACKS}/certified.dsk80"

assertEquals "200" "$(answerTo restricted/disks/trident/ivy.dsk300.gz)" "serve-page answers for the compressed copy of a Trident pack, which is no file"
assertEquals "T-300 image" "$(unzippedBody)" "serve-page compresses a T-300 pack with gzip as it sends it"
assertEquals "$(wc -c < "${WORK}/body" | tr -d ' ')" "$(header Content-Length)" "serve-page says how long the compressed pack is"
assertEquals "no-cache" "$(header Cache-Control)" "serve-page makes the browser ask before it uses its copy of a compressed pack"

SERVED_AT="$(header Last-Modified)"
assertEquals "304" "$(answerTo restricted/disks/trident/ivy.dsk300.gz -H "If-Modified-Since: ${SERVED_AT}")" "serve-page compresses no pack again that has not changed"

printf 'T-300 image, written' > "${PACKS}/ivy.dsk300"
assertEquals "200" "$(answerTo restricted/disks/trident/ivy.dsk300.gz -H "If-Modified-Since: ${SERVED_AT}")" "serve-page sends a compressed pack again once the pack changes"
assertEquals "T-300 image, written" "$(unzippedBody)" "serve-page compresses the changed pack"

answerTo restricted/disks/trident/certified.dsk80.gz > /dev/null
assertEquals "T-80 image" "$(unzippedBody)" "serve-page compresses the T-80 packs too"
assertEquals "certified.dsk80
ivy.dsk300" "$(ls "${PACKS}")" "serve-page writes nothing next to the packs"

printf 'an old copy' > "${PACKS}/ivy.dsk300.gz"
answerTo restricted/disks/trident/ivy.dsk300.gz > /dev/null
assertEquals "T-300 image, written" "$(unzippedBody)" "serve-page sends the pack as it is now, not a compressed copy left next to it"

assertEquals "404" "$(answerTo restricted/disks/trident/missing.dsk300.gz)" "serve-page answers 404 for the compressed copy of a pack that is not there"

kill -INT "${SERVER}"
wait "${SERVER}" || true
assertEquals "" "$(grep Traceback "${WORK}/output" || true)" "serve-page ends with no traceback on Ctrl+C"

[ "${FAILURES}" -eq 0 ]
