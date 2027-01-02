#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"

trap 'rm -rf "${FAKES}"' EXIT

planMake() {
   make -n -B -s -C "${ROOT}/cpp/InterimTools" "$@" > "${FAKES}/plan" 2>&1 || echo "exit $?" >> "${FAKES}/plan"
}

compileCommands() {
   grep -e ' -c ' "${FAKES}/plan" || true
}

compiles() {
   compileCommands | grep -c -e " -c [^ ]*$1 " || true
}

linkCommand() {
   grep -e ' -o [^ ]*/build/InterimTools/dsk-ls *$' "${FAKES}/plan" || true
}

linksDskLsFromAClean() {
   make -s -C "${ROOT}/cpp/InterimTools" BUILD_DIR="${FAKES}/build" "${FAKES}/build/dsk-ls" > "${FAKES}/clean-link" 2>&1 && echo linked || echo "not linked: $(grep -m 1 -e 'undefined' "${FAKES}/clean-link" || tail -n 1 "${FAKES}/clean-link")"
}

altoRunLinkCommand() {
   grep -e ' -o [^ ]*/build/InterimTools/alto-run *$' "${FAKES}/plan" || true
}

roomOperatorLinkCommand() {
   grep -e ' -o [^ ]*/build/InterimTools/room-operator *$' "${FAKES}/plan" || true
}

assembleMicrocodeLinkCommand() {
   grep -e ' -o [^ ]*/build/InterimTools/assemble-microcode *$' "${FAKES}/plan" || true
}

planMake
assertEquals "1" "$(linkCommand | wc -l | tr -d ' ')" \
   "the tools link dsk-ls into build/InterimTools"
assertEquals "1" "$(compiles dsk-ls.cpp)" \
   "dsk-ls compiles its main"
assertEquals "1" "$(compiles Interim/filesystem/SysDir.cpp)" \
   "dsk-ls compiles the core's file system"
assertEquals "1" "$(compiles InterimPlatform/listing/DskLs.cpp)" \
   "dsk-ls compiles the platform's listing"
assertEquals "1" "$(linkCommand | grep -c -e 'Interim/disk/DiskAddress.o' || true)" \
   "dsk-ls links the disk address its pack file reads records at"
assertEquals "linked" "$(linksDskLsFromAClean)" \
   "dsk-ls links from a clean build, with every core class its pack file and file system use"
assertEquals "0" "$(linkCommand | grep -c -e 'Processor.o' || true)" \
   "dsk-ls links no emulator code it does not need"
assertEquals "0" "$(compileCommands | grep -c -v -e '-O2' || true)" \
   "the tools compile optimized"
assertEquals "1" "$(altoRunLinkCommand | wc -l | tr -d ' ')" \
   "the tools link alto-run into build/InterimTools"
assertEquals "1" "$(compiles alto-run.cpp)" \
   "alto-run compiles its main"
assertEquals "1" "$(compiles Interim/cpu/Processor.cpp)" \
   "alto-run compiles the emulator, once for both tools"
assertEquals "1" "$(compiles InterimHost/session/InterimSession.cpp)" \
   "alto-run compiles the session every host shares"
assertEquals "1" "$(compiles InterimShared/RunJSON.cpp)" \
   "alto-run compiles the runs every host shares"
assertEquals "1" "$(compiles InterimPlatform/running/AltoRun.cpp)" \
   "alto-run compiles the platform's command"
assertEquals "1" "$(compiles InterimPlatform/network/UDPEncapsulation.cpp)" \
   "alto-run compiles the UDP cable"
assertEquals "0" "$(compileCommands | grep -c -v -e '-flto' || true)" \
   "the tools compile for link time optimization, which runs the emulator more than twice as fast"
assertEquals "0" "$(compileCommands | grep -c -v -e '-ffp-contract=off' || true)" \
   "the tools round a multiplication before an addition on every processor, so ARM and Intel paint the same icons and splash"
assertEquals "1" "$(roomOperatorLinkCommand | grep -c -e '-flto' || true)" \
   "room-operator links with link time optimization"
assertEquals "1" "$(roomOperatorLinkCommand | wc -l | tr -d ' ')" \
   "the tools link room-operator into build/InterimTools"
assertEquals "1" "$(roomOperatorLinkCommand | grep -c -e 'running/RoomOperator.o' || true)" \
   "room-operator links the platform's command"
assertEquals "1" "$(roomOperatorLinkCommand | grep -c -e 'snapshots/NamedBlocks.o' || true)" \
   "room-operator links the snapshots it saves and opens"
assertEquals "1" "$(roomOperatorLinkCommand | grep -c -e 'images/FrameBufferPNGFile.o' || true)" \
   "room-operator links the pictures it saves"
assertEquals "1" "$(roomOperatorLinkCommand | grep -c -e 'hashing/CRC32.o' || true)" \
   "room-operator links the checksums of its pictures"
assertEquals "1" "$(roomOperatorLinkCommand | grep -c -e 'screen/ScreenText.o' || true)" \
   "room-operator links what finds a text on the screen"
assertEquals "1" "$(grep -c -e ' -o [^ ]*/build/InterimTools/splash-picture *$' "${FAKES}/plan" || true)" \
   "the tools link splash-picture into build/InterimTools"
assertEquals "1" "$(grep -c -e ' -o [^ ]*/build/InterimTools/icon-pictures *$' "${FAKES}/plan" || true)" \
   "the tools link icon-pictures into build/InterimTools"
assertEquals "1" "$(assembleMicrocodeLinkCommand | wc -l | tr -d ' ')" \
   "the tools link assemble-microcode into build/InterimTools"
assertEquals "1" "$(assembleMicrocodeLinkCommand | grep -c -e 'microassembler/MicroAssembler.o' || true)" \
   "assemble-microcode links the platform's microassembler"
assertEquals "1" "$(assembleMicrocodeLinkCommand | grep -c -e 'microassembler/mu/MuAssembler.o' || true)" \
   "assemble-microcode links the microassembler that reads Mu's language"
assertEquals "0" "$(assembleMicrocodeLinkCommand | grep -c -e 'Processor.o' || true)" \
   "assemble-microcode links no emulator code it does not need"

[ "${FAILURES}" -eq 0 ]
