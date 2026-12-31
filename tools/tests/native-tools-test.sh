#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
FAKE_TOOLS="${SANDBOX}/tools"

trap 'rm -rf "${SANDBOX}"' EXIT

installFakes() {
   mkdir -p "${FAKE_BIN}" "${FAKE_TOOLS}"
   cat > "${FAKE_BIN}/make" <<SCRIPT
#!/bin/bash
printf '%s\n' "\$@" > "${SANDBOX}/make-arguments"
echo "clang++ -c dsk-ls.cpp"
exit "\$(cat "${SANDBOX}/make-status")"
SCRIPT
   chmod +x "${FAKE_BIN}/make"
   installFakeTool dsk-ls
   installFakeTool alto-run
   installFakeTool splash-picture
   installFakeTool icon-pictures
   installFakeTool assemble-microcode
}

installFakeTool() {
   cat > "${FAKE_TOOLS}/$1" <<SCRIPT
#!/bin/bash
printf '%s\n' "$1" "\$@" > "${SANDBOX}/tool-arguments"
echo "$1 \$*" >> "${SANDBOX}/tool-calls"
echo "what $1 prints"
exit "\$(cat "${SANDBOX}/tool-status")"
SCRIPT
   chmod +x "${FAKE_TOOLS}/$1"
}

answer() {
   echo "$1" > "${SANDBOX}/make-status"
   echo "$2" > "${SANDBOX}/tool-status"
   rm -f "${SANDBOX}/make-arguments" "${SANDBOX}/tool-arguments"
}

runTask() {
   (
      export PATH="${FAKE_BIN}:${PATH}"
      export TOOLS_BUILD="${FAKE_TOOLS}"
      export INTERIM_RESOURCES="/somewhere/resources"
      source "${ROOT}/tools/tasks.sh"
      "$@"
   )
}

statusOf() {
   local status=0
   runTask "$@" > /dev/null 2>&1 || status=$?
   echo "${status}"
}

assertRunsTheNativeTool() {
   local tool="$1" arguments="$2" output
   shift 2
   answer 0 0
   output="$(runTask "$@" 2> /dev/null)" || true
   assertEquals "$(printf '%s\n' -s -C "${ROOT}/cpp/InterimTools" "BUILD_DIR=${FAKE_TOOLS}")" "$(cat "${SANDBOX}/make-arguments" 2> /dev/null)" \
      "${tool} builds the native tools first, quietly, in the folder where it runs them"
   assertEquals "${tool} ${arguments}" "$(tr '\n' ' ' 2> /dev/null < "${SANDBOX}/tool-arguments" | sed 's/ $//')" \
      "${tool} runs the native ${tool} on ${arguments}"
   assertEquals "what ${tool} prints" "${output}" \
      "${tool} prints only what the native ${tool} does on its output, the build's on its error output"
   answer 2 0
   assertEquals "2" "$(statusOf "$@")" "${tool} fails when the build fails"
   assertEquals "no" "$([ -e "${SANDBOX}/tool-arguments" ] && echo yes || echo no)" \
      "${tool} does not run the native ${tool} when the build fails"
   answer 0 1
   assertEquals "1" "$(statusOf "$@")" "${tool} fails as the native ${tool} does"
}

installFakes

assertRunsTheNativeTool dsk-ls "path/to/pack.dsk" listDiskPackFiles path/to/pack.dsk
assertRunsTheNativeTool alto-run "${ROOT}/resources /somewhere/resources/restricted runs/ftp-server.json 60 en0" runAltoWithNoScreen runs/ftp-server.json 60 en0
assertRunsTheNativeTool assemble-microcode "sieve.mu roms/sieve" assembleMicrocode sieve.mu roms/sieve
assertRunsTheNativeTool icon-pictures "${ROOT}" buildIcons

rm -f "${SANDBOX}/tool-calls"
answer 0 0
runTask buildSplash > /dev/null 2>&1 || true
IOS_SPLASH="${ROOT}/iOS/Interim/LooseAlto"
assertEquals "splash-picture ${ROOT}/tools/splash/motto.png 2 ${ROOT}/Emscripten/InterimAppEmscripten/html/splash.png
splash-picture ${ROOT}/tools/splash/motto.png 1 ${IOS_SPLASH}.png" "$(cat "${SANDBOX}/tool-calls" 2> /dev/null)" \
   "buildSplash paints the splash of the web, twice as large as its page, and the one of iOS, as large as its page"
answer 0 1
assertEquals "1" "$(statusOf buildSplash)" "buildSplash fails as splash-picture does"

[ "${FAILURES}" -eq 0 ]
