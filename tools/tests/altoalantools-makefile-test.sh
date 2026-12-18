#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"
FAILURES=0

trap 'rm -rf "${FAKES}"' EXIT

planMake() {
   make -n -B -s -C "${ROOT}/cpp/AltoAlanTools" "$@" > "${FAKES}/plan" 2>&1 || echo "exit $?" >> "${FAKES}/plan"
}

compileCommands() {
   grep -e ' -c ' "${FAKES}/plan" || true
}

compiles() {
   compileCommands | grep -c -e " -c [^ ]*$1 " || true
}

linkCommand() {
   grep -e ' -o [^ ]*/build/AltoAlanTools/dsk-ls *$' "${FAKES}/plan" || true
}

assertEquals() {
   local expected="$1" actual="$2" test="$3"
   if [ "${actual}" == "${expected}" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   expected: ${expected}"
      echo "   actual:   ${actual}"
      FAILURES=$((FAILURES + 1))
   fi
}

planMake
assertEquals "1" "$(linkCommand | wc -l | tr -d ' ')" \
   "the tools link dsk-ls into build/AltoAlanTools"
assertEquals "1" "$(compiles dsk-ls.cpp)" \
   "dsk-ls compiles its main"
assertEquals "1" "$(compiles AltoAlan/filesystem/SysDir.cpp)" \
   "dsk-ls compiles the core's file system"
assertEquals "1" "$(compiles AltoAlanPlatform/listing/DskLs.cpp)" \
   "dsk-ls compiles the platform's listing"
assertEquals "0" "$(compiles AltoAlan/cpu/Processor.cpp)" \
   "dsk-ls compiles no emulator code it does not need"
assertEquals "0" "$(compileCommands | grep -c -v -e '-O2' || true)" \
   "dsk-ls compiles optimized"

[ "${FAILURES}" -eq 0 ]
