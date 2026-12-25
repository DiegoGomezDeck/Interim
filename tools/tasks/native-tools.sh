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
   if ! hasPoppy "${IVY}"; then
      if [ -e "${IVY}" ]; then
         addPoppyToIvy || return
      else
         buildWholeIvy || return
      fi
   fi
   echo "- resources/restricted/disks/trident/ivy.dsk300 is ready"
}

buildWholeIvy() {
   echo "- Building the pack of Ivy takes from 10 to 20 minutes, once"
   buildTools || return
   echo "- 1 of 3: TFU certifies a blank T-300 and IFS makes its file system"
   operateIvyRoom initialise || return
   echo "- 2 of 3: an operator enrols Alan and Adele and starts the mail"
   operateIvyRoom enrol || return
   mv "${IVY_IN_PROGRESS}" "${IVY}"
   echo "- 3 of 3: an operator stores the documents of Poppy"
   storePoppyInIvy
}

addPoppyToIvy() {
   echo "- Adding the documents of Poppy to the pack of Ivy takes about 5 minutes, once"
   buildTools || return
   storePoppyInIvy
}

storePoppyInIvy() {
   operateIvyRoom store-poppy || return
   if ! hasPoppy "${IVY_IN_PROGRESS}"; then
      echo "- Ivy did not take the documents of Poppy"
      rm -f "${IVY_IN_PROGRESS}"
      return 1
   fi
   mv "${IVY_IN_PROGRESS}" "${IVY}"
}

hasPoppy() {
   LC_ALL=C grep -a -q -s -F -e "${POPPY_HELP_INDEX_WITH_ITS_BYTES_SWAPPED}" "$1"
}

operateIvyRoom() {
   if ! "${TOOLS_BUILD}/room-operator" "${RESOURCES}/restricted" "${IVY_PACK}/$1.room.json" "${IVY_PACK}/$1.operator"; then
      rm -f "${IVY_IN_PROGRESS}"
      return 1
   fi
}
