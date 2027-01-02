#!/usr/bin/env bash
# Usage: tools/fetch-resources.sh [--write-manifest]

set -euo pipefail

readonly ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
readonly RESOURCES="$ROOT/resources"
readonly CACHE="$RESOURCES/.cache"
readonly NEXT="$CACHE/next"
readonly RESTRICTED="$NEXT/restricted"
readonly GPL="$NEXT/gpl"
readonly REPLACED="$CACHE/replaced"
readonly MANIFEST="$RESOURCES/MANIFEST.sha256"
readonly SCREENSHOTS="screenshots"
readonly PRESERVATION="preservation"
readonly DOCUMENTS="$PRESERVATION/schematics-manuals"
readonly BACKGROUNDS="backgrounds"
readonly SNAPSHOTS="snapshots"
readonly BUILT_PACKS="disks/trident/ivy.dsk300 disks/trident/indigo.dsk300 disks/diablo/tex.dsk44 disks/diablo/mockingbird.dsk44 disks/diablo/straw.dsk44 disks/diablo/beads.dsk44 disks/diablo/shazam.dsk disks/diablo/poplar.dsk44 disks/diablo/telesil.dsk44 disks/diablo/bounce.dsk disks/diablo/wopr.dsk"

readonly ALTO_FILES_URL="https://github.com/hsnaves/alto_files.git"
readonly ALTO_FILES_COMMIT="04de73a891b9ff0d2f9b8d4824d3349e50c86ca5"
readonly CONTRALTO2_URL="https://github.com/jdersch/Contralto2.git"
readonly CONTRALTO2_COMMIT="e3681fbc30d129172b4c306aaee8c4e71ae1a458"
readonly PALO_URL="https://github.com/hsnaves/palo.git"
readonly PALO_COMMIT="5998a08186660786566d16b57f386d90083012d9"

readonly ALTO_FILES="$CACHE/alto_files"
readonly CONTRALTO2="$CACHE/Contralto2"
readonly PALO="$CACHE/palo"
readonly PAR="$CACHE/par"
readonly PAR_DIABLO44="$CACHE/par-diablo44"
readonly PAR_14_SECTORS="$CACHE/par-14-sectors"
readonly PAR_FS="$CACHE/par-fs"
readonly PAR_CREATION_TIME="315532800"
readonly CONVERTED_DISKS="$CACHE/converted-disks"
readonly ASSEMBLED_PACKS="$CACHE/assembled-packs"
readonly REPAIRED_PACKS="$CACHE/repaired-packs"
readonly OS_FILES="$CACHE/os-files"
readonly PACK_FILES="$CACHE/pack-files"
readonly OS_FILE_NAMES="Sys.Boot. Executive.Run. SysFont.Al. Swat. Swatee. SYS.ERRORS. user.cm."
readonly FOURTEEN_SECTOR_DISKS="$CACHE/14-sector-disks"
readonly FOURTEEN_SECTOR_DRIVE0="$FOURTEEN_SECTOR_DISKS/drive0"
readonly FOURTEEN_SECTOR_DRIVE1="$FOURTEEN_SECTOR_DISKS/drive1"
readonly FOURTEEN_SECTOR_FILES="$CACHE/14-sector-files"
readonly UNCOPIED_FILE_NAMES=">SysDir. DiskDescriptor. Sys.Boot. Swat. Swatee."

readonly RECIPES="$ROOT/recoveries/alto"
readonly GITHUB_DISKS="$ROOT/tools/github-disks"
readonly CHM_COPYDISKS="$ROOT/tools/chm-copydisks"
readonly CHM_COPYDISK_PAIRS="$ROOT/tools/chm-copydisk-pairs"
readonly CHM_ORPHAN_PAGES="$ROOT/tools/chm-copydisk-orphan-pages"
readonly CHM_TWO_DRIVE_COPYDISKS="$ROOT/tools/chm-two-drive-copydisks"
readonly SPLIT_TWO_DRIVE_COPYDISK="$ROOT/tools/split-two-drive-copydisk"
readonly CHM_BOOT_FILE_PACKS="$ROOT/tools/chm-boot-file-packs"
readonly CHM_PROGRAM_PACKS="$ROOT/tools/chm-program-packs"
readonly PARC_ARCHIVE_FILES="$ROOT/tools/parc-archive-files"
readonly EXTRACT_FROM_DUMP="$ROOT/tools/extract-from-dump"
readonly LAUREL_MAIL_FILE="$ROOT/tools/laurel-mail-file"
readonly CHM_14_SECTOR_COPYDISKS="$ROOT/tools/chm-14-sector-copydisks"
readonly PACK_REPAIRS="$ROOT/tools/pack-repairs"
readonly REPAIR_PACK_SECTOR="$ROOT/tools/repair-pack-sector"
readonly GYPSY_FILES="$ROOT/tools/gypsy-pack/files"
readonly GYPSY_PACK="$ROOT/tools/gypsy-pack/pack"
readonly MUSIC_SYSTEM_PACK="$CONTRALTO2/Contralto/Disks/music.dsk"
readonly FILES_GYPSY_REPLACES="chrisrock.sv2. emusic.sv2. fbrand3.sv2. feasting.sv2. ftest.sv2."
readonly ANIMATION_PACK="$CONTRALTO2/Contralto/Disks/animation.dsk"
readonly DIABLO_31_BYTES="$((203 * 2 * 12 * 267 * 2))"
readonly RUN_MESA_BYTES="$((33 * 512))"
readonly DOWNLOADS="$CACHE/downloads"
readonly BCPL_PACK="$ALTO_FILES/disks/good/bcpl.dsk"
readonly SOURCES_OS_DISK="$ALTO_FILES/disks/good/os20.16.empty.dsk"
readonly TEX_METRICS="$ROOT/tools/tex-metrics"
readonly SMALLTALK_72_SOURCE="$ROOT/tools/smalltalk-72-source"
readonly PREPARE_PACK_FOR_1975_OS="$ROOT/tools/prepare-pack-for-1975-os"
readonly DOWNLOAD_OPTIONS="-s -S --retry-delay 5"

source "$ROOT/tools/download.sh"

DOWNLOADED=""
NOT_DOWNLOADED=""

log() {
  echo "fetch-resources: $*"
}

log_lines() {
  local line
  while IFS= read -r line; do
    log "$line"
  done
}

sha256_of() {
  digest_of 256 "$1"
}

fetch_repository() {
  local url="$1" commit="$2" directory="$3"
  if [ -d "$directory/.git" ] && [ "$(git -C "$directory" rev-parse HEAD)" = "$commit" ]; then
    git -C "$directory" reset -q --hard
    git -C "$directory" clean -q -f -d -x
    log "$url already at $commit"
    return
  fi
  log "fetching $url at $commit"
  rm -rf "$directory"
  mkdir -p "$directory"
  git -C "$directory" init -q
  git -C "$directory" remote add origin "$url"
  git -C "$directory" fetch -q --depth 1 origin "$commit" || return 1
  git -C "$directory" checkout -q FETCH_HEAD
  note_download "$url"
}

is_mac() {
  [ "$(uname)" = Darwin ]
}

copy() {
  if ! is_mac || ! cp -c "$@" 2> /dev/null; then
    cp "$@"
  fi
}

copy_tree() {
  local source="$1" target="$2"
  mkdir -p "$target"
  copy -R "$source/." "$target/"
}

remove_finder_files() {
  find "$1" -name .DS_Store -delete
}

place_mirrors() {
  copy_tree "$ALTO_FILES/chm" "$RESTRICTED/chm"
  copy_tree "$ALTO_FILES/bitsavers/firmware" "$RESTRICTED/bitsavers/firmware"
  copy_tree "$ALTO_FILES/bitsavers/disk_images" "$RESTRICTED/bitsavers/disk_images"
  copy_tree "$ALTO_FILES/bitsavers/tools" "$RESTRICTED/bitsavers/tools"
  cp "$ALTO_FILES/bitsavers/Alto_Netboot_Files.zip" "$RESTRICTED/bitsavers/Alto_Netboot_Files.zip"
  copy_tree "$ALTO_FILES/microcode" "$RESTRICTED/microcode"
  copy_tree "$CONTRALTO2/ContraltoLib/ROM" "$RESTRICTED/contralto2/ROM"
  copy_tree "$CONTRALTO2/Contralto/Disks" "$RESTRICTED/contralto2/Disks"
  cp "$CONTRALTO2/LICENSE" "$RESTRICTED/contralto2/LICENSE"
  copy_tree "$ALTO_FILES/bitsavers/simulator/salto" "$GPL/salto"
}

place_roms() {
  local unpacked="$CACHE/alto_firmware"
  rm -rf "$unpacked"
  unzip -q "$RESTRICTED/bitsavers/firmware/alto_firmware.zip" -d "$unpacked"
  copy_tree "$unpacked/alto_firmware/Alto_I/Alto_I_firmware" "$RESTRICTED/roms/alto-i"
  copy_tree "$unpacked/alto_firmware/Alto_II" "$RESTRICTED/roms/alto-ii"
}

unpack_compressed_disks() {
  local unpacked="$CACHE/unpacked-disks"
  local images="$RESTRICTED/bitsavers/disk_images"
  rm -rf "$unpacked"
  mkdir -p "$unpacked/bitsavers" "$unpacked/bitsavers-chm" "$unpacked/bitsavers-lcm" "$unpacked/contralto2"
  for compressed in "$images"/*.dsk.Z; do
    uncompress -c "$compressed" > "$unpacked/bitsavers/$(basename "$compressed" .Z)"
  done
  for compressed in "$images"/*.dsk.gz; do
    gunzip -c "$compressed" > "$unpacked/bitsavers/$(basename "$compressed" .gz)"
  done
  for archive in "$images"/chm/*.zip; do
    unzip -q -o -j "$archive" '*.dsk' -d "$unpacked/bitsavers-chm"
  done
  for archive in "$images"/lcm/*.zip; do
    unzip -q -o -j "$archive" '*.dsk' -d "$unpacked/bitsavers-lcm"
  done
  cp "$images"/lcm/*.dsk "$unpacked/bitsavers-lcm/"
  unzip -q -o -j "$CONTRALTO2/Contralto/Disks/spruce-server-t300.zip" -d "$unpacked/contralto2"
}

build_par() {
  fetch_repository "$PALO_URL" "$PALO_COMMIT" "$PALO"
  copy_tree "$PALO/src/fs" "$PAR_FS"
  sed "s/time(&finfo.created);/finfo.created = $PAR_CREATION_TIME;/" "$PALO/src/fs/file.c" > "$PAR_FS/file.c"
  compile_par "$PALO/src/par.c" "$PAR"
  sed 's/dg.num_cylinders = 203;/dg.num_cylinders = 406;/' "$PALO/src/par.c" > "$PAR_DIABLO44.c"
  compile_par "$PAR_DIABLO44.c" "$PAR_DIABLO44"
  sed 's/dg.num_sectors = 12;/dg.num_sectors = 14;/' "$PAR_DIABLO44.c" > "$PAR_14_SECTORS.c"
  compile_par "$PAR_14_SECTORS.c" "$PAR_14_SECTORS"
}

compile_par() {
  local main="$1" binary="$2"
  cc -O2 -I"$PALO/src" -o "$binary" "$main" "$PAR_FS"/*.c "$PALO/src/common/utils.c"
}

convert_copydisks() {
  rm -rf "$CONVERTED_DISKS"
  mkdir -p "$CONVERTED_DISKS"
  convert_single_copydisks
  convert_copydisk_pairs
  convert_two_drive_copydisks
}

convert_single_copydisks() {
  local copydisk name sha256 image
  while read -r copydisk name sha256; do
    image="$CONVERTED_DISKS/$name"
    copy_copydisk "$copydisk" "$image"
    "$PAR" -1 "$image" -ibfs -wfp -rw > "$image.log"
    verify_conversion "$copydisk" "$image" "$sha256" || return 1
  done < "$CHM_COPYDISKS"
}

convert_copydisk_pairs() {
  local copydisk0 name0 sha0 copydisk1 name1 sha1 image0 image1
  while read -r copydisk0 name0 sha0 copydisk1 name1 sha1; do
    image0="$CONVERTED_DISKS/$name0"
    image1="$CONVERTED_DISKS/$name1"
    copy_copydisk "$copydisk0" "$image0"
    copy_copydisk "$copydisk1" "$image1"
    "$PAR" -1 "$image0" -2 "$image1" -ibfs -wfp -rw > "$image0.log"
    verify_conversion "$copydisk0" "$image0" "$sha0" || return 1
    verify_conversion "$copydisk1" "$image1" "$sha1" || return 1
  done < "$CHM_COPYDISK_PAIRS"
}

convert_two_drive_copydisks() {
  local copydisk name0 sha0 name1 sha1 image0 image1
  while read -r copydisk name0 sha0 name1 sha1; do
    image0="$CONVERTED_DISKS/$name0"
    image1="$CONVERTED_DISKS/$name1"
    "$SPLIT_TWO_DRIVE_COPYDISK" "$RESTRICTED/chm/$copydisk" "$image0" "$image1"
    "$PAR_DIABLO44" -1 "$image0" -2 "$image1" -ibfs -wfp -rw > "$image0.log"
    verify_conversion "$copydisk" "$image0" "$sha0" || return 1
    verify_conversion "$copydisk" "$image1" "$sha1" || return 1
  done < "$CHM_TWO_DRIVE_COPYDISKS"
}

assemble_boot_file_packs() {
  local name sha256 os_disk boot_files image
  while read -r name sha256 os_disk boot_files; do
    image="$CONVERTED_DISKS/$name"
    if take_assembled_pack "$image" "$sha256"; then
      continue
    fi
    format_pack_with_os "$ALTO_FILES/$os_disk" "$image"
    insert_pack_files "$PAR_DIABLO44" "$image" $boot_files
    keep_assembled_pack "$name" "$image" "$sha256" || return 1
  done < "$CHM_BOOT_FILE_PACKS"
}

take_assembled_pack() {
  local image="$1" sha256="$2"
  local kept="$ASSEMBLED_PACKS/$sha256"
  [ -e "$kept" ] && has_digest 256 "$sha256" "$kept" && copy "$kept" "$image"
}

keep_assembled_pack() {
  local name="$1" image="$2" sha256="$3"
  verify_conversion "$name" "$image" "$sha256" || return 1
  mkdir -p "$ASSEMBLED_PACKS"
  copy "$image" "$ASSEMBLED_PACKS/$sha256"
}

forget_assembled_packs() {
  rm -rf "$ASSEMBLED_PACKS"
}

format_pack_with_os() {
  local os_disk="$1" image="$2"
  local file
  rm -rf "$OS_FILES"
  mkdir -p "$OS_FILES"
  "$PAR_DIABLO44" -1 "$image" -f -rw > "$image.log"
  for file in $OS_FILE_NAMES; do
    "$PAR" -1 "$os_disk" -e "$file" "$OS_FILES/$file" >> "$image.log"
    "$PAR_DIABLO44" -1 "$image" -i "$OS_FILES/$file" "$file" -rw >> "$image.log"
  done
  "$PAR_DIABLO44" -1 "$image" -b Sys.Boot. -rw >> "$image.log"
}

assemble_program_packs() {
  local name sha256 os_disk files image
  download_parc_archive_files
  download_github_disks
  while read -r name sha256 os_disk files; do
    image="$CONVERTED_DISKS/$name"
    if take_assembled_pack "$image" "$sha256"; then
      continue
    fi
    if ! has_downloaded_files "$os_disk" $files; then
      log "leaving out $name, which lacks a file that could not be downloaded" >&2
      continue
    fi
    cp "$(os_disk_of_program_pack "$os_disk")" "$image"
    change_pack_files "$image" $files
    keep_assembled_pack "$name" "$image" "$sha256" || return 1
  done < "$CHM_PROGRAM_PACKS"
}

os_disk_of_program_pack() {
  local os_disk="$1"
  if [[ "$os_disk" == github/* ]]; then
    echo "$DOWNLOADS/$os_disk"
    return
  fi
  if [[ "$os_disk" == repaired/* ]]; then
    echo "$REPAIRED_PACKS/${os_disk#repaired/}"
    return
  fi
  echo "$ALTO_FILES/$os_disk"
}

change_pack_files() {
  local image="$1"
  local file
  shift
  for file in "$@"; do
    if [[ "$file" == -* ]]; then
      remove_files "$image" "${file#-}."
      continue
    fi
    insert_pack_files "$PAR" "$image" "$file"
  done
}

download_parc_archive_files() {
  local url name sha256
  while read -r url name sha256; do
    download "$url" "$DOWNLOADS/parc-archive/$name" 256 "$sha256" || true
  done < "$PARC_ARCHIVE_FILES"
}

has_downloaded_files() {
  local file source
  for file in "$@"; do
    source="${file%%=*}"
    source="${source#local-links/}"
    if [[ "$source" == parc-archive/* || "$source" == github/* ]] && [ ! -e "$DOWNLOADS/$source" ]; then
      return 1
    fi
  done
}

insert_pack_files() {
  local par="$1" image="$2"
  local file
  shift 2
  for file in "$@"; do
    "$par" -1 "$image" -i "$(pack_file "${file%%=*}" "$image")" "$(pack_file_name "$file")." -rw >> "$image.log"
  done
}

pack_file() {
  local source="$1" image="$2"
  if [[ "$source" == laurel-mail/*+* ]]; then
    laurel_mail_file "${source%%+*}" "$(pack_file "${source#*+}" "$image")"
    return
  fi
  if [[ "$source" == laurel-mail/* ]]; then
    laurel_mail_file "$source"
    return
  fi
  if [[ "$source" == local-links/* ]]; then
    source="$(pack_file "${source#local-links/}" "$image")"
    mkdir -p "$PACK_FILES"
    LC_ALL=C perl -pe 's/\[ivy\]<poppy>//g' "$source" > "$PACK_FILES/$(basename "$source")"
    echo "$PACK_FILES/$(basename "$source")"
    return
  fi
  if [[ "$source" == without-run-mesa/* ]]; then
    source="$(pack_file "${source#without-run-mesa/}" "$image")"
    mkdir -p "$PACK_FILES"
    tail -c +$((RUN_MESA_BYTES + 1)) "$source" > "$PACK_FILES/mesa-image"
    echo "$PACK_FILES/mesa-image"
    return
  fi
  if [[ "$source" == *.dm!*:* ]]; then
    mkdir -p "$PACK_FILES"
    "$EXTRACT_FROM_DUMP" "$RESTRICTED/chm/${source%%:*}" "${source#*:}" "$PACK_FILES/${source#*:}"
    echo "$PACK_FILES/${source#*:}"
    return
  fi
  if [[ "$source" == disks/*.dsk:* ]]; then
    mkdir -p "$PACK_FILES"
    "$PAR" -1 "$ALTO_FILES/${source%%:*}" -e "${source#*:}." "$PACK_FILES/${source#*:}." >> "$image.log"
    echo "$PACK_FILES/${source#*:}."
    return
  fi
  if [[ "$source" == *.dsk:* ]]; then
    mkdir -p "$PACK_FILES"
    "$PAR" -1 "$CONVERTED_DISKS/${source%%:*}" -e "${source#*:}." "$PACK_FILES/${source#*:}." >> "$image.log"
    echo "$PACK_FILES/${source#*:}."
    return
  fi
  if [[ "$source" == *.dsk44+*.dsk44:* ]]; then
    file_on_two_packs "${source%%:*}" "${source#*:}." "$image"
    return
  fi
  if [[ "$source" == *.dsk44:* ]]; then
    mkdir -p "$PACK_FILES"
    "$PAR_DIABLO44" -1 "$CONVERTED_DISKS/${source%%:*}" -e "${source#*:}." "$PACK_FILES/${source#*:}." >> "$image.log"
    echo "$PACK_FILES/${source#*:}."
    return
  fi
  if [[ "$source" == *.zip:* ]]; then
    mkdir -p "$PACK_FILES"
    unzip -p "$RESTRICTED/${source%%:*}" "${source#*:}" > "$PACK_FILES/$(basename "${source#*:}")"
    echo "$PACK_FILES/$(basename "${source#*:}")"
    return
  fi
  if [[ "$source" == parc-archive/* ]]; then
    echo "$DOWNLOADS/$source"
    return
  fi
  if [[ "$source" == tools/*.txt ]]; then
    mkdir -p "$PACK_FILES"
    tr '\n' '\r' < "$ROOT/$source" > "$PACK_FILES/$(basename "$source")"
    echo "$PACK_FILES/$(basename "$source")"
    return
  fi
  if [[ "$source" == tools/* ]]; then
    echo "$ROOT/$source"
    return
  fi
  echo "$RESTRICTED/chm/$source"
}

file_on_two_packs() {
  local packs="$1" name="$2" image="$3"
  mkdir -p "$PACK_FILES"
  "$PAR_DIABLO44" -1 "$CONVERTED_DISKS/${packs%%+*}" -2 "$CONVERTED_DISKS/${packs#*+}" -e "$name" "$PACK_FILES/$name" >> "$image.log"
  echo "$PACK_FILES/$name"
}

laurel_mail_file() {
  local messages="${1#laurel-mail/}"
  local mail_file="$PACK_FILES/$(basename "$messages" .txt).mail"
  shift
  mkdir -p "$PACK_FILES"
  "$LAUREL_MAIL_FILE" "$ROOT/$messages" "$mail_file" "$@"
  echo "$mail_file"
}

pack_file_name() {
  local file="$1"
  local name
  if [[ "$file" == *=* ]]; then
    echo "${file#*=}"
    return
  fi
  name="$(basename "$file")"
  name="${name#*:}"
  echo "${name%!*}"
}

copy_14_sector_copydisks() {
  local name sha256 os_disk copydisk drives image
  while read -r name sha256 os_disk copydisk drives; do
    image="$CONVERTED_DISKS/$name"
    if take_assembled_pack "$image" "$sha256"; then
      continue
    fi
    read_14_sector_copydisk "$copydisk" "$drives"
    format_pack_with_os "$ALTO_FILES/$os_disk" "$image"
    copy_14_sector_files "$image"
    keep_assembled_pack "$name" "$image" "$sha256" || return 1
  done < "$CHM_14_SECTOR_COPYDISKS"
}

read_14_sector_copydisk() {
  local copydisk="$1" drives="$2"
  rm -rf "$FOURTEEN_SECTOR_DISKS"
  mkdir -p "$FOURTEEN_SECTOR_DISKS"
  if [ "$drives" = 2 ]; then
    "$SPLIT_TWO_DRIVE_COPYDISK" "$RESTRICTED/chm/$copydisk" "$FOURTEEN_SECTOR_DRIVE0" "$FOURTEEN_SECTOR_DRIVE1"
  else
    cp "$RESTRICTED/chm/$copydisk" "$FOURTEEN_SECTOR_DRIVE0"
  fi
  par_14_sectors -ibfs -wfp -rw > "$FOURTEEN_SECTOR_DISKS/read.log"
}

par_14_sectors() {
  if [ -e "$FOURTEEN_SECTOR_DRIVE1" ]; then
    "$PAR_14_SECTORS" -1 "$FOURTEEN_SECTOR_DRIVE0" -2 "$FOURTEEN_SECTOR_DRIVE1" "$@"
  else
    "$PAR_14_SECTORS" -1 "$FOURTEEN_SECTOR_DRIVE0" "$@"
  fi
}

copy_14_sector_files() {
  local image="$1"
  local file
  rm -rf "$FOURTEEN_SECTOR_FILES"
  mkdir -p "$FOURTEEN_SECTOR_FILES"
  for file in $(files_to_copy_from_14_sector_disks); do
    par_14_sectors -e "$file" "$FOURTEEN_SECTOR_FILES/$file" >> "$image.log"
    "$PAR_DIABLO44" -1 "$image" -i "$FOURTEEN_SECTOR_FILES/$file" "$file" -rw >> "$image.log"
  done
}

files_to_copy_from_14_sector_disks() {
  par_14_sectors -d '<SysDir.' | awk -v uncopied="$UNCOPIED_FILE_NAMES" '
    BEGIN { split(uncopied, names, " "); for (i in names) skipped[names[i]] = 1 }
    $1 ~ /^[0-9]+$/ && !($6 in skipped) { print $6 }
  '
}

copy_copydisk() {
  local copydisk="$1" image="$2"
  cp "$RESTRICTED/chm/$copydisk" "$image"
  free_orphan_pages "$copydisk" "$image"
}

free_orphan_pages() {
  local copydisk="$1" image="$2"
  local listed offset
  while read -r listed offset; do
    if [ "$listed" = "$copydisk" ]; then
      printf '\377\377\377\377\377\377' | dd of="$image" bs=1 seek="$offset" conv=notrunc 2> /dev/null
    fi
  done < "$CHM_ORPHAN_PAGES"
}

build_pack_once() {
  local program="$1"
  local name sha256
  read -r name sha256 < "$(sources_folder "$program")/pack"
  if ! take_assembled_pack "$CONVERTED_DISKS/$name" "$sha256"; then
    "build_${program}_pack"
  fi
}

build_gypsy_pack() {
  local name sha256 image
  read -r name sha256 < "$GYPSY_PACK"
  if ! download_files_of gypsy; then
    log "leaving out $name, which lacks a file that could not be downloaded" >&2
    return
  fi
  image="$CONVERTED_DISKS/$name"
  cp "$MUSIC_SYSTEM_PACK" "$image"
  : > "$image.log"
  remove_files "$image" $FILES_GYPSY_REPLACES
  insert_gypsy_files "$image"
  "$PREPARE_PACK_FOR_1975_OS" "$image"
  keep_assembled_pack "$name" "$image" "$sha256"
}

remove_files() {
  local image="$1"
  local file
  shift
  for file in "$@"; do
    "$PAR" -1 "$image" -r "$file" -rw >> "$image.log"
  done
}

download_files_of() {
  local program="$1"
  local url name sha256
  local failure=0
  while read -r url name sha256; do
    download "$url" "$(sources_downloads "$program")/$name" 256 "$sha256" || failure=1
  done < "$(sources_folder "$program")/files"
  return "$failure"
}

insert_gypsy_files() {
  local image="$1"
  local url name sha256
  while read -r url name sha256; do
    "$PAR" -1 "$image" -i "$DOWNLOADS/gypsy/$name" "$name" -rw >> "$image.log"
  done < "$GYPSY_FILES"
}

build_pygmalion_pack() {
  build_recipe_pack pygmalion
}

build_poplar_pack() {
  build_recipe_pack poplar programs.txt
}

build_bounce_pack() {
  build_recipe_pack bounce
}

build_blackjack_pack() {
  build_recipe_pack blackjack
}

build_recipe_pack() {
  local program="$1"
  local name sha256 built image
  shift
  read -r name sha256 < "$(sources_folder "$program")/pack"
  built="$(sources_downloads "$program")/$name"
  image="$(sources_image "$program")"
  if [ ! -e "$built" ] || ! has_digest 256 "$sha256" "$built"; then
    if ! follow_recipe "$program" "$built" > "$image.log"; then
      log "leaving out $name, whose recipe did not build it" >&2
      note_not_built "$name"
      return
    fi
    cp "$built" "$image"
    insert_our_files "$program" "$@"
    cp "$image" "$built"
  fi
  cp "$built" "$image"
  verify_conversion "$name" "$image" "$sha256"
}

follow_recipe() {
  local program="$1" pack="$2"
  mkdir -p "$(dirname "$pack")"
  LC_ALL=C "$RECIPES/$program/build-$program-pack.sh" "$pack"
}

build_tex_pack() {
  start_sources_pack tex
  insert_sources tex || return 1
  insert_tex_metrics
  insert_our_files tex demo.tex math.tex compile-tex.cm
  verify_sources_pack tex
}

build_mockingbird_pack() {
  start_sources_pack mockingbird
  insert_sources mockingbird || return 1
  insert_our_files mockingbird compile-mockingbird.cm
  verify_sources_pack mockingbird
}

build_straw_pack() {
  start_sources_pack straw
  insert_sources straw || return 1
  insert_our_files straw AltoBlt.mesa AltoBltImpl.mesa LongFSP.mesa RealConvert.mesa RealConvertImpl.mesa compile-straw.cm
  verify_sources_pack straw
}

build_telesil_pack() {
  start_sources_pack telesil
  insert_sources telesil || return 1
  insert_telesil_pictures
  insert_our_files telesil RectangleDefs.mesa SchedDefs.mesa IdleDefs.mesa OldPupDefs.mesa Rectangles.mesa IdleKeys.mesa OldPup.mesa TeleSil.config compile-telesil.cm
  verify_sources_pack telesil
}

insert_telesil_pictures() {
  local pictures="$(sources_downloads telesil)/Pictures.dm" files="$(sources_files telesil)"
  local name
  for name in Arrows Borders Gates Grid Test TestText WidePict; do
    "$EXTRACT_FROM_DUMP" "$pictures" "$name.telesil" "$files/$name.telesil"
    insert_file "$(sources_image telesil)" "$files/$name.telesil"
  done
}

build_beads_pack() {
  start_sources_pack beads
  insert_sources beads || return 1
  insert_our_files beads compile-beads.cm
  verify_sources_pack beads
}

build_grapevine_packs() {
  if ! download_files_of grapevine; then
    log "leaving out the packs of Grapevine, which lack a file that could not be downloaded" >&2
    return
  fi
  convert_grapevine_server
  empty_grapevine_server
  prepare_first_grapevine_server
  verify_grapevine_packs
}

convert_grapevine_server() {
  local image0="$CONVERTED_DISKS/grapevine-dp0.dsk" image1="$CONVERTED_DISKS/grapevine-dp1.dsk"
  "$SPLIT_TWO_DRIVE_COPYDISK" "$(sources_downloads grapevine)/PrimevalServer.bfs" "$image0" "$image1"
  "$PAR" -1 "$image0" -2 "$image1" -ibfs -wfp -rw > "$image0.log"
}

empty_grapevine_server() {
  local image0="$CONVERTED_DISKS/grapevine-new-dp0.dsk" image1="$CACHE/grapevine-new-dp1"
  local file
  cp "$CONVERTED_DISKS/grapevine-dp0.dsk" "$image0"
  cp "$CONVERTED_DISKS/grapevine-dp1.dsk" "$image1"
  while read -r file; do
    "$PAR" -1 "$image0" -2 "$image1" -r "$file." -rw >> "$image0.log"
  done < "$(sources_folder grapevine)/files-of-a-used-server"
}

prepare_first_grapevine_server() {
  local image0="$CONVERTED_DISKS/grapevine-first-dp0.dsk"
  cp "$CONVERTED_DISKS/grapevine-new-dp0.dsk" "$image0"
  "$PAR" -1 "$image0" -2 "$CACHE/grapevine-new-dp1" -i "$(sources_downloads grapevine)/RegRestart.bcd" RegRestart.bcd. -rw > "$image0.log"
}

verify_grapevine_packs() {
  local name sha256
  while read -r name sha256; do
    verify_conversion "$name" "$CONVERTED_DISKS/$name" "$sha256" || return 1
  done < "$(sources_folder grapevine)/packs"
}

build_shazam_pack() {
  local image="$(sources_image shazam)"
  if ! download_files_of shazam; then
    log "leaving out $(basename "$image"), which lacks a file that could not be downloaded" >&2
    return
  fi
  extract_animation_files shazam
  extract_animation_movie
  correct_animation_files
  start_pack_of_1975 shazam
  verify_sources_pack shazam
}

extract_animation_files() {
  local files="$(sources_files "$1")"
  rm -rf "$files"
  mkdir -p "$files"
  (cd "$files" && "$PAR" -1 "$ANIMATION_PACK" -s > extraction.log 2>&1) || true
}

extract_animation_movie() {
  local files="$(sources_files shazam)"
  "$PAR" -1 "$MUSIC_SYSTEM_PACK" -e basketball.movie. "$files/basketball.movie." >> "$files/extraction.log"
}

correct_animation_files() {
  local files="$(sources_files shazam)" downloads="$(sources_downloads shazam)" folder="$(sources_folder shazam)"
  cp "$files/OVMEM." "$files/VMEM."
  mv "$files/adisp.sr." "$files/adisp.sr.found"
  patch_alto_text "$files/adisp.sr.found" "$downloads/adisp-fix.diff" "$files/adisp.sr."
  definitions_without_editor < "$files/ALLDEFS." > "$files/AALLDEFS."
  cp "$downloads/shazamfix.sm" "$files/shazamfix.sm."
  cp "$folder/shazammenus" "$files/shazammenus."
  tr '\n' '\r' < "$folder/compile-shazam.cm" > "$files/compile-shazam.cm."
}

definitions_without_editor() {
  LC_ALL=C perl -0777 -pe "
    s/to fix vec.*?\\^h60\\.\\^f0\\.'\\r\\n//s;
    s/'[^']*THE SMALLTALK EDITOR.*(?='[^']*\\*{5}Keyboard translation)//s
  "
}

build_simpulafns_pack() {
  extract_animation_files simpulafns
  write_simpulafns_sources
  start_pack_of_1975 simpulafns
  verify_sources_pack simpulafns
}

write_simpulafns_sources() {
  local files="$(sources_files simpulafns)" folder="$(sources_folder simpulafns)"
  patch -s -o "$files/simpulafns.txt" "$folder/simpulafns.txt" "$folder/simpulafns.txt.patch"
  "$SMALLTALK_72_SOURCE" "$files/simpulafns.txt" "$files/simpulafns.st."
  "$SMALLTALK_72_SOURCE" "$folder/manual.txt" "$files/manual.st."
}

build_wopr_pack() {
  local image="$(sources_image wopr)" folder="$(sources_folder wopr)" files="$(sources_files wopr)"
  local url name sha256 file
  if ! download_files_of wopr; then
    log "leaving out $(basename "$image"), which lacks a file that could not be downloaded" >&2
    return
  fi
  cp "$BCPL_PACK" "$image"
  : > "$image.log"
  mkdir -p "$files"
  while read -r url name sha256; do
    "$PAR" -1 "$image" -i "$(sources_downloads wopr)/$name" "$name." -rw >> "$image.log"
  done < "$folder/files"
  while read -r file; do
    name="$(basename "$file")"
    tr '\n' '\r' < "$ROOT/$file" > "$files/$name"
    "$PAR" -1 "$image" -i "$files/$name" "$name." -rw >> "$image.log"
  done < "$folder/our-files"
  verify_sources_pack wopr
}

start_pack_of_1975() {
  local program="$1"
  local image="$(sources_image "$program")"
  local name
  "$PAR" -1 "$image" -f -rw > "$image.log"
  while read -r name; do
    "$PAR" -1 "$image" -i "$(sources_files "$program")/$name." "$name." -rw >> "$image.log"
  done < "$(sources_folder "$program")/pack-files"
  "$PAR" -1 "$image" -b BOOT. -rw >> "$image.log"
  "$PREPARE_PACK_FOR_1975_OS" "$image"
}

insert_tex_metrics() {
  local downloads="$(sources_downloads tex)" files="$(sources_files tex)"
  local metrics source font
  while read -r metrics source font; do
    "$TEX_METRICS" "$downloads/$source" "$files/$metrics" $font
    insert_file "$(sources_image tex)" "$files/$metrics"
  done < "$(sources_folder tex)/metrics"
}

start_sources_pack() {
  local program="$1"
  local image="$(sources_image "$program")" files="$(sources_files "$program")"
  format_pack_with_os "$SOURCES_OS_DISK" "$image"
  rm -rf "$files"
  mkdir -p "$files"
  insert_pack_files "$PAR_DIABLO44" "$image" $(cat "$(sources_folder "$program")/system-files")
}

insert_sources() {
  local program="$1"
  local image="$(sources_image "$program")" folder="$(sources_folder "$program")"
  local downloads="$(sources_downloads "$program")" files="$(sources_files "$program")"
  local url name sha256
  while read -r url name sha256; do
    download "$url" "$downloads/$name" 256 "$sha256" || return 1
    if [ -e "$folder/$name.patch" ]; then
      patch_alto_text "$downloads/$name" "$folder/$name.patch" "$files/$name"
      insert_file "$image" "$files/$name"
    elif [[ "$name" != *.TFM && "$name" != *.fonts && "$name" != *.dm ]]; then
      insert_file "$image" "$downloads/$name"
    fi
  done < "$folder/files"
}

insert_our_files() {
  local program="$1"
  local files="$(sources_files "$program")"
  local name
  shift
  mkdir -p "$files"
  for name in "$@"; do
    tr '\n' '\r' < "$(sources_folder "$program")/$name" > "$files/$name"
    insert_file "$(sources_image "$program")" "$files/$name"
  done
}

verify_sources_pack() {
  local name sha256
  read -r name sha256 < "$(sources_folder "$1")/pack"
  keep_assembled_pack "$name" "$(sources_image "$1")" "$sha256"
}

sources_folder() {
  echo "$ROOT/tools/$1-pack"
}

sources_downloads() {
  echo "$DOWNLOADS/$1"
}

sources_files() {
  echo "$CACHE/$1-files"
}

sources_image() {
  local name sha256
  read -r name sha256 < "$(sources_folder "$1")/pack"
  echo "$CONVERTED_DISKS/$name"
}

patch_alto_text() {
  local original="$1" patch="$2" patched="$3"
  tr '\r' '\n' < "$original" > "$patched.original"
  patch -s -o "$patched.lines" "$patched.original" "$patch"
  tr '\n' '\r' < "$patched.lines" > "$patched"
}

insert_file() {
  "$PAR_DIABLO44" -1 "$1" -i "$2" "$(basename "$2")." -rw >> "$1.log"
}

repair_packs() {
  local pack sha256 sector source words image
  rm -rf "$REPAIRED_PACKS"
  mkdir -p "$REPAIRED_PACKS"
  while read -r pack sha256 sector source words; do
    image="$REPAIRED_PACKS/$(basename "$pack")"
    "$REPAIR_PACK_SECTOR" "$CACHE/unpacked-disks/$pack" "$image" "$sector" "$RESTRICTED/chm/$source" $words
    verify_conversion "$pack" "$image" "$sha256" || return 1
  done < "$PACK_REPAIRS"
}

verify_conversion() {
  local copydisk="$1" image="$2" sha256="$3"
  if [ "$(sha256_of "$image")" != "$sha256" ]; then
    log "$copydisk does not convert to the pinned sha256 $sha256" >&2
    return 1
  fi
}

place_disk() {
  local image="$1" state="$2" origin="$3"
  local digest name target
  digest="$(sha256_of "$image")"
  if grep -q "^$digest " "$CACHE/placed-disks" 2>/dev/null; then
    echo "$digest $state/$(basename "$image") also-from $origin" >> "$CACHE/placed-disks.log"
    return
  fi
  name="$(basename "$image")"
  target="$RESTRICTED/disks/diablo/$state/$name"
  if [ -e "$target" ]; then
    target="$RESTRICTED/disks/diablo/$state/${name%.dsk}-$origin.dsk"
  fi
  mkdir -p "$(dirname "$target")"
  copy "$image" "$target"
  echo "$digest $target" >> "$CACHE/placed-disks"
}

place_disks_from() {
  local directory="$1" state="$2" origin="$3"
  local image
  for image in "$directory"/*.dsk "$directory"/*.dsk44; do
    if [ -e "$image" ]; then
      place_disk "$image" "$state" "$origin"
    fi
  done
}

place_disks() {
  local unpacked="$CACHE/unpacked-disks"
  rm -f "$CACHE/placed-disks" "$CACHE/placed-disks.log"
  place_disks_from "$CONTRALTO2/Contralto/Disks" good contralto2
  place_disks_from "$ALTO_FILES/disks/good" good alto-files
  place_disks_from "$ALTO_FILES/disks/other/good" good alto-files-other
  place_disks_from "$unpacked/bitsavers" good bitsavers
  place_disks_from "$unpacked/bitsavers-chm" good bitsavers-chm
  place_disks_from "$unpacked/bitsavers-lcm" good bitsavers-lcm
  place_github_disks
  place_disks_from "$CONVERTED_DISKS" good chm
  place_blank_disk
  place_disks_from "$ALTO_FILES/disks/fixed" repaired alto-files
  place_disks_from "$ALTO_FILES/disks/other/fixed" repaired alto-files-other
  place_disks_from "$REPAIRED_PACKS" repaired chm
  place_disks_from "$ALTO_FILES/disks/bad" damaged alto-files
  place_disks_from "$ALTO_FILES/disks/other/bad" damaged alto-files-other
  mkdir -p "$RESTRICTED/disks/trident"
  cp "$unpacked/contralto2"/* "$RESTRICTED/disks/trident/"
}

place_blank_disk() {
  head -c "$DIABLO_31_BYTES" /dev/zero > "$RESTRICTED/disks/diablo/good/blank.dsk"
}

note_download() {
  DOWNLOADED="${DOWNLOADED}downloaded $1"$'\n'
}

note_not_downloaded() {
  NOT_DOWNLOADED="${NOT_DOWNLOADED}could not get $1"$'\n'
}

note_not_built() {
  NOT_DOWNLOADED="${NOT_DOWNLOADED}could not build $1 with its recipe"$'\n'
}

download() {
  local url="$1" target="$2" algorithm="$3" digest="$4"
  if [ -f "$target" ]; then
    log "$url already downloaded"
    return
  fi
  log "downloading $url"
  local failure=0
  download_verified "$url" "$target" has_digest "$algorithm" "$digest" || failure=$?
  if [ "$failure" -eq "$COULD_NOT_DOWNLOAD" ]; then
    rm -f "$target.part"
    log "could not download $url" >&2
    note_not_downloaded "$url"
    return 1
  fi
  if [ "$failure" -eq "$DIFFERENT_DOWNLOAD" ]; then
    log "$url does not have the pinned sha$algorithm $digest" >&2
    note_not_downloaded "$url"
    return 1
  fi
  note_download "$url"
}

download_github_disks() {
  local url name sha256
  while read -r url name sha256; do
    download "$url" "$DOWNLOADS/github/$name" 256 "$sha256" || true
  done < "$GITHUB_DISKS"
}

place_github_disks() {
  local url name sha256
  download_github_disks
  while read -r url name sha256; do
    if [ -e "$DOWNLOADS/github/$name" ]; then
      place_disk "$DOWNLOADS/github/$name" good github
    fi
  done < "$GITHUB_DISKS"
}

again_if_finder_writes_meanwhile() {
  "$@" 2>/dev/null || "$@"
}

start_next_resources() {
  rm -rf "$NEXT" "$REPLACED"
  mkdir -p "$RESTRICTED" "$GPL"
}

is_kept() {
  case "$1" in
    "$SCREENSHOTS" | "$PRESERVATION" | "$BACKGROUNDS" | "$SNAPSHOTS") return 0 ;;
    *) return 1 ;;
  esac
}

keep_built_packs() {
  local pack
  for pack in $BUILT_PACKS; do
    if [ -e "$RESOURCES/restricted/$pack" ]; then
      mkdir -p "$RESTRICTED/$(dirname "$pack")"
      ln "$RESOURCES/restricted/$pack" "$RESTRICTED/$pack"
    fi
  done
}

move_documents_to_preservation() {
  local installed="$RESOURCES/restricted"
  if [ -d "$installed/bitsavers/schematics" ] || [ -d "$installed/bitsavers/manuals" ]; then
    move_missing_files "$installed/bitsavers/schematics" "$installed/$DOCUMENTS/bitsavers/pdf/schematics"
    move_missing_files "$installed/bitsavers/manuals" "$installed/$DOCUMENTS/bitsavers/pdf"
    log "moved the schematics and manuals to resources/restricted/$DOCUMENTS"
  fi
}

move_missing_files() {
  local source="$1" target="$2"
  local file
  mkdir -p "$target"
  for file in "$source"/*; do
    if [ -e "$file" ] && [ ! -e "$target/$(basename "$file")" ]; then
      mv "$file" "$target/"
    fi
  done
  rmdir "$source" 2> /dev/null || true
}

install_next_resources() {
  local entry
  mkdir -p "$REPLACED" "$RESOURCES/restricted" "$RESOURCES/gpl"
  for entry in "$RESOURCES/restricted"/*; do
    if [ -e "$entry" ] && ! is_kept "$(basename "$entry")"; then
      mv "$entry" "$REPLACED/"
    fi
  done
  for entry in "$RESTRICTED"/*; do
    if [ -e "$entry" ]; then
      mv "$entry" "$RESOURCES/restricted/"
    fi
  done
  mv "$RESOURCES/gpl" "$REPLACED/"
  mv "$GPL" "$RESOURCES/"
  rm -rf "$NEXT"
  again_if_finder_writes_meanwhile rm -rf "$REPLACED"
}

changed_files() {
  local tree
  mkdir -p "$RESOURCES/restricted" "$RESOURCES/gpl"
  for tree in restricted gpl; do
    (cd "$RESOURCES" && LC_ALL=C diff -r -q -x .DS_Store "$tree" "$NEXT/$tree") || true
  done | sed \
    -e "s|'\([^']*\)'|\1|g" \
    -e "s|^Files \(.*\) and $NEXT/.* differ\$|changed \1|" \
    -e "s|^Only in $NEXT/\(.*\): \(.*\)|new \1/\2|" \
    -e "s|^Only in \(.*\): \(.*\)|removed \1/\2|" \
    -e "/^removed restricted\/$SCREENSHOTS\$/d" \
    -e "/^removed restricted\/$PRESERVATION\$/d" \
    -e "/^removed restricted\/$BACKGROUNDS\$/d" \
    -e "/^removed restricted\/$SNAPSHOTS\$/d"
}

log_news() {
  local changes="$1"
  printf '%s' "${DOWNLOADED:-"downloaded nothing: everything was already in resources/.cache"$'\n'}" | log_lines
  printf '%s\n' "${changes:-changed nothing in resources}" | log_lines
}

write_manifest() {
  if [ -n "$NOT_DOWNLOADED" ]; then
    log "did not write the manifest: it needs every file" >&2
    log_not_downloaded
    return 1
  fi
  (cd "$NEXT" && find restricted gpl -type f -print0 | LC_ALL=C sort -z | xargs -0 shasum -a 256) > "$MANIFEST"
  log "wrote $(wc -l < "$MANIFEST" | tr -d ' ') entries to $MANIFEST"
}

verify_manifest() {
  if [ ! -f "$MANIFEST" ]; then
    log "no manifest to verify against: run with --write-manifest"
    return 1
  fi
  if [ -n "$NOT_DOWNLOADED" ]; then
    keep_installed_files_that_were_not_downloaded
  fi
  (cd "$NEXT" && files_to_verify | shasum -a 256 --quiet -c -)
  log "verified $(files_to_verify | wc -l | tr -d ' ') files"
}

files_to_verify() {
  if [ -z "$NOT_DOWNLOADED" ]; then
    cat "$MANIFEST"
    return
  fi
  local digest path
  while read -r digest path; do
    if [ -e "$NEXT/$path" ]; then
      echo "$digest  $path"
    fi
  done < "$MANIFEST"
}

files_left_out() {
  local digest path
  while read -r digest path; do
    if [ ! -e "$NEXT/$path" ]; then
      echo "$digest  $path"
    fi
  done < "$MANIFEST"
}

keep_installed_files_that_were_not_downloaded() {
  local digest path
  while read -r digest path; do
    if [ -e "$RESOURCES/$path" ] && has_digest 256 "$digest" "$RESOURCES/$path"; then
      mkdir -p "$(dirname "$NEXT/$path")"
      ln "$RESOURCES/$path" "$NEXT/$path"
    fi
  done < <(files_left_out)
}

log_not_downloaded() {
  printf '%s' "$NOT_DOWNLOADED" | log_lines
}

log_left_out() {
  local left_out="$1"
  log_not_downloaded
  if [ -n "$left_out" ]; then
    sed 's/^[^ ]*  /left out /' <<< "$left_out" | log_lines
    log "installed everything else: run ./fetch-resources.sh again to get what is left out"
  fi
}

main() {
  local changes left_out
  mkdir -p "$CACHE"
  if [ "${1:-}" = "--write-manifest" ]; then
    forget_assembled_packs
  fi
  fetch_repository "$ALTO_FILES_URL" "$ALTO_FILES_COMMIT" "$ALTO_FILES"
  fetch_repository "$CONTRALTO2_URL" "$CONTRALTO2_COMMIT" "$CONTRALTO2"
  start_next_resources
  place_mirrors
  place_roms
  unpack_compressed_disks
  build_par
  convert_copydisks
  assemble_boot_file_packs
  repair_packs
  assemble_program_packs
  copy_14_sector_copydisks
  build_pack_once gypsy
  build_pygmalion_pack
  build_poplar_pack
  build_bounce_pack
  build_blackjack_pack
  build_pack_once tex
  build_pack_once mockingbird
  build_pack_once straw
  build_pack_once telesil
  build_pack_once beads
  build_grapevine_packs
  build_pack_once shazam
  build_pack_once simpulafns
  build_pack_once wopr
  place_disks
  remove_finder_files "$RESTRICTED"
  remove_finder_files "$GPL"
  if [ "${1:-}" = "--write-manifest" ]; then
    write_manifest
  else
    verify_manifest
  fi
  left_out="$(files_left_out)"
  keep_built_packs
  move_documents_to_preservation
  changes="$(changed_files)"
  install_next_resources
  log_news "$changes"
  log_left_out "$left_out"
  [ -z "$left_out" ]
}

if [ "${BASH_SOURCE[0]}" = "$0" ]; then
  main "$@"
fi
