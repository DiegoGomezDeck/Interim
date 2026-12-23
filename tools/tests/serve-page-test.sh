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

SERVED_AT="$(header Last-Modified)"
assertEquals "304" "$(answerTo "" -H "If-Modified-Since: ${SERVED_AT}")" "serve-page sends no file again that has not changed"
assertEquals "no-cache" "$(header Cache-Control)" "serve-page makes the browser ask again after a file that has not changed"

printf 'second build' > "${WORK}/page/index.html"
assertEquals "200" "$(answerTo "" -H "If-Modified-Since: ${SERVED_AT}")" "serve-page sends a file again once it changes"
assertEquals "second build" "$(cat "${WORK}/body" 2>&1)" "serve-page sends the changed file"

assertEquals "404" "$(answerTo missing.json)" "serve-page answers 404 for a file that is not there"
assertEquals "no-cache" "$(header Cache-Control)" "serve-page makes the browser ask again for a file that was not there"

kill -INT "${SERVER}"
wait "${SERVER}" || true
assertEquals "" "$(grep Traceback "${WORK}/output" || true)" "serve-page ends with no traceback on Ctrl+C"

[ "${FAILURES}" -eq 0 ]
