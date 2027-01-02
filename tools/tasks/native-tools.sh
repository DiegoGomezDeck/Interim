buildTools() {
   make -s -C "${TOOLS_DIR}" BUILD_DIR="${TOOLS_BUILD}" >&2
}

listDiskPackFiles() {
   buildTools || return
   "${TOOLS_BUILD}/dsk-ls" "$@"
}

runAltoWithNoScreen() {
   buildTools || return
   "${TOOLS_BUILD}/alto-run" "${ROOT}/resources" "${RESOURCES}/restricted" "$@"
}

buildSplash() {
   buildTools || return
   paintSplash 2 "${ROOT}/Emscripten/InterimAppEmscripten/html/splash.png" \
      && paintSplash 1 "${ROOT}/iOS/Interim/LooseAlto.png"
}

paintSplash() {
   "${TOOLS_BUILD}/splash-picture" "${ROOT}/tools/splash/motto.png" "$1" "$2"
}

buildIcons() {
   buildTools || return
   "${TOOLS_BUILD}/icon-pictures" "${ROOT}"
}

assembleMicrocode() {
   buildTools || return
   "${TOOLS_BUILD}/assemble-microcode" "$@"
}

buildIvyPack() {
   if [ ! -e "${IVY}" ]; then
      buildIvyWithItsUsers || return
      echo "- 3 of 4: an operator stores the documents of Poppy"
      storeInIvy "${POPPY_ON_IVY[@]}" || return
      echo "- 4 of 4: an operator stores the photographs"
      storeInIvy "${PHOTOS_ON_IVY[@]}" || return
   fi
   addToIvy "${POPPY_ON_IVY[@]}" || return
   addToIvy "${PHOTOS_ON_IVY[@]}" || return
   echo "- resources/restricted/disks/trident/ivy.dsk300 is ready"
}

buildIvyWithItsUsers() {
   echo "- Building the pack of Ivy takes from 7 to 25 minutes, once"
   buildTools || return
   echo "- 1 of 4: TFU certifies a blank T-300 and IFS makes its file system"
   operateIvyRoom initialise || return
   echo "- 2 of 4: an operator enrols Alan and Adele and starts the mail"
   operateIvyRoom enrol || return
   mv "${IVY_IN_PROGRESS}" "${IVY}"
}

addToIvy() {
   local fileNameWithItsBytesSwapped="$2" files="$3"
   if ! holds "${fileNameWithItsBytesSwapped}" "${IVY}"; then
      echo "- Adding ${files} to the pack of Ivy takes about 5 minutes, once"
      buildTools || return
      storeInIvy "$@"
   fi
}

storeInIvy() {
   local script="$1" fileNameWithItsBytesSwapped="$2" files="$3"
   operateIvyRoom "${script}" || return
   if ! holds "${fileNameWithItsBytesSwapped}" "${IVY_IN_PROGRESS}"; then
      echo "- Ivy did not take ${files}"
      rm -f "${IVY_IN_PROGRESS}"
      return 1
   fi
   mv "${IVY_IN_PROGRESS}" "${IVY}"
}

holds() {
   LC_ALL=C grep -a -q -s -F -e "$1" "$2"
}

operateIvyRoom() {
   operateServerRoom "${IVY_PACK}/$1" "${IVY_IN_PROGRESS}"
}

operateServerRoom() {
   local script="$1" inProgress="$2"
   if ! "${TOOLS_BUILD}/room-operator" "${ROOT}/resources" "${RESOURCES}/restricted" "${script}.room.json" "${script}.operator"; then
      rm -f "${inProgress}"
      return 1
   fi
}

buildIndigoPack() {
   if [ ! -e "${INDIGO}" ]; then
      buildIndigoWithItsPrograms || return
   fi
   echo "- resources/restricted/disks/trident/indigo.dsk300 is ready"
}

buildIndigoWithItsPrograms() {
   echo "- Building the pack of Indigo takes from 5 to 20 minutes, once"
   buildTools || return
   echo "- 1 of 2: TFU certifies a blank T-300 and IFS makes its file system"
   operateIndigoRoom initialise || return
   echo "- 2 of 2: an operator stores the programs of a new disk"
   operateIndigoRoom store-programs || return
   if ! holds "${LAST_PROGRAM_ON_INDIGO}" "${INDIGO_IN_PROGRESS}"; then
      echo "- Indigo did not take the programs of a new disk"
      rm -f "${INDIGO_IN_PROGRESS}"
      return 1
   fi
   mv "${INDIGO_IN_PROGRESS}" "${INDIGO}"
}

operateIndigoRoom() {
   operateServerRoom "${INDIGO_PACK}/$1" "${INDIGO_IN_PROGRESS}"
}

buildTexPack() {
   buildCompiledPack tex.dsk44 TeX Tex.bcd "10 to 20"
}

buildMockingbirdPack() {
   buildCompiledPack mockingbird.dsk44 Mockingbird music.bcd "15 to 30"
}

buildStrawPack() {
   buildCompiledPack straw.dsk44 Straw Straw.bcd "5 to 15"
}

buildBeadsPack() {
   buildCompiledPack beads.dsk44 Beads beads.bcd "3 to 10"
}

buildShazamPack() {
   buildCompiledPack shazam.dsk SHAZAM ASMALL.SV "4 to 15"
}

buildPoplarPack() {
   buildCompiledPack poplar.dsk44 Poplar Poplar.bcd "4 to 15"
}

buildTeleSilPack() {
   buildCompiledPack telesil.dsk44 TeleSil TeleSil.bcd "3 to 15"
}

buildBouncePack() {
   buildCompiledPack bounce.dsk BOUNCE bounce.RUN "1 to 5"
}

buildWOPRPack() {
   buildCompiledPack wopr.dsk WOPR wopr.RUN "1 to 5"
}

buildPacks() {
   local failed=""
   buildIvyPack || failed="${failed} ivy"
   buildIndigoPack || failed="${failed} indigo"
   buildTexPack || failed="${failed} tex"
   buildMockingbirdPack || failed="${failed} mockingbird"
   buildStrawPack || failed="${failed} straw"
   buildBeadsPack || failed="${failed} beads"
   buildShazamPack || failed="${failed} shazam"
   buildPoplarPack || failed="${failed} poplar"
   buildTeleSilPack || failed="${failed} telesil"
   buildBouncePack || failed="${failed} bounce"
   buildWOPRPack || failed="${failed} wopr"
   if [ -n "${failed}" ]; then
      echo "- These packs failed:${failed}. Run ./build-packs.sh again to make only those"
      return 1
   fi
   echo "- Every pack is ready"
}

buildCompiledPack() {
   local pack="$1" name="$2" bound="$3" minutes="$4"
   if [ ! -e "${DIABLO_PACKS}/${pack}" ]; then
      compileOnAlto "${pack}" "${name}" "${bound}" "${minutes}" || return
   fi
   echo "- resources/restricted/disks/diablo/${pack} is ready"
}

compileOnAlto() {
   local pack="$1" name="$2" bound="$3" minutes="$4"
   local program="${pack%.*}"
   local inProgress="${DIABLO_PACKS}/${program}-in-progress.${pack##*.}"
   echo "- Compiling ${name} on an Alto takes from ${minutes} minutes, once"
   buildTools || return
   if operateCompilation "${program}" && hasProgram "${inProgress}" "${bound}"; then
      mv "${inProgress}" "${DIABLO_PACKS}/${pack}"
      return
   fi
   rm -f "${inProgress}"
   return 1
}

operateCompilation() {
   local folder="${ROOT}/tools/$1-pack"
   "${TOOLS_BUILD}/room-operator" "${ROOT}/resources" "${RESOURCES}/restricted" "${folder}/compile.room.json" "${folder}/compile.operator"
}

hasProgram() {
   if ! "${TOOLS_BUILD}/dsk-ls" "$1" | grep -i -w -F "$2" > /dev/null; then
      echo "- The Alto ended without $2"
      return 1
   fi
}
