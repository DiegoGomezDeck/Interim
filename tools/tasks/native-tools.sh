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
   echo "- Building the pack of Ivy takes from 10 to 20 minutes, once"
   buildTools || return
   echo "- 1 of 2: TFU certifies a blank T-300 and IFS makes its file system"
   operateIvyRoom initialise || return
   echo "- 2 of 2: an operator enrols Alan and Adele and starts the mail"
   operateIvyRoom enrol || return
   compressTridentPacks "${RESOURCES}/restricted" || return
   echo "- resources/restricted/disks/trident/ivy.dsk300 is ready"
}

operateIvyRoom() {
   "${TOOLS_BUILD}/room-operator" "${RESOURCES}/restricted" "${IVY_PACK}/$1.room.json" "${IVY_PACK}/$1.operator"
}
