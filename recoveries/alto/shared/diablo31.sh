#!/usr/bin/env bash
# Sourced by the recipes that add files to a Diablo 31 pack, the one with the operating system or the one with BCPL. They clean up "$WORK".

source "$(dirname "${BASH_SOURCE[0]}")/diablo44.sh"

readonly BCPL_PACK_SHA256="70299d7461c014b679fd39abebe8debce4c5768cc20cb0a1ccfe9a70eda3fcd2"

copy_os_pack() {
  fetch_palo
  build_par par-diablo31 203 12
  download "$ALTO_FILES_URL/disks/good/os20.16.empty.dsk" "$1" "$OS_PACK_SHA256"
}

copy_bcpl_pack() {
  fetch_palo
  build_par par-diablo31 203 12
  download "$ALTO_FILES_URL/disks/good/bcpl.dsk" "$1" "$BCPL_PACK_SHA256"
}

insert_in_diablo31() {
  local pack="$1" file="$2" name="$3"
  "$WORK/par-diablo31" -1 "$pack" -i "$file" "$name" -rw >> "$WORK/par.log"
}

insert_downloads() {
  local pack="$1" list="$2" url name sha256
  while read -r url name sha256; do
    download "$url" "$WORK/$name" "$sha256"
    insert_in_diablo31 "$pack" "$WORK/$name" "$name."
  done < "$list"
}

insert_text() {
  local pack="$1" text="$2" name="$3"
  tr '\n' '\r' < "$text" > "$WORK/text"
  insert_in_diablo31 "$pack" "$WORK/text" "$name."
}
