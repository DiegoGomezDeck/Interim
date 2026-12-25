buildTools() {
   make -s -C "${TOOLS_DIR}" BUILD_DIR="${TOOLS_BUILD}" >&2
}

listDiskPackFiles() {
   buildTools || return
   "${TOOLS_BUILD}/dsk-ls" "$@"
}

runAltoWithNoScreen() {
   buildTools || return
   "${TOOLS_BUILD}/alto-run" "${RESOURCES}/restricted" "$@"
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
   if ! "${TOOLS_BUILD}/room-operator" "${RESOURCES}/restricted" "${IVY_PACK}/$1.room.json" "${IVY_PACK}/$1.operator"; then
      rm -f "${IVY_IN_PROGRESS}"
      return 1
   fi
}
