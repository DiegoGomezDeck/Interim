#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
RECORDED_DOWNLOADS="${SANDBOX}/downloads"
FAILING_URLS="${SANDBOX}/failing-urls"
UNANSWERED_URLS="${SANDBOX}/unanswered-urls"
DIFFERENT_URLS="${SANDBOX}/different-urls"
INSTALLED="${SANDBOX}/resources/restricted"
RESTRICTED="${SANDBOX}/resources/.cache/next/restricted"
REPLACED="${SANDBOX}/resources/.cache/replaced"
DOWNLOADS="${SANDBOX}/resources/.cache/downloads"
MANIFEST="${SANDBOX}/resources/MANIFEST.sha256"

trap 'rm -rf "${SANDBOX}"' EXIT

installRecordingCurl() {
   mkdir -p "${FAKE_BIN}"
   cat > "${FAKE_BIN}/curl" <<SCRIPT
#!/bin/bash
options=()
while [ "\$#" -gt 1 ]; do
   if [ "\$1" == "-o" ]; then
      target="\$2"
      shift 2
   else
      options+=("\$1")
      shift
   fi
done
url="\$1"
echo "\${url} \${options[*]}" >> "${RECORDED_DOWNLOADS}"
if grep -qxF -- "\${url}" "${FAILING_URLS}" 2>/dev/null; then
   echo "part of \${url}" > "\${target}"
   exit 22
fi
if grep -qxF -- "\${url}" "${UNANSWERED_URLS}" 2>/dev/null; then
   exit 28
fi
if grep -qxF -- "\${url}" "${DIFFERENT_URLS}" 2>/dev/null; then
   echo "a different scan of \${url}" > "\${target}"
   exit 0
fi
echo "document at \${url}" > "\${target}"
SCRIPT
   chmod +x "${FAKE_BIN}/curl"
}

installSandboxedScript() {
   mkdir -p "${SANDBOX}/tools"
   cp "${ROOT}/tools/fetch-resources.sh" "${ROOT}/tools/download.sh" "${SANDBOX}/tools/"
   cp -R "${ROOT}"/tools/*-pack "${SANDBOX}/tools/"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/github-disks" > "${SANDBOX}/tools/github-disks"
   while read -r copydisk name sha256; do
      echo "${copydisk} ${name} $(printf 'copydisk %s\nconverted\n' "${copydisk}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/chm-copydisks" > "${SANDBOX}/tools/chm-copydisks"
   while read -r copydisk0 name0 sha0 copydisk1 name1 sha1; do
      echo "${copydisk0} ${name0} $(printf 'copydisk %s\nconverted\n' "${copydisk0}" | shasum -a 256 | cut -d ' ' -f 1) ${copydisk1} ${name1} $(printf 'copydisk %s\nconverted\n' "${copydisk1}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/chm-copydisk-pairs" > "${SANDBOX}/tools/chm-copydisk-pairs"
   while read -r copydisk name0 sha0 name1 sha1; do
      echo "${copydisk} ${name0} $(printf 'drive 0 of copydisk %s\nconverted\n' "${copydisk}" | shasum -a 256 | cut -d ' ' -f 1) ${name1} $(printf 'drive 1 of copydisk %s\nconverted\n' "${copydisk}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/chm-two-drive-copydisks" > "${SANDBOX}/tools/chm-two-drive-copydisks"
   while read -r name sha256 os_disk boot_files; do
      echo "${name} $(fakeBootFilePack "${os_disk}" ${boot_files} | shasum -a 256 | cut -d ' ' -f 1) ${os_disk} ${boot_files}"
   done < "${ROOT}/tools/chm-boot-file-packs" > "${SANDBOX}/tools/chm-boot-file-packs"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/parc-archive-files" > "${SANDBOX}/tools/parc-archive-files"
   while read -r name sha256 os_disk files; do
      echo "${name} $(fakeProgramPack "${os_disk}" ${files} | shasum -a 256 | cut -d ' ' -f 1) ${os_disk} ${files}"
   done < "${ROOT}/tools/chm-program-packs" > "${SANDBOX}/tools/chm-program-packs"
   cat > "${SANDBOX}/tools/extract-from-dump" <<'SCRIPT'
#!/bin/bash
echo "$2 of $(cat "$1")" > "$3"
SCRIPT
   chmod +x "${SANDBOX}/tools/extract-from-dump"
   cat > "${SANDBOX}/tools/laurel-mail-file" <<'SCRIPT'
#!/bin/bash
(echo "mail file of"; cat "$1" "${@:3}") > "$2"
SCRIPT
   chmod +x "${SANDBOX}/tools/laurel-mail-file"
   while read -r name sha256 os_disk copydisk drives; do
      echo "${name} $(fake14SectorPack "${os_disk}" "${copydisk}" "${drives}" | shasum -a 256 | cut -d ' ' -f 1) ${os_disk} ${copydisk} ${drives}"
   done < "${ROOT}/tools/chm-14-sector-copydisks" > "${SANDBOX}/tools/chm-14-sector-copydisks"
   while read -r pack sha256 repair; do
      echo "${pack} $(fakeRepairedPack "${pack}" ${repair} | shasum -a 256 | cut -d ' ' -f 1) ${repair}"
   done < "${ROOT}/tools/pack-repairs" > "${SANDBOX}/tools/pack-repairs"
   mkdir -p "${SANDBOX}/tools/gypsy-pack"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/gypsy-pack/files" > "${SANDBOX}/tools/gypsy-pack/files"
   echo "gypsy.dsk $(fakeGypsyPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/gypsy-pack/pack"
   cp -R "${ROOT}/tools/tex-pack" "${SANDBOX}/tools/"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/tex-pack/files" > "${SANDBOX}/tools/tex-pack/files"
   echo "tex-sources.dsk44 $(fakeTexPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/tex-pack/pack"
   cp -R "${ROOT}/tools/mockingbird-pack" "${SANDBOX}/tools/"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/mockingbird-pack/files" > "${SANDBOX}/tools/mockingbird-pack/files"
   echo "mockingbird-sources.dsk44 $(fakeMockingbirdPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/mockingbird-pack/pack"
   cp -R "${ROOT}/tools/straw-pack" "${SANDBOX}/tools/"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/straw-pack/files" > "${SANDBOX}/tools/straw-pack/files"
   echo "straw-sources.dsk44 $(fakeStrawPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/straw-pack/pack"
   cp -R "${ROOT}/tools/telesil-pack" "${SANDBOX}/tools/"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/telesil-pack/files" > "${SANDBOX}/tools/telesil-pack/files"
   echo "telesil-sources.dsk44 $(fakeTeleSilPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/telesil-pack/pack"
   cp -R "${ROOT}/tools/beads-pack" "${SANDBOX}/tools/"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/beads-pack/files" > "${SANDBOX}/tools/beads-pack/files"
   echo "beads-sources.dsk44 $(fakeBeadsPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/beads-pack/pack"
   cp -R "${ROOT}/tools/shazam-pack" "${SANDBOX}/tools/"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/shazam-pack/files" > "${SANDBOX}/tools/shazam-pack/files"
   echo "shazam-sources.dsk $(fakeShazamPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/shazam-pack/pack"
   cp -R "${ROOT}/tools/simpulafns-pack" "${SANDBOX}/tools/"
   echo "simpulafns.dsk $(fakeSimpulafnsPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/simpulafns-pack/pack"
   mkdir -p "${SANDBOX}/bcpl"
   cp -R "${ROOT}/bcpl/wopr" "${SANDBOX}/bcpl/"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/wopr-pack/files" > "${SANDBOX}/tools/wopr-pack/files"
   echo "wopr-sources.dsk $(fakeWOPRPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/wopr-pack/pack"
   cat > "${SANDBOX}/tools/smalltalk-72-source" <<'SCRIPT'
#!/bin/bash
echo "Smalltalk-72 of $(cat "$1")" > "$2"
SCRIPT
   chmod +x "${SANDBOX}/tools/smalltalk-72-source"
   while read -r url name sha256; do
      echo "${url} ${name} $(echo "document at ${url}" | shasum -a 256 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/grapevine-pack/files" > "${SANDBOX}/tools/grapevine-pack/files"
   for name in grapevine-dp0.dsk grapevine-dp1.dsk grapevine-new-dp0.dsk grapevine-first-dp0.dsk; do
      echo "${name} $(fakeGrapevinePack "${name}" | shasum -a 256 | cut -d ' ' -f 1)"
   done > "${SANDBOX}/tools/grapevine-pack/packs"
   cat > "${SANDBOX}/tools/tex-metrics" <<'SCRIPT'
#!/bin/bash
echo "metrics of $(cat "$1") as ${*:3}" > "$2"
SCRIPT
   chmod +x "${SANDBOX}/tools/tex-metrics"
   cat > "${SANDBOX}/tools/prepare-pack-for-1975-os" <<'SCRIPT'
#!/bin/bash
echo "prepared for the OS of 1975" >> "$1"
SCRIPT
   chmod +x "${SANDBOX}/tools/prepare-pack-for-1975-os"
   cat > "${SANDBOX}/tools/repair-pack-sector" <<'SCRIPT'
#!/bin/bash
echo "$(cat "$1") with $(cat "$4") at sector $3: ${*:5}" > "$2"
SCRIPT
   chmod +x "${SANDBOX}/tools/repair-pack-sector"
   touch "${SANDBOX}/tools/chm-copydisk-orphan-pages"
   cat > "${SANDBOX}/tools/split-two-drive-copydisk" <<'SCRIPT'
#!/bin/bash
echo "drive 0 of $(cat "$1")" > "$2"
echo "drive 1 of $(cat "$1")" > "$3"
SCRIPT
   chmod +x "${SANDBOX}/tools/split-two-drive-copydisk"
}

fakeGypsyPack() {
   local url name sha256
   echo "the pack of the Music System"
   printf 'converted\n%.0s' 1 2 3 4 5
   while read -r url name sha256; do
      echo "${name} from document at ${url}"
   done < "${ROOT}/tools/gypsy-pack/files"
   echo "prepared for the OS of 1975"
}

fakeTexPack() {
   local metrics source font
   fakeSourcesPack tex
   while read -r metrics source font; do
      echo "${metrics}. from metrics of $(fakeFontsForTex "${source}") as ${font}"
   done < "${ROOT}/tools/tex-pack/metrics"
   fakeOurFiles tex demo.tex math.tex compile-tex.cm
}

fakeMockingbirdPack() {
   fakeSourcesPack mockingbird
   fakeOurFiles mockingbird compile-mockingbird.cm
}

fakeStrawPack() {
   fakeSourcesPack straw
   fakeOurFiles straw AltoBlt.mesa AltoBltImpl.mesa LongFSP.mesa RealConvert.mesa RealConvertImpl.mesa compile-straw.cm
}

fakeTeleSilPack() {
   fakeSourcesPack telesil
   fakeTeleSilPictures
   fakeOurFiles telesil RectangleDefs.mesa SchedDefs.mesa IdleDefs.mesa OldPupDefs.mesa Rectangles.mesa IdleKeys.mesa OldPup.mesa TeleSil.config compile-telesil.cm
}

fakeTeleSilPictures() {
   local dump="$(awk '$2 == "Pictures.dm" { print $1 }' "${ROOT}/tools/telesil-pack/files")"
   local name
   for name in Arrows Borders Gates Grid Test TestText WidePict; do
      echo "${name}.telesil. from ${name}.telesil of document at ${dump}"
   done
}

fakeBeadsPack() {
   fakeSourcesPack beads
   fakeOurFiles beads compile-beads.cm
}

fakeGrapevinePack() {
   local drive=0 url
   if [[ "$1" == *-dp1.dsk ]]; then
      drive=1
   fi
   url="$(grapevineFileURL PrimevalServer.bfs)"
   echo "drive ${drive} of document at ${url}"
   echo converted
   if [[ "$1" == *-new-dp0.dsk || "$1" == *-first-dp0.dsk ]]; then
      sed 's/.*/converted/' "${ROOT}/tools/grapevine-pack/files-of-a-used-server"
   fi
   if [[ "$1" == *-first-dp0.dsk ]]; then
      echo "RegRestart.bcd. from document at $(grapevineFileURL RegRestart.bcd)"
   fi
}

grapevineFileURL() {
   sed -n "s/ $1 .*//p" "${ROOT}/tools/grapevine-pack/files"
}

fakeShazamPack() {
   local altorb="https://raw.githubusercontent.com/sumim/altorb/$(sed -n '1s|.*/altorb/\([^/]*\)/.*|\1|p' "${ROOT}/tools/shazam-pack/files")/setup"
   local name
   echo converted
   while read -r name; do
      case "${name}" in
         adisp.sr) printf 'adisp.sr. from adisp.sr. of animation.dsk with adisp-fix.diff\r\n' ;;
         VMEM) echo "VMEM. from OVMEM. of animation.dsk" ;;
         AALLDEFS) printf "AALLDEFS. from to print.\r\nto show.\r\n'*****Keyboard translation*****\r\n^h60.^f0.'\r\n" ;;
         shazamfix.sm) echo "shazamfix.sm. from document at ${altorb}/shazamfix.sm" ;;
         basketball.movie) echo "basketball.movie. from basketball.movie. of ${SANDBOX}/resources/.cache/Contralto2/Contralto/Disks/music.dsk" ;;
         shazammenus) printf 'shazammenus. from %s\n' "$(LC_ALL=C tr -d '\000' < "${ROOT}/tools/shazam-pack/shazammenus")" ;;
         compile-shazam.cm) fakeOurFiles shazam compile-shazam.cm ;;
         *) echo "${name}. from ${name}. of animation.dsk" ;;
      esac
   done < "${ROOT}/tools/shazam-pack/pack-files"
   echo converted
   echo "prepared for the OS of 1975"
}

fakeWOPRPack() {
   local url name sha256 file
   echo "the pack with BCPL"
   while read -r url name sha256; do
      echo "${name}. from document at ${url}"
   done < "${ROOT}/tools/wopr-pack/files"
   while read -r file; do
      echo "$(basename "${file}"). from $(tr '\n' '\r' < "${ROOT}/${file}")"
   done < "${ROOT}/tools/wopr-pack/our-files"
}

fakeSimpulafnsPack() {
   local folder="${ROOT}/tools/simpulafns-pack" name
   echo converted
   while read -r name; do
      case "${name}" in
         simpulafns.st) echo "simpulafns.st. from Smalltalk-72 of $(cat "${folder}/simpulafns.txt") with simpulafns.txt.patch" ;;
         manual.st) echo "manual.st. from Smalltalk-72 of $(cat "${folder}/manual.txt")" ;;
         *) echo "${name}. from ${name}. of animation.dsk" ;;
      esac
   done < "${folder}/pack-files"
   echo converted
   echo "prepared for the OS of 1975"
}

fakeAllDefinitions() {
   printf "to print.\r\nto fix vec (reread).\r\n'edit a definition^h60.^f0.'\r\nto show.\r\n'THE SMALLTALK EDITOR\r\n^h60.^f0.'\r\nto edit.\r\n'*****Keyboard translation*****\r\n^h60.^f0.'\r\n"
}

fakeSourcesPack() {
   local folder="${ROOT}/tools/$1-pack"
   local url name sha256
   fakeBootFilePack disks/good/os20.16.empty.dsk $(cat "${folder}/system-files")
   while read -r url name sha256; do
      if [ -e "${folder}/${name}.patch" ]; then
         printf '%s. from document at %s with %s\r\n' "${name}" "${url}" "${name}.patch"
      elif [[ "${name}" != *.TFM && "${name}" != *.fonts && "${name}" != *.dm ]]; then
         echo "${name}. from document at ${url}"
      fi
   done < "${folder}/files"
}

fakeOurFiles() {
   local program="$1" name
   shift
   for name in "$@"; do
      echo "${name}. from $(LC_ALL=C tr '\n' '\r' < "${ROOT}/tools/${program}-pack/${name}")"
   done
}

fakeFontsForTex() {
   echo "document at $(grep -F " $1 " "${ROOT}/tools/tex-pack/files" | cut -d ' ' -f 1)"
}

fakeRepairedPack() {
   local pack="$1" sector="$2" source="$3"
   shift 3
   echo "damaged ${pack} with undamaged ${source} at sector ${sector}: $*"
}

fakeBootFilePack() {
   local os_disk="$1" os_file
   shift
   echo converted
   for os_file in Sys.Boot. Executive.Run. SysFont.Al. Swat. Swatee. SYS.ERRORS. user.cm.; do
      echo "${os_file} from ${os_file} of ${SANDBOX}/resources/.cache/alto_files/${os_disk}"
   done
   echo converted
   fakeInsertedFiles "$@"
}

fakeProgramPack() {
   local os_disk="$1" file
   shift
   fakeOSDisk "${os_disk}"
   for file in "$@"; do
      if [[ "${file}" == -* ]]; then
         echo converted
      else
         fakeInsertedFiles "${file}"
      fi
   done
}

fakeOSDisk() {
   if [[ "$1" == github/* ]]; then
      echo "document at $(grep -F " ${1#github/} " "${ROOT}/tools/github-disks" | cut -d ' ' -f 1)"
   elif [[ "$1" == repaired/* ]]; then
      echo "a repaired pack"
   else
      echo "an Alto OS disk"
   fi
}

fakeInsertedFiles() {
   local boot_file name
   for boot_file in "$@"; do
      name="$(basename "${boot_file}")"
      name="${name#*:}"
      name="${name%!*}"
      if [[ "${boot_file}" == *=* ]]; then
         name="${boot_file#*=}"
      fi
      echo "${name}. from $(fakePackFile "${boot_file%%=*}")"
   done
}

fakePackFile() {
   local source="$1" packs
   if [[ "${source}" == laurel-mail/*+* ]]; then
      fakePackFile "${source%%+*}"
      fakePackFile "${source#*+}"
      return
   fi
   if [[ "${source}" == laurel-mail/* ]]; then
      echo "mail file of"
      cat "${SANDBOX}/${source#laurel-mail/}"
      return
   fi
   if [[ "${source}" == *.zip:* ]]; then
      echo "${source#*:} of ${source%%:*}"
      return
   fi
   if [[ "${source}" == *.dm!*:* ]]; then
      echo "${source#*:} of copydisk ${source%%:*}"
      return
   fi
   if [[ "${source}" == *.dsk44+*.dsk44:* ]]; then
      packs="${source%%:*}"
      echo "${source#*:}. of ${SANDBOX}/resources/.cache/converted-disks/${packs%%+*} and ${SANDBOX}/resources/.cache/converted-disks/${packs#*+}"
      return
   fi
   if [[ "${source}" == without-run-mesa/* ]]; then
      return
   fi
   if [[ "${source}" == disks/*.dsk:* ]]; then
      echo "${source#*:}. of ${SANDBOX}/resources/.cache/alto_files/${source%%:*}"
      return
   fi
   if [[ "${source}" == *.dsk:* || "${source}" == *.dsk44:* ]]; then
      echo "${source#*:}. of ${SANDBOX}/resources/.cache/converted-disks/${source%%:*}"
      return
   fi
   if [[ "${source}" == *parc-archive/* ]]; then
      echo "document at $(parcArchiveUrl "${source##*parc-archive/}")"
      return
   fi
   if [[ "${source}" == tools/*.txt ]]; then
      LC_ALL=C tr '\n' '\r' < "${SANDBOX}/${source}"
      echo
      return
   fi
   if [[ "${source}" == tools/* ]]; then
      echo "$(LC_ALL=C tr -d '\0' < "${SANDBOX}/${source}")"
      return
   fi
   echo "copydisk ${source}"
}

parcArchiveUrl() {
   grep -F " $1 " "${ROOT}/tools/parc-archive-files" | cut -d ' ' -f 1
}

fake14SectorPack() {
   local os_disk="$1" copydisk="$2" drives="$3" file
   fakeBootFilePack "${os_disk}"
   for file in Executive.Run. small.boot.; do
      echo "${file} from ${file} of $(fake14SectorDrives "${copydisk}" "${drives}")"
   done
}

fake14SectorDrives() {
   local copydisk="$1" drives="$2"
   if [ "${drives}" == "2" ]; then
      printf 'drive 0 of copydisk %s\nconverted\ndrive 1 of copydisk %s\nconverted' "${copydisk}" "${copydisk}"
   else
      printf 'copydisk %s\nconverted' "${copydisk}"
   fi
}

installFakePar() {
   mkdir -p "${SANDBOX}/resources/.cache"
   cat > "${SANDBOX}/resources/.cache/par" <<SCRIPT
#!/bin/bash
echo "\$*" >> "${SANDBOX}/par-calls"
if [ "\$3" == "-e" ]; then
   echo "\$4 of \$2" > "\$5"
   exit 0
fi
if [ "\$3" == "-i" ]; then
   echo "\$5 from \$(LC_ALL=C tr -d '\\000' < "\$4")" >> "\$2"
   exit 0
fi
if [ "\$3" == "-s" ]; then
   while read -r name; do
      echo "\${name}. of \$(basename "\$2")" > "\${name}."
   done < <(cat "${ROOT}/tools/shazam-pack/pack-files" "${ROOT}/tools/simpulafns-pack/pack-files")
   [ ! -e "${SANDBOX}/ALLDEFS" ] || cp "${SANDBOX}/ALLDEFS" ALLDEFS.
   exit 1
fi
if [ "\$5" == "-e" ]; then
   echo "\$6 of \$2 and \$4" > "\$7"
   exit 0
fi
if [ "\$5" == "-i" ]; then
   echo "\$7 from \$(cat "\$6")" >> "\$2"
   exit 0
fi
echo converted >> "\$2"
if [ "\$3" == "-2" ]; then
   echo converted >> "\$4"
fi
SCRIPT
   chmod +x "${SANDBOX}/resources/.cache/par"
   sed "s|/par-calls|/par-diablo44-calls|" "${SANDBOX}/resources/.cache/par" > "${SANDBOX}/resources/.cache/par-diablo44"
   chmod +x "${SANDBOX}/resources/.cache/par-diablo44"
   cat > "${SANDBOX}/resources/.cache/par-14-sectors" <<SCRIPT
#!/bin/bash
echo "\$*" >> "${SANDBOX}/par-14-sectors-calls"
drives=("\$2")
if [ "\$3" == "-2" ]; then
   drives+=("\$4")
   shift 2
fi
if [ "\$3" == "-d" ]; then
   printf 'loading disk image\nfilesystem checked: 9 free pages\nN      VDA    SN     VER    SIZE         FILENAME\n'
   printf '%s      %s      %s    1      1            %s\n' 1 1 100 '>SysDir.' 2 42 101 DiskDescriptor. 3 46 102 Sys.Boot. 4 303 103 Executive.Run. 5 414 105 Swat. 6 671 106 Swatee. 7 928 107 small.boot.
   exit 0
fi
if [ "\$3" == "-e" ]; then
   echo "\$4 of \$(cat "\${drives[@]}")" > "\$5"
   exit 0
fi
for drive in "\${drives[@]}"; do
   echo converted >> "\${drive}"
done
SCRIPT
   chmod +x "${SANDBOX}/resources/.cache/par-14-sectors"
}

installFakeCopydisks() {
   local copydisk name sha256
   while read -r copydisk name sha256; do
      mkdir -p "$(dirname "${RESTRICTED}/chm/${copydisk}")"
      echo "copydisk ${copydisk}" > "${RESTRICTED}/chm/${copydisk}"
   done < "${SANDBOX}/tools/chm-copydisks"
   while read -r copydisk0 name0 sha0 copydisk1 name1 sha1; do
      mkdir -p "$(dirname "${RESTRICTED}/chm/${copydisk0}")"
      echo "copydisk ${copydisk0}" > "${RESTRICTED}/chm/${copydisk0}"
      echo "copydisk ${copydisk1}" > "${RESTRICTED}/chm/${copydisk1}"
   done < "${SANDBOX}/tools/chm-copydisk-pairs"
   while read -r copydisk name0 sha0 name1 sha1; do
      mkdir -p "$(dirname "${RESTRICTED}/chm/${copydisk}")"
      echo "copydisk ${copydisk}" > "${RESTRICTED}/chm/${copydisk}"
   done < "${SANDBOX}/tools/chm-two-drive-copydisks"
   while read -r name sha256 os_disk boot_files; do
      mkdir -p "$(dirname "${SANDBOX}/resources/.cache/alto_files/${os_disk}")"
      echo "an Alto OS disk" > "${SANDBOX}/resources/.cache/alto_files/${os_disk}"
      for boot_file in ${boot_files}; do
         boot_file="${boot_file%%=*}"
         if [[ "${boot_file}" == *.zip:* ]]; then
            installFakeZipFile "${boot_file}"
            continue
         fi
         mkdir -p "$(dirname "${RESTRICTED}/chm/${boot_file}")"
         echo "copydisk ${boot_file}" > "${RESTRICTED}/chm/${boot_file}"
      done
   done < "${SANDBOX}/tools/chm-boot-file-packs"
   while read -r name sha256 os_disk files; do
      if [[ "${os_disk}" == repaired/* ]]; then
         mkdir -p "${SANDBOX}/resources/.cache/repaired-packs"
         echo "a repaired pack" > "${SANDBOX}/resources/.cache/repaired-packs/${os_disk#repaired/}"
      else
         mkdir -p "$(dirname "${SANDBOX}/resources/.cache/alto_files/${os_disk}")"
         echo "an Alto OS disk" > "${SANDBOX}/resources/.cache/alto_files/${os_disk}"
      fi
      for file in ${files}; do
         if [[ "${file}" == -* ]]; then
            continue
         fi
         file="${file%%[:=]*}"
         mkdir -p "$(dirname "${RESTRICTED}/chm/${file}")"
         echo "copydisk ${file}" > "${RESTRICTED}/chm/${file}"
      done
   done < "${SANDBOX}/tools/chm-program-packs"
   while read -r name sha256 os_disk copydisk drives; do
      mkdir -p "$(dirname "${SANDBOX}/resources/.cache/alto_files/${os_disk}")" "$(dirname "${RESTRICTED}/chm/${copydisk}")"
      echo "an Alto OS disk" > "${SANDBOX}/resources/.cache/alto_files/${os_disk}"
      echo "copydisk ${copydisk}" > "${RESTRICTED}/chm/${copydisk}"
   done < "${SANDBOX}/tools/chm-14-sector-copydisks"
}

installFakeZipFile() {
   local source="$1"
   local zip="${RESTRICTED}/${source%%:*}" files="${SANDBOX}/zip-files"
   rm -rf "${files}"
   mkdir -p "${files}/$(dirname "${source#*:}")" "$(dirname "${zip}")"
   echo "${source#*:} of ${source%%:*}" > "${files}/${source#*:}"
   (cd "${files}" && zip -q "${zip}" "${source#*:}")
}

runConvertCopydisks() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; convert_copydisks' runConvertCopydisks "${SANDBOX}/tools/fetch-resources.sh"
}

runAssembleBootFilePacks() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; forget_assembled_packs; convert_copydisks; assemble_boot_file_packs' runAssembleBootFilePacks "${SANDBOX}/tools/fetch-resources.sh"
}

runAssembleProgramPacks() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; forget_assembled_packs; convert_copydisks; assemble_program_packs' runAssembleProgramPacks "${SANDBOX}/tools/fetch-resources.sh"
}

runPackFile() {
   bash -c 'source "$1"; pack_file "$2" "$3"' runPackFile "${SANDBOX}/tools/fetch-resources.sh" "$1" "${SANDBOX}/a-pack.dsk"
}

runCopy14SectorCopydisks() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; forget_assembled_packs; convert_copydisks; copy_14_sector_copydisks' runCopy14SectorCopydisks "${SANDBOX}/tools/fetch-resources.sh"
}

runAssemblePacks() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; convert_copydisks; assemble_boot_file_packs; assemble_program_packs; copy_14_sector_copydisks' runAssemblePacks "${SANDBOX}/tools/fetch-resources.sh"
}

contentsOfAssembledPacks() {
   cat "${CACHE}/converted-disks/st76-boots.dsk44" "${CACHE}/converted-disks/jam.dsk" "${CACHE}/converted-disks/mesa6.dsk44" 2>&1
}

runBuildGypsyPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_gypsy_pack' runBuildGypsyPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildTexPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_tex_pack' runBuildTexPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildMockingbirdPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_mockingbird_pack' runBuildMockingbirdPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildStrawPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_straw_pack' runBuildStrawPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildTeleSilPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_telesil_pack' runBuildTeleSilPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildGrapevinePacks() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_grapevine_packs' runBuildGrapevinePacks "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildBeadsPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_beads_pack' runBuildBeadsPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildPackOnce() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_pack_once "$2"' runBuildPackOnce "${SANDBOX}/tools/fetch-resources.sh" "$1"
}

runBuildShazamPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_shazam_pack' runBuildShazamPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildSimpulafnsPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS"; build_simpulafns_pack' runBuildSimpulafnsPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildWOPRPack() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CONVERTED_DISKS" "$(dirname "$BCPL_PACK")"; echo "the pack with BCPL" > "$BCPL_PACK"; build_wopr_pack' runBuildWOPRPack "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildRecipePack() {
   rm -f "${SANDBOX}/recipes"
   PATH="${FAKE_BIN}:${PATH}" bash -c '
      source "$1"
      mkdir -p "$CONVERTED_DISKS"
      "build_$2_pack"
      printf "%s" "$NOT_DOWNLOADED"
   ' runBuildRecipePack "${SANDBOX}/tools/fetch-resources.sh" "$1"
}

installRecipe() {
   local recipe="${SANDBOX}/recoveries/alto/$1"
   mkdir -p "${recipe}"
   printf '#!/bin/bash\necho "$0" >> "%s"\n%s\n' "${SANDBOX}/recipes" "$2" > "${recipe}/build-$1-pack.sh"
   chmod +x "${recipe}/build-$1-pack.sh"
}

runRepairPacks() {
   bash -c 'source "$1"; repair_packs' runRepairPacks "${SANDBOX}/tools/fetch-resources.sh"
}

runBuildPar() {
   PATH="${FAKE_BIN}:${PATH}" bash -c '
      source "$1"
      readonly RECORDS="$2"
      fetch_repository() { echo "$*" >> "$RECORDS/fetched-repositories"; }
      build_par
   ' runBuildPar "${SANDBOX}/tools/fetch-resources.sh" "${SANDBOX}"
}

installRecordingCompiler() {
   cat > "${FAKE_BIN}/cc" <<SCRIPT
#!/bin/bash
echo "\$*" >> "${SANDBOX}/compilations"
SCRIPT
   chmod +x "${FAKE_BIN}/cc"
}

runPlaceDisksWithoutMirrors() {
   rm -f "${RECORDED_DOWNLOADS}"
   PATH="${FAKE_BIN}:${PATH}" bash -c '
      source "$1"
      readonly RECORDS="$2"
      place_disks_from() { echo "$*" >> "$RECORDS/placed-from"; }
      mkdir -p "$CACHE/unpacked-disks/contralto2"
      place_disks
   ' runPlaceDisksWithoutMirrors "${SANDBOX}/tools/fetch-resources.sh" "${SANDBOX}"
}

runPlaceDisksFrom() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CACHE"; place_disks_from "$2" good chm' runPlaceDisksFrom "${SANDBOX}/tools/fetch-resources.sh" "$1"
}

runPlaceGitHubDisks() {
   rm -f "${RECORDED_DOWNLOADS}"
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; mkdir -p "$CACHE"; place_github_disks' runPlaceGitHubDisks "${SANDBOX}/tools/fetch-resources.sh"
}

runPlaceMirrors() {
   bash -c 'source "$1"; place_mirrors' runPlaceMirrors "${SANDBOX}/tools/fetch-resources.sh"
}

installSystemThatClones() {
   mkdir -p "${SANDBOX}/clone-bin"
   printf '#!/bin/bash\necho "%s"\n' "$1" > "${SANDBOX}/clone-bin/uname"
   cat > "${SANDBOX}/clone-bin/cp" <<SCRIPT
#!/bin/bash
if [ "\$1" == "-c" ]; then
   shift
   [ ! -e "${SANDBOX}/cannot-clone" ] || exit 1
   echo "\$*" >> "${SANDBOX}/clones"
fi
/bin/cp "\$@"
SCRIPT
   chmod +x "${SANDBOX}/clone-bin/uname" "${SANDBOX}/clone-bin/cp"
}

runCopyTree() {
   rm -rf "${SANDBOX}/clones" "${SANDBOX}/copied-tree"
   PATH="${SANDBOX}/clone-bin:${PATH}" bash -c 'source "$1"; copy_tree "$2" "$3"' runCopyTree "${SANDBOX}/tools/fetch-resources.sh" "${SANDBOX}/tree-to-copy" "${SANDBOX}/copied-tree"
}

installFakeMirrors() {
   local alto_files="${SANDBOX}/resources/.cache/alto_files" contralto2="${SANDBOX}/resources/.cache/Contralto2"
   mkdir -p "${alto_files}/chm" "${alto_files}/microcode" "${alto_files}/bitsavers/simulator/salto" \
      "${alto_files}/bitsavers/firmware" "${alto_files}/bitsavers/disk_images" "${alto_files}/bitsavers/tools" \
      "${contralto2}/ContraltoLib/ROM" "${contralto2}/Contralto/Disks"
   echo "the Ethernet boot files of 11 games" > "${alto_files}/bitsavers/Alto_Netboot_Files.zip"
   touch "${contralto2}/LICENSE"
}

runWriteManifest() {
   bash -c 'source "$1"; write_manifest' runWriteManifest "${SANDBOX}/tools/fetch-resources.sh"
}

installFinderWritingWhileRemoving() {
   mkdir -p "${SANDBOX}/finder-bin"
   cat > "${SANDBOX}/finder-bin/rm" <<SCRIPT
#!/bin/bash
/bin/rm "\$@"
for path in "\$@"; do
   if [ "\${path}" == "${REPLACED}" ] && [ ! -e "${SANDBOX}/finder-wrote" ]; then
      touch "${SANDBOX}/finder-wrote"
      mkdir -p "\${path}"
      touch "\${path}/.DS_Store"
      echo "rm: \${path}: Directory not empty" >&2
      exit 1
   fi
done
SCRIPT
   chmod +x "${SANDBOX}/finder-bin/rm"
}

runInstallNextResourcesWhileFinderWrites() {
   PATH="${SANDBOX}/finder-bin:${PATH}" bash -c 'set -euo pipefail; source "$1"; install_next_resources' runInstallNextResourcesWhileFinderWrites "${SANDBOX}/tools/fetch-resources.sh"
}

installDiffQuotingNamesWithSpaces() {
   cat > "${FAKE_BIN}/diff" <<'SCRIPT'
#!/bin/bash
/usr/bin/diff "$@" | sed -E "s|: ([^']* [^']*)\$|: '\1'|"
SCRIPT
   chmod +x "${FAKE_BIN}/diff"
}

runMainWithoutMirrors() {
   rm -f "${RECORDED_DOWNLOADS}"
   PATH="${FAKE_BIN}:${PATH}" bash -c '
      source "$1"
      shift
      fetch_repository() { :; }
      place_mirrors() { mkdir -p "$GPL"; }
      place_roms() { :; }
      unpack_compressed_disks() { :; }
      place_disks() {
         cat "$ROOT/resources/restricted/disks/xmst76.dsk44" > "$ROOT/disk-while-fetching" 2>&1 || true
         mkdir -p "$RESTRICTED/disks"
         cp "$ROOT"/disks-of-this-fetch/* "$RESTRICTED/disks/" 2>/dev/null || true
         rm -f "$CACHE/placed-disks"
         place_github_disks
      }
      build_par() { :; }
      convert_copydisks() { :; }
      assemble_boot_file_packs() { :; }
      assemble_program_packs() { echo assemble_program_packs >> "$ROOT/pack-steps"; }
      copy_14_sector_copydisks() { :; }
      build_pygmalion_pack() { :; }
      build_poplar_pack() { :; }
      build_bounce_pack() { :; }
      build_blackjack_pack() { :; }
      build_grapevine_packs() { :; }
      build_pack_once() { echo "$1" >> "$ROOT/packs-built-once"; }
      repair_packs() { echo repair_packs >> "$ROOT/pack-steps"; }
      main "$@"
   ' runMainWithoutMirrors "${SANDBOX}/tools/fetch-resources.sh" "$@"
}

runFetchRepository() {
   bash -c 'source "$1"; fetch_repository "$2" "$3" "$4"' runFetchRepository "${SANDBOX}/tools/fetch-resources.sh" "$@"
}

installPinnedRepository() {
   local repository="$1"
   git init -q "${repository}"
   echo "the pinned source" > "${repository}/CPU.cs"
   git -C "${repository}" add CPU.cs
   git -C "${repository}" -c user.name=pinned -c user.email=pinned@example.com commit -q -m pinned
   git -C "${repository}" rev-parse HEAD
}

SHA256="[0-9a-f]{64}"

assertEachRow() {
   assertEquals "" "$(grep -n -v -x -E "$2" "${ROOT}/tools/$1" 2>&1)" "$3"
}

assertNoRepeated() {
   assertEquals "" "$(cut -d ' ' -f "$2" "${ROOT}/tools/$1" | LC_ALL=C sort | uniq -d)" "$3"
}

downloadedUrls() {
   cut -d ' ' -f 1 "${RECORDED_DOWNLOADS}" 2>/dev/null | LC_ALL=C sort
}

installRecordingCurl
installSandboxedScript

GITHUB_DISKS="$(cat "${ROOT}/tools/github-disks")"
GITHUB_DISK_URLS="$(cut -d ' ' -f 1 <<< "${GITHUB_DISKS}" | LC_ALL=C sort)"
XMST76_URL="$(grep -F " xmst76.dsk44 " <<< "${GITHUB_DISKS}" | cut -d ' ' -f 1)"
SPRUCE_URL="$(grep -F " spruce-server.dsk " <<< "${GITHUB_DISKS}" | cut -d ' ' -f 1)"
SPRUCE="disks/diablo/good/spruce-server.dsk"

assertEachRow "github-disks" "https://raw\.githubusercontent\.com/[^/ ]+/[^/ ]+/[0-9a-f]{40}/[^ ]+ [^ /]+\.dsk(44)? ${SHA256}" \
   "tools/github-disks pins each disk deleted from a GitHub repository to a commit and a sha256"
assertNoRepeated "github-disks" 2 "tools/github-disks names nothing twice"

runPlaceGitHubDisks > /dev/null 2>&1 || true
assertEquals "${GITHUB_DISK_URLS}" "$(downloadedUrls)" "place_github_disks downloads the pinned disks from GitHub"
assertContains "$(cat "${RECORDED_DOWNLOADS}")" "${XMST76_URL} -f -L --retry 3 --connect-timeout 20 --speed-time 60 -s -S --retry-delay 5" "place_github_disks fails on HTTP errors, follows redirects, retries, and does not wait forever for a site that does not answer or stops sending"
while read -r url name sha256; do
   assertEquals "document at ${url}" "$(cat "${RESTRICTED}/disks/diablo/good/${name}" 2>&1)" "place_github_disks places ${name} with the good Diablo disks"
done <<< "${GITHUB_DISKS}"

rm -rf "${RESTRICTED}" "${SANDBOX}/resources/.cache/placed-disks"
runPlaceGitHubDisks > /dev/null 2>&1 || true
assertEquals "" "$(downloadedUrls)" "place_github_disks does not download again the disks it already downloaded"
assertEquals "document at ${SPRUCE_URL}" "$(cat "${RESTRICTED}/${SPRUCE}" 2>&1)" "place_github_disks places the disks it already downloaded"

rm -rf "${RESTRICTED}" "${SANDBOX}/resources/.cache/placed-disks"
echo "${XMST76_URL}" > "${FAILING_URLS}"
rm -f "${DOWNLOADS}/github/xmst76.dsk44"
STATUS=0
OUTPUT="$(runPlaceGitHubDisks 2>&1)" || STATUS=$?
assertEquals "0" "${STATUS}" "place_github_disks goes on when a download fails"
assertEquals "document at ${SPRUCE_URL}" "$(cat "${RESTRICTED}/${SPRUCE}" 2>&1)" "place_github_disks places the disks after one it could not download"
assertContains "${OUTPUT}" "fetch-resources: could not download ${XMST76_URL}" "place_github_disks names the URL it could not download"
assertMissing "${DOWNLOADS}/github/xmst76.dsk44" "place_github_disks keeps no part of a failed download, so the next run downloads it again"
rm -f "${FAILING_URLS}"

echo "${XMST76_URL}" > "${UNANSWERED_URLS}"
rm -rf "${RESTRICTED}" "${DOWNLOADS}/github" "${SANDBOX}/resources/.cache/placed-disks"
OUTPUT="$(runPlaceGitHubDisks 2>&1)" || true
assertEquals "${XMST76_URL}" "$(downloadedUrls)" "place_github_disks asks a site that does not answer only once"
assertContains "${OUTPUT}" "fetch-resources: could not download ${SPRUCE_URL}" "place_github_disks names each disk it does not ask for, as its site does not answer"
rm -f "${UNANSWERED_URLS}"

rm -rf "${RESTRICTED}"
runPlaceDisksWithoutMirrors > /dev/null 2>&1 || true
assertEquals "document at ${XMST76_URL}" "$(cat "${RESTRICTED}/disks/diablo/good/xmst76.dsk44" 2>&1)" "place_disks places the GitHub disks"

assertEquals "$((203 * 2 * 12 * 267 * 2)) bytes, 0 of them written" \
   "$(wc -c < "${RESTRICTED}/disks/diablo/good/blank.dsk" | tr -d ' ') bytes, $(tr -d '\0' < "${RESTRICTED}/disks/diablo/good/blank.dsk" 2>&1 | wc -c | tr -d ' ') of them written" \
   "place_disks places a blank Diablo 31 pack, every word of every sector 0"

mkdir -p "${SANDBOX}/disks-to-place"
echo "a Diablo 44 disk" > "${SANDBOX}/disks-to-place/Mesa5-DP0.dsk44"
runPlaceDisksFrom "${SANDBOX}/disks-to-place" > /dev/null 2>&1 || true
assertEquals "a Diablo 44 disk" "$(cat "${RESTRICTED}/disks/diablo/good/Mesa5-DP0.dsk44" 2>&1)" "place_disks_from places the Diablo 44 disks of a directory too"

mkdir -p "${SANDBOX}/diablo-31-disks"
echo "a Diablo 31 disk" > "${SANDBOX}/diablo-31-disks/only.dsk"
assertEquals "continues" "$(set -e; runPlaceDisksFrom "${SANDBOX}/diablo-31-disks" > /dev/null 2>&1; echo continues)" "place_disks_from lets the script continue after a directory with no Diablo 44 disks"
assertEquals "a Diablo 31 disk" "$(cat "${RESTRICTED}/disks/diablo/good/only.dsk" 2>&1)" "place_disks_from places the disks of a directory with no Diablo 44 disks"

CACHE="${SANDBOX}/resources/.cache"
assertContains "$(cat "${SANDBOX}/placed-from" 2>&1)" "${CACHE}/converted-disks good chm" "place_disks places the disks converted from CHM copydisks with the good Diablo disks"

assertContains "$(cat "${SANDBOX}/placed-from" 2>&1)" "${CACHE}/repaired-packs repaired chm" "place_disks places the packs repaired with files of the CHM archive with the repaired Diablo disks"

assertEachRow "pack-repairs" "[^ /]+/[^ /]+\.dsk ${SHA256} [0-9]+ [^ ]+![0-9]+ [0-9]+ [0-9]+( [0-7]+=[0-7]+)*" \
   "tools/pack-repairs pins each repaired pack to a sha256 and says the damaged sector, the CHM file that has its words, the first one, how many, and the static addresses that moved"
assertNoRepeated "pack-repairs" 1 "tools/pack-repairs names no pack twice"

while read -r pack sha256 sector source rest; do
   mkdir -p "$(dirname "${CACHE}/unpacked-disks/${pack}")" "$(dirname "${RESTRICTED}/chm/${source}")"
   echo "damaged ${pack}" > "${CACHE}/unpacked-disks/${pack}"
   echo "undamaged ${source}" > "${RESTRICTED}/chm/${source}"
done < "${ROOT}/tools/pack-repairs"
runRepairPacks > /dev/null 2>&1 || true
while read -r pack sha256 repair; do
   assertEquals "$(fakeRepairedPack "${pack}" ${repair})" "$(cat "${CACHE}/repaired-packs/$(basename "${pack}")" 2>&1)" "repair_packs repairs ${pack}"
done < "${ROOT}/tools/pack-repairs"

echo "undamaged by another repair" > "${RESTRICTED}/chm/_cd8_/alto/executive.run!12"
STATUS=0
OUTPUT="$(runRepairPacks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "repair_packs fails when a repaired pack does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: bitsavers/stancsl.dsk does not convert to the pinned sha256 $(cut -d ' ' -f 2 "${SANDBOX}/tools/pack-repairs")" "repair_packs names the pack that does not have its pinned sha256"

assertEachRow "chm-copydisks" "[^ ]+![0-9]+ [^ /]+\.dsk ${SHA256}" \
   "tools/chm-copydisks pins each Diablo disk converted from a version of a CHM copydisk to a sha256"
assertNoRepeated "chm-copydisks" 2 "tools/chm-copydisks names nothing twice"

installRecordingCompiler
rm -f "${SANDBOX}/fetched-repositories" "${SANDBOX}/compilations"
PALO="${CACHE}/palo/src"
mkdir -p "${PALO}/fs"
printf '    dg.num_disks = 1;\n    dg.num_cylinders = 203;\n    dg.num_heads = 2;\n    dg.num_sectors = 12;\n' > "${PALO}/par.c"
printf '    increment_serial_number(fs);\n    time(&finfo.created);\n    finfo.written = finfo.created;\n' > "${PALO}/fs/file.c"
printf 'int fs_format(void);\n' > "${PALO}/fs/disk.c"
runBuildPar > /dev/null 2>&1 || true
assertEquals "https://github.com/hsnaves/palo.git 5998a08186660786566d16b57f386d90083012d9 ${CACHE}/palo" "$(cat "${SANDBOX}/fetched-repositories" 2>&1)" "build_par fetches palo at a pinned commit"
assertEquals "-O2 -I${PALO} -o ${CACHE}/par ${PALO}/par.c ${CACHE}/par-fs/disk.c ${CACHE}/par-fs/file.c ${PALO}/common/utils.c
-O2 -I${PALO} -o ${CACHE}/par-diablo44 ${CACHE}/par-diablo44.c ${CACHE}/par-fs/disk.c ${CACHE}/par-fs/file.c ${PALO}/common/utils.c
-O2 -I${PALO} -o ${CACHE}/par-14-sectors ${CACHE}/par-14-sectors.c ${CACHE}/par-fs/disk.c ${CACHE}/par-fs/file.c ${PALO}/common/utils.c" "$(cat "${SANDBOX}/compilations" 2>&1)" "build_par compiles par from palo, a par for the Diablo 44 and a par for the 14-sector packs from copies of its main, all from a copy of its file system"
assertEquals "int fs_format(void);" "$(cat "${CACHE}/par-fs/disk.c" 2>&1)" "build_par copies the file system of palo"
assertEquals "    increment_serial_number(fs);
    finfo.created = 315532800;
    finfo.written = finfo.created;" "$(cat "${CACHE}/par-fs/file.c" 2>&1)" "build_par copies the file system of palo with a fixed creation time, 1 January 1980, for the files that par inserts, so that a pack that par builds always has the same sha256"
assertEquals "    dg.num_disks = 1;
    dg.num_cylinders = 406;
    dg.num_heads = 2;
    dg.num_sectors = 12;" "$(cat "${CACHE}/par-diablo44.c" 2>&1)" "build_par copies the main of par for the Diablo 44 with its 406 cylinders instead of the 203 of the Diablo 31"
assertEquals "    dg.num_disks = 1;
    dg.num_cylinders = 406;
    dg.num_heads = 2;
    dg.num_sectors = 14;" "$(cat "${CACHE}/par-14-sectors.c" 2>&1)" "build_par copies the main of par for the Diablo 44 into a par for the 14-sector packs, with 14 sectors instead of the 12 of the Alto"

installFakePar
installFakeCopydisks
rm -f "${SANDBOX}/par-calls"
runConvertCopydisks > /dev/null 2>&1 || true
assertEquals "copydisk Indigo/BasicDisks/BcplProg.BFS!13
converted" "$(cat "${CACHE}/converted-disks/BcplProg.dsk" 2>&1)" "convert_copydisks converts each pinned CHM copydisk with par"
assertContains "$(cat "${SANDBOX}/par-calls" 2>&1)" "-1 ${CACHE}/converted-disks/OneDiskLily.dsk -ibfs -wfp -rw" "convert_copydisks asks par to read a copydisk into a Diablo 31 disk, wipe its free pages and write it"

assertEachRow "chm-copydisk-pairs" "[^ ]+![0-9]+ [^ /]+\.dsk ${SHA256} [^ ]+![0-9]+ [^ /]+\.dsk ${SHA256}" \
   "tools/chm-copydisk-pairs pins the two Diablo disks converted from a pair of CHM copydisks to a sha256 each"
assertNoRepeated "chm-copydisk-pairs" 2,5 "tools/chm-copydisk-pairs names nothing twice"
assertContains "$(cat "${SANDBOX}/par-calls" 2>&1)" "-1 ${CACHE}/converted-disks/Johnsson-3KRamTest-DP0.dsk -2 ${CACHE}/converted-disks/Johnsson-3KRamTest-DP1.dsk -ibfs -wfp -rw" "convert_copydisks asks par to read a pair of copydisks into the Diablo disks of drives 0 and 1 together, wipe their free pages and write them"
assertEquals "copydisk Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1
converted" "$(cat "${CACHE}/converted-disks/Johnsson-3KRamTest-DP1.dsk" 2>&1)" "convert_copydisks converts the copydisk of drive 1 of a pair"

echo "a different copydisk" > "${RESTRICTED}/chm/Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1"
STATUS=0
OUTPUT="$(runConvertCopydisks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "convert_copydisks fails when the converted disk of drive 1 of a pair does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 does not convert to the pinned sha256 $(cut -d ' ' -f 6 "${SANDBOX}/tools/chm-copydisk-pairs")" "convert_copydisks names the copydisk of a pair that does not convert to its pinned sha256"
installFakeCopydisks

assertEachRow "chm-two-drive-copydisks" "[^ ]+![0-9]+ [^ /]+\.dsk44 ${SHA256} [^ /]+\.dsk44 ${SHA256}" \
   "tools/chm-two-drive-copydisks pins the two Diablo 44 disks converted from a CHM copydisk of two drives to a sha256 each"
assertNoRepeated "chm-two-drive-copydisks" 2,4 "tools/chm-two-drive-copydisks names nothing twice"
rm -f "${SANDBOX}/par-diablo44-calls"
runConvertCopydisks > /dev/null 2>&1 || true
assertEquals "-1 ${CACHE}/converted-disks/Mesa5-DP0.dsk44 -2 ${CACHE}/converted-disks/Mesa5-DP1.dsk44 -ibfs -wfp -rw" "$(cat "${SANDBOX}/par-diablo44-calls" 2>&1)" "convert_copydisks splits a copydisk of two drives and asks the par for the Diablo 44 to read the halves into the disks of drives 0 and 1 together, wipe their free pages and write them"
assertEquals "drive 0 of copydisk Indigo/BasicDisks/Mesa5.bfs!1
converted" "$(cat "${CACHE}/converted-disks/Mesa5-DP0.dsk44" 2>&1)" "convert_copydisks converts the drive 0 half of a copydisk of two drives"
assertEquals "drive 1 of copydisk Indigo/BasicDisks/Mesa5.bfs!1
converted" "$(cat "${CACHE}/converted-disks/Mesa5-DP1.dsk44" 2>&1)" "convert_copydisks converts the drive 1 half of a copydisk of two drives"

echo "a different copydisk" > "${RESTRICTED}/chm/Indigo/BasicDisks/Mesa5.bfs!1"
STATUS=0
OUTPUT="$(runConvertCopydisks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "convert_copydisks fails when a disk converted from a copydisk of two drives does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: Indigo/BasicDisks/Mesa5.bfs!1 does not convert to the pinned sha256 $(cut -d ' ' -f 3 "${SANDBOX}/tools/chm-two-drive-copydisks")" "convert_copydisks names the copydisk of two drives that does not convert to its pinned sha256"
installFakeCopydisks

echo "a different copydisk" > "${RESTRICTED}/chm/Indigo/BasicDisks/NonProg.BFS!16"
STATUS=0
OUTPUT="$(runConvertCopydisks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "convert_copydisks fails when a converted disk does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: Indigo/BasicDisks/NonProg.BFS!16 does not convert to the pinned sha256 $(grep -F " NonProg-BFS.dsk " "${SANDBOX}/tools/chm-copydisks" | cut -d ' ' -f 3)" "convert_copydisks names the copydisk that does not convert to its pinned sha256"

assertEachRow "chm-copydisk-orphan-pages" "[^ ]+![0-9]+ [0-9]+" \
   "tools/chm-copydisk-orphan-pages gives each orphan page as a CHM copydisk and the offset of the label"
assertNoRepeated "chm-copydisk-orphan-pages" 1,2 "tools/chm-copydisk-orphan-pages names nothing twice"

installFakeCopydisks
echo "Indigo/BasicDisks/BcplProg.BFS!13 9" > "${SANDBOX}/tools/chm-copydisk-orphan-pages"
runConvertCopydisks > /dev/null 2>&1 || true
{ printf 'copydisk \377\377\377\377\377\377'; printf 'Indigo/BasicDisks/BcplProg.BFS!13\nconverted\n' | tail -c +7; } > "${SANDBOX}/freed-copydisk"
assertEquals "" "$(cmp "${CACHE}/converted-disks/BcplProg.dsk" "${SANDBOX}/freed-copydisk" 2>&1)" "convert_copydisks frees the orphan pages of a copydisk before par converts it: it sets the version and the serial number of their labels to all ones, as a free page has"

installFakeCopydisks
echo "Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 9" > "${SANDBOX}/tools/chm-copydisk-orphan-pages"
runConvertCopydisks > /dev/null 2>&1 || true
{ printf 'copydisk \377\377\377\377\377\377'; printf 'Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1\nconverted\n' | tail -c +7; } > "${SANDBOX}/freed-copydisk"
assertEquals "" "$(cmp "${CACHE}/converted-disks/Johnsson-3KRamTest-DP1.dsk" "${SANDBOX}/freed-copydisk" 2>&1)" "convert_copydisks frees the orphan pages of the copydisks of a pair too"
: > "${SANDBOX}/tools/chm-copydisk-orphan-pages"

assertEachRow "chm-boot-file-packs" "[^ /]+\.dsk44 ${SHA256} disks/[^ ]+\.dsk( [^ ]+)+" \
   "tools/chm-boot-file-packs pins each Diablo 44 pack built from an OS disk and boot files to a sha256"
assertNoRepeated "chm-boot-file-packs" 1 "tools/chm-boot-file-packs names nothing twice"
assertEquals "$(grep '^gateway.dsk44 ' "${ROOT}/tools/chm-boot-file-packs" | cut -d ' ' -f 3- | sed 's|tools/gateway-pack/NewGateway.txt|tools/gateway-pack/display-off/NewGateway.txt|')" \
   "$(grep '^gateway-display-off.dsk44 ' "${ROOT}/tools/chm-boot-file-packs" | cut -d ' ' -f 3-)" \
   "gateway-display-off.dsk44 is gateway.dsk44 with the parameter file of display-off"
assertEquals "$(sed 's/^TURN OFF DISPLAY: FALSE$/TURN OFF DISPLAY: TRUE/' "${ROOT}/tools/gateway-pack/NewGateway.txt")" \
   "$(cat "${ROOT}/tools/gateway-pack/display-off/NewGateway.txt" 2>&1)" \
   "the parameter file of display-off is that of gateway.dsk44 with TURN OFF DISPLAY: TRUE, as in Xerox's own NewGateway.txt"
assertEquals "$(grep '^gateway-display-off.dsk44 ' "${ROOT}/tools/chm-boot-file-packs" | cut -d ' ' -f 3- | sed 's|tools/gateway-pack/Pup-Network.directory|tools/gateway-pack/indigo/Pup-Network.directory|')" \
   "$(grep '^gateway-indigo.dsk44 ' "${ROOT}/tools/chm-boot-file-packs" | cut -d ' ' -f 3-)" \
   "gateway-indigo.dsk44 is gateway-display-off.dsk44 with the directory of names of indigo"
assertEquals "$(sed 's/^Ivy = /Indigo = /' "${ROOT}/tools/gateway-pack/Pup-Network.txt" | LC_ALL=C sort)" \
   "$(LC_ALL=C sort "${ROOT}/tools/gateway-pack/indigo/Pup-Network.txt" 2>&1)" \
   "the names of indigo are those of gateway.dsk44 with Indigo in the place of Ivy, as BuildUnivDirectory takes one name for each address"
assertEquals "$(grep '^gateway.dsk44 ' "${ROOT}/tools/chm-boot-file-packs" | cut -d ' ' -f 3- | sed 's|tools/gateway-pack/NewGateway.txt|tools/gateway-pack/net-14/NewGateway.txt|')" \
   "$(grep '^gateway-net-14.dsk44 ' "${ROOT}/tools/chm-boot-file-packs" | cut -d ' ' -f 3-)" \
   "gateway-net-14.dsk44 is gateway.dsk44 with the parameter file of net-14"
assertEquals "$(sed 's/^Ethernet: 1 1 0$/Ethernet: 14 1 0/' "${ROOT}/tools/gateway-pack/NewGateway.txt")" \
   "$(cat "${ROOT}/tools/gateway-pack/net-14/NewGateway.txt" 2>&1)" \
   "the parameter file of net-14 is that of gateway.dsk44 on net 14, where the Grapevine server Aurora was"

installFakeCopydisks
rm -f "${SANDBOX}/par-diablo44-calls" "${SANDBOX}/par-calls"
runAssembleBootFilePacks > /dev/null 2>&1 || true
OS_DISK="${CACHE}/alto_files/disks/good/os20.16.empty.dsk"
PACK="${CACHE}/converted-disks/st76-boots.dsk44"
OS_FILES="${CACHE}/os-files"
assertEquals "-1 ${OS_DISK} -e Sys.Boot. ${OS_FILES}/Sys.Boot.
-1 ${OS_DISK} -e Executive.Run. ${OS_FILES}/Executive.Run.
-1 ${OS_DISK} -e SysFont.Al. ${OS_FILES}/SysFont.Al.
-1 ${OS_DISK} -e Swat. ${OS_FILES}/Swat.
-1 ${OS_DISK} -e Swatee. ${OS_FILES}/Swatee.
-1 ${OS_DISK} -e SYS.ERRORS. ${OS_FILES}/SYS.ERRORS.
-1 ${OS_DISK} -e user.cm. ${OS_FILES}/user.cm." "$(grep -F -- "${OS_DISK}" "${SANDBOX}/par-calls" 2>&1 | head -7)" "assemble_boot_file_packs asks par to extract the files that the Alto OS needs to boot the Executive from the OS disk of a pack"
assertEquals "-1 ${PACK} -f -rw
-1 ${PACK} -i ${OS_FILES}/Sys.Boot. Sys.Boot. -rw
-1 ${PACK} -i ${OS_FILES}/Executive.Run. Executive.Run. -rw
-1 ${PACK} -i ${OS_FILES}/SysFont.Al. SysFont.Al. -rw
-1 ${PACK} -i ${OS_FILES}/Swat. Swat. -rw
-1 ${PACK} -i ${OS_FILES}/Swatee. Swatee. -rw
-1 ${PACK} -i ${OS_FILES}/SYS.ERRORS. SYS.ERRORS. -rw
-1 ${PACK} -i ${OS_FILES}/user.cm. user.cm. -rw
-1 ${PACK} -b Sys.Boot. -rw
-1 ${PACK} -i ${RESTRICTED}/chm/Filene/Smalltalk-76/QuickSilver.boot!1 QuickSilver.boot. -rw
-1 ${PACK} -i ${RESTRICTED}/chm/_cd8_/alto/calendar.boot!2 calendar.boot. -rw
-1 ${PACK} -i ${RESTRICTED}/chm/_cd8_/alto/xmcalendar.boot!2 xmcalendar.boot. -rw" "$(grep -F "${PACK}" "${SANDBOX}/par-diablo44-calls" 2>&1)" "assemble_boot_file_packs asks the par for the Diablo 44 to format a pack, insert the files of the OS, install Sys.Boot as its boot file and insert each CHM boot file without its version"
assertEquals "$(fakeBootFilePack disks/good/os20.16.empty.dsk 'Filene/Smalltalk-76/QuickSilver.boot!1' '_cd8_/alto/calendar.boot!2' '_cd8_/alto/xmcalendar.boot!2')" "$(cat "${PACK}" 2>&1)" "assemble_boot_file_packs builds the pack in the converted disks, from the files that par extracts from the OS disk and the CHM boot files"

echo "a different boot file" > "${RESTRICTED}/chm/_cd8_/alto/calendar.boot!2"
STATUS=0
OUTPUT="$(runAssembleBootFilePacks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "assemble_boot_file_packs fails when a pack does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: st76-boots.dsk44 does not convert to the pinned sha256 $(head -1 "${SANDBOX}/tools/chm-boot-file-packs" | cut -d ' ' -f 2)" "assemble_boot_file_packs names the pack that does not have its pinned sha256"
installFakeCopydisks

cp "${SANDBOX}/tools/chm-boot-file-packs" "${SANDBOX}/boot-file-packs"
echo "renamed-boots.dsk44 $(fakeBootFilePack disks/good/os20.16.empty.dsk '_cd8_/bootfiles/dmt.boot!22=DMT-bootfiles.boot' | shasum -a 256 | cut -d ' ' -f 1) disks/good/os20.16.empty.dsk _cd8_/bootfiles/dmt.boot!22=DMT-bootfiles.boot" > "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks
rm -f "${SANDBOX}/par-diablo44-calls"
STATUS=0
runAssembleBootFilePacks > /dev/null 2>&1 || STATUS=$?
PACK="${CACHE}/converted-disks/renamed-boots.dsk44"
assertContains "$(cat "${SANDBOX}/par-diablo44-calls" 2>&1)" "-1 ${PACK} -i ${RESTRICTED}/chm/_cd8_/bootfiles/dmt.boot!22 DMT-bootfiles.boot. -rw" "assemble_boot_file_packs inserts a CHM boot file followed by = and a name with that name, so that two boot files with the same name can share a pack"
assertEquals "0" "${STATUS}" "assemble_boot_file_packs builds a pack with a renamed boot file to its pinned sha256"
cp "${SANDBOX}/boot-file-packs" "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks

echo "disk-file-boots.dsk44 $(fakeBootFilePack disks/good/os20.16.empty.dsk 'MesaProg.dsk:RunMesa.run' 'MesaProg.dsk:MesaFont.strike=SysFont.strike' | shasum -a 256 | cut -d ' ' -f 1) disks/good/os20.16.empty.dsk MesaProg.dsk:RunMesa.run MesaProg.dsk:MesaFont.strike=SysFont.strike" > "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks
rm -f "${SANDBOX}/par-calls" "${SANDBOX}/par-diablo44-calls"
STATUS=0
runAssembleBootFilePacks > /dev/null 2>&1 || STATUS=$?
PACK="${CACHE}/converted-disks/disk-file-boots.dsk44"
PACK_FILES="${CACHE}/pack-files"
assertContains "$(cat "${SANDBOX}/par-calls" 2>&1)" "-1 ${CACHE}/converted-disks/MesaProg.dsk -e MesaFont.strike. ${PACK_FILES}/MesaFont.strike." "assemble_boot_file_packs asks par to extract a file, named after a converted CHM disk and a colon, from that disk"
assertContains "$(cat "${SANDBOX}/par-diablo44-calls" 2>&1)" "-1 ${PACK} -i ${PACK_FILES}/MesaFont.strike. SysFont.strike. -rw" "assemble_boot_file_packs inserts the file it extracted from a converted CHM disk, with the name after = if there is one"
assertEquals "0" "${STATUS}" "assemble_boot_file_packs builds a pack with files of a converted CHM disk to its pinned sha256"
cp "${SANDBOX}/boot-file-packs" "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks

mkdir -p "${SANDBOX}/tools/text-boots"
printf '[Gateway]\nBUFFERS: 20\n' > "${SANDBOX}/tools/text-boots/Host.txt"
echo "text-boots.dsk44 $(fakeBootFilePack disks/good/os20.16.empty.dsk tools/text-boots/Host.txt | shasum -a 256 | cut -d ' ' -f 1) disks/good/os20.16.empty.dsk tools/text-boots/Host.txt" > "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks
rm -f "${SANDBOX}/par-diablo44-calls"
STATUS=0
runAssembleBootFilePacks > /dev/null 2>&1 || STATUS=$?
PACK="${CACHE}/converted-disks/text-boots.dsk44"
assertContains "$(cat "${SANDBOX}/par-diablo44-calls" 2>&1)" "-1 ${PACK} -i ${CACHE}/pack-files/Host.txt Host.txt. -rw" "assemble_boot_file_packs inserts a text file of tools/, named by its path in the repository, with its own name"
assertEquals "$(printf '[Gateway]\rBUFFERS: 20\r' | od -c)" "$(od -c "${CACHE}/pack-files/Host.txt" 2>&1)" "assemble_boot_file_packs ends the lines of a text file of tools/ with a CR, as Alto text files do"
assertEquals "0" "${STATUS}" "assemble_boot_file_packs builds a pack with a text file of tools/ to its pinned sha256"
cp "${SANDBOX}/boot-file-packs" "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks

mkdir -p "${SANDBOX}/tools/binary-boots"
printf 'a\nb\n' > "${SANDBOX}/tools/binary-boots/Names.directory"
echo "binary-boots.dsk44 $(fakeBootFilePack disks/good/os20.16.empty.dsk tools/binary-boots/Names.directory | shasum -a 256 | cut -d ' ' -f 1) disks/good/os20.16.empty.dsk tools/binary-boots/Names.directory" > "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks
rm -f "${SANDBOX}/par-diablo44-calls"
runAssembleBootFilePacks > /dev/null 2>&1 || true
PACK="${CACHE}/converted-disks/binary-boots.dsk44"
assertContains "$(cat "${SANDBOX}/par-diablo44-calls" 2>&1)" "-1 ${PACK} -i ${SANDBOX}/tools/binary-boots/Names.directory Names.directory. -rw" "assemble_boot_file_packs inserts a file of tools/ that is not a .txt as it is, with its own name"
cp "${SANDBOX}/boot-file-packs" "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks

echo "zip-boots.dsk44 $(fakeBootFilePack disks/good/os20.16.empty.dsk 'bitsavers/Netboot.zip:Netboot/1012.Boot=IranWars.boot' | shasum -a 256 | cut -d ' ' -f 1) disks/good/os20.16.empty.dsk bitsavers/Netboot.zip:Netboot/1012.Boot=IranWars.boot" > "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks
rm -f "${SANDBOX}/par-diablo44-calls"
STATUS=0
runAssembleBootFilePacks > /dev/null 2>&1 || STATUS=$?
PACK="${CACHE}/converted-disks/zip-boots.dsk44"
assertContains "$(cat "${SANDBOX}/par-diablo44-calls" 2>&1)" "-1 ${PACK} -i ${CACHE}/pack-files/1012.Boot IranWars.boot. -rw" "assemble_boot_file_packs inserts a file of a zip of restricted/, named by the path of the zip, a colon and its path in the zip, with the name after ="
assertEquals "Netboot/1012.Boot of bitsavers/Netboot.zip" "$(cat "${CACHE}/pack-files/1012.Boot" 2>&1)" "assemble_boot_file_packs extracts a file of a zip of restricted/ from that zip"
assertEquals "0" "${STATUS}" "assemble_boot_file_packs builds a pack with files of a zip of restricted/ to its pinned sha256"
cp "${SANDBOX}/boot-file-packs" "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks

assertEachRow "chm-14-sector-copydisks" "[^ /]+\.dsk44 ${SHA256} disks/[^ ]+\.dsk [^ ]+![0-9]+ [12]" \
   "tools/chm-14-sector-copydisks pins each Diablo 44 pack copied from a 14-sector copydisk to a sha256, with its number of drives"
assertNoRepeated "chm-14-sector-copydisks" 1 "tools/chm-14-sector-copydisks names nothing twice"

installFakeCopydisks
rm -f "${SANDBOX}/par-14-sectors-calls" "${SANDBOX}/par-diablo44-calls"
runCopy14SectorCopydisks > /dev/null 2>&1 || true
DRIVE0="${CACHE}/14-sector-disks/drive0"
DRIVE1="${CACHE}/14-sector-disks/drive1"
FILES="${CACHE}/14-sector-files"
PACK="${CACHE}/converted-disks/st80-dec80.dsk44"
assertEquals "-1 ${DRIVE0} -2 ${DRIVE1} -ibfs -wfp -rw
-1 ${DRIVE0} -2 ${DRIVE1} -d <SysDir.
-1 ${DRIVE0} -2 ${DRIVE1} -e Executive.Run. ${FILES}/Executive.Run.
-1 ${DRIVE0} -2 ${DRIVE1} -e small.boot. ${FILES}/small.boot.
-1 ${DRIVE0} -ibfs -wfp -rw
-1 ${DRIVE0} -d <SysDir.
-1 ${DRIVE0} -e Executive.Run. ${FILES}/Executive.Run.
-1 ${DRIVE0} -e small.boot. ${FILES}/small.boot." "$(cat "${SANDBOX}/par-14-sectors-calls" 2>&1)" "copy_14_sector_copydisks splits a copydisk of two drives and copies a copydisk of one drive, asks the par for the 14-sector packs to read the drives together, list their files and extract each one but the file system and the OS of the pack"
assertEquals "-1 ${PACK} -b Sys.Boot. -rw
-1 ${PACK} -i ${FILES}/Executive.Run. Executive.Run. -rw
-1 ${PACK} -i ${FILES}/small.boot. small.boot. -rw" "$(grep -F "${PACK}" "${SANDBOX}/par-diablo44-calls" 2>&1 | tail -3)" "copy_14_sector_copydisks asks the par for the Diablo 44 to insert each extracted file, after the files of the Alto OS, into a pack with 12 sectors"
assertEquals "$(fake14SectorPack disks/good/os20.16.empty.dsk 'Indigo/BasicDisks/Smalltalk14.bfs!1' 2)" "$(cat "${PACK}" 2>&1)" "copy_14_sector_copydisks builds the pack in the converted disks, from the files of the OS disk and the files of the copydisk"
assertEquals "$(fake14SectorPack disks/good/os20.16.empty.dsk 'Indigo/BasicDisks/Mesa6-14.bfs!4' 1)" "$(cat "${CACHE}/converted-disks/mesa6.dsk44" 2>&1)" "copy_14_sector_copydisks builds a pack from a copydisk of one drive, which par reads without splitting it"

echo "a different copydisk" > "${RESTRICTED}/chm/Indigo/BasicDisks/Smalltalk14.bfs!1"
STATUS=0
OUTPUT="$(runCopy14SectorCopydisks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "copy_14_sector_copydisks fails when a pack does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: st80-dec80.dsk44 does not convert to the pinned sha256 $(head -1 "${SANDBOX}/tools/chm-14-sector-copydisks" | cut -d ' ' -f 2)" "copy_14_sector_copydisks names the pack that does not have its pinned sha256"
installFakeCopydisks

assertEachRow "parc-archive-files" "https://xeroxparcarchive\.computerhistory\.org/[^ ]+ [^ /]+ ${SHA256}" \
   "tools/parc-archive-files pins each file of the second PARC archive to a sha256, with its name in the packs"
assertNoRepeated "parc-archive-files" 2 "tools/parc-archive-files names nothing twice"
assertEquals "$(cut -d ' ' -f 2 "${ROOT}/tools/parc-archive-files" 2>&1 | LC_ALL=C sort)" "$(grep -o 'parc-archive/[^ =]*' "${ROOT}/tools/chm-program-packs" | cut -d / -f 2 | LC_ALL=C sort -u)" \
   "tools/chm-program-packs uses every file of tools/parc-archive-files, and no other"
assertEachRow "chm-program-packs" "[^ /]+\.dsk ${SHA256} (disks|github|repaired)/[^ ]+\.dsk( [^ ]+)+" \
   "tools/chm-program-packs pins each Diablo 31 pack built from an OS disk and programs to a sha256"
assertNoRepeated "chm-program-packs" 1 "tools/chm-program-packs names nothing twice"

rm -rf "${SANDBOX}/par-calls" "${RECORDED_DOWNLOADS}" "${DOWNLOADS}/github"
STATUS=0
runAssembleProgramPacks > /dev/null 2>&1 || STATUS=$?
PACK="${CACHE}/converted-disks/fred.dsk"
FRED_FILES="$(grep '^fred.dsk ' "${ROOT}/tools/chm-program-packs" 2>&1 | cut -d ' ' -f 4-)"
assertEquals "0" "${STATUS}" "assemble_program_packs builds each pack to its pinned sha256"
assertEquals "$(fakeProgramPack disks/good/os20.16.empty.dsk ${FRED_FILES})" "$(cat "${PACK}" 2>&1)" "assemble_program_packs copies the OS disk of a pack and inserts its files, those of a CHM dump too, named by the dump, a colon and their name in it"
assertContains "$(cat "${SANDBOX}/par-calls" 2>&1)" "-1 ${PACK} -i ${CACHE}/pack-files/Fred.Run Fred.Run. -rw" "assemble_program_packs asks the par for the Diablo 31 to insert a file of a CHM dump with its own name"
JAM_FILES="$(grep '^jam.dsk ' "${ROOT}/tools/chm-program-packs" | cut -d ' ' -f 4-)"
assertEquals "$(fakeProgramPack disks/good/os20.16.empty.dsk ${JAM_FILES})" "$(cat "${CACHE}/converted-disks/jam.dsk" 2>&1)" "assemble_program_packs inserts in a pack the files of the second PARC archive, named parc-archive, a slash and their name"
CHOLLA_FILES="$(grep '^cholla.dsk ' "${ROOT}/tools/chm-program-packs" | cut -d ' ' -f 4-)"
assertEquals "$(fakeProgramPack disks/good/os20.16.empty.dsk ${CHOLLA_FILES})" "$(cat "${CACHE}/converted-disks/cholla.dsk" 2>&1)" "assemble_program_packs inserts in a pack the mail files that laurel-mail-file writes, named laurel-mail, a slash and the messages, and a plus sign and the file that ends the last one"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/parc-archive-files" "${ROOT}/tools/github-disks" 2>&1 | LC_ALL=C sort)" "$(downloadedUrls)" "assemble_program_packs downloads the files of the second PARC archive, and the GitHub disks that a pack starts from"
FONT_SAMPLER_PACK="${CACHE}/converted-disks/font-sampler.dsk"
FONT_SAMPLER_FILES="$(grep '^font-sampler.dsk ' "${ROOT}/tools/chm-program-packs" 2>&1 | cut -d ' ' -f 4-)"
assertEquals "$(fakeProgramPack github/spruce-server.dsk ${FONT_SAMPLER_FILES})" "$(cat "${FONT_SAMPLER_PACK}" 2>&1)" "assemble_program_packs builds on a GitHub disk a pack whose row names it github, a slash and its name"
assertContains "$(cat "${SANDBOX}/par-calls" 2>&1)" "-1 ${FONT_SAMPLER_PACK} -r aismanual.press. -rw" "assemble_program_packs asks the par to remove a file that the row names with a minus before it"
assertEquals "document at $(grep -F ' spruce-server.dsk ' "${ROOT}/tools/github-disks" | cut -d ' ' -f 1)" "$(cat "${DOWNLOADS}/github/spruce-server.dsk" 2>&1)" "assemble_program_packs leaves the GitHub disk as it is"
SIL_FILES="$(grep '^sil.dsk ' "${ROOT}/tools/chm-program-packs" 2>&1 | cut -d ' ' -f 4-)"
assertEquals "$(fakeProgramPack repaired/stancsl.dsk ${SIL_FILES})" "$(cat "${CACHE}/converted-disks/sil.dsk" 2>&1)" "assemble_program_packs builds on a repaired pack a pack whose row names it repaired, a slash and its name"
assertEquals "a repaired pack" "$(cat "${CACHE}/repaired-packs/stancsl.dsk" 2>&1)" "assemble_program_packs leaves the repaired pack as it is"

printf 'Poppy\r[ivy]<poppy>poppy.doc\rAlto\r[maxc]<alto>alto.doc\r\351' > "${DOWNLOADS}/parc-archive/Net.Root+"
assertEquals "$(printf 'Poppy\rpoppy.doc\rAlto\r[maxc]<alto>alto.doc\r\351' | od -c)" "$(od -c "$(runPackFile local-links/parc-archive/Net.Root+)" 2>&1)" "pack_file takes the server Ivy and its directory Poppy out of the links of a file named local-links, a slash and its source, and leaves the rest as it is, bytes that are no text too"

(printf '%16896s' ''; printf 'image\r\351') > "${DOWNLOADS}/parc-archive/Glued.run"
assertEquals "$(printf 'image\r\351' | od -c)" "$(od -c "$(runPackFile without-run-mesa/parc-archive/Glued.run)" 2>&1)" "pack_file takes the RunMesa of 33 pages off the start of a Mesa program named without-run-mesa, a slash and its source, and leaves its image as it is"
assertEquals "Chess.run. of ${CACHE}/alto_files/disks/good/games.dsk" "$(cat "$(runPackFile disks/good/games.dsk:Chess.run)" 2>&1)" "pack_file takes a file from a disk of alto_files, named by its folder there, a colon and the name of the file"
assertEquals "an Alto OS disk" "$(cat "${CACHE}/alto_files/disks/good/os20.16.empty.dsk")" "assemble_program_packs leaves the OS disk as it is"

rm -f "${CACHE}/converted-disks"/*.dsk "${DOWNLOADS}/parc-archive/Poppy.Doc"
parcArchiveUrl Poppy.Doc > "${FAILING_URLS}"
STATUS=0
OUTPUT="$(runAssembleProgramPacks 2>&1)" || STATUS=$?
assertEquals "0" "${STATUS}" "assemble_program_packs goes on when it could not download a file"
assertMissing "${CACHE}/converted-disks/poppy.dsk" "assemble_program_packs leaves out a pack that lacks a file it could not download, though the pack names it with local-links before it"
assertMissing "${CACHE}/converted-disks/poppy-net.dsk" "assemble_program_packs leaves out every pack that lacks a file it could not download"
assertEquals "$(fakeProgramPack disks/good/os20.16.empty.dsk ${JAM_FILES})" "$(cat "${CACHE}/converted-disks/jam.dsk" 2>&1)" "assemble_program_packs builds the packs that have all their files when it could not download a file of another"
rm -f "${FAILING_URLS}"

rm -f "${CACHE}/converted-disks"/*.dsk "${DOWNLOADS}/github/spruce-server.dsk"
grep -F ' spruce-server.dsk ' "${ROOT}/tools/github-disks" | cut -d ' ' -f 1 > "${FAILING_URLS}"
STATUS=0
runAssembleProgramPacks > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "assemble_program_packs goes on when it could not download a GitHub disk"
assertMissing "${CACHE}/converted-disks/font-sampler.dsk" "assemble_program_packs leaves out the pack that starts from a GitHub disk it could not download"
assertEquals "$(fakeProgramPack disks/good/os20.16.empty.dsk ${JAM_FILES})" "$(cat "${CACHE}/converted-disks/jam.dsk" 2>&1)" "assemble_program_packs builds the packs that start from another disk when it could not download a GitHub disk"
rm -f "${FAILING_URLS}"

echo "a different program" > "${RESTRICTED}/chm/_cd8_/alto/prepress.run!2"
STATUS=0
OUTPUT="$(runAssembleProgramPacks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "assemble_program_packs fails when a pack does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: fred.dsk does not convert to the pinned sha256 $(grep '^fred.dsk ' "${SANDBOX}/tools/chm-program-packs" | cut -d ' ' -f 2)" "assemble_program_packs names the pack that does not have its pinned sha256"
installFakeCopydisks

installFakeCopydisks
ASSEMBLED_PACKS="${CACHE}/assembled-packs"
rm -rf "${ASSEMBLED_PACKS}"
runAssemblePacks > /dev/null 2>&1 || true
ASSEMBLED="$(contentsOfAssembledPacks)"
rm -f "${SANDBOX}/par-calls" "${SANDBOX}/par-diablo44-calls" "${SANDBOX}/par-14-sectors-calls"
STATUS=0
runAssemblePacks > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-resources assembles its packs again and again"
assertEquals "${ASSEMBLED}" "$(contentsOfAssembledPacks)" "fetch-resources takes the packs that it assembled before"
assertEquals "" "$(cat "${SANDBOX}"/par-*calls 2>&1 | grep -E -- ' (-i|-f|-r|-d) ')" "fetch-resources does not assemble again a pack that it already has"

PACK="${CACHE}/converted-disks/st76-boots.dsk44"
KEPT_PACK="${ASSEMBLED_PACKS}/$(shasum -a 256 "${PACK}" | cut -d ' ' -f 1)"
echo "changed by an Alto" >> "${PACK}"
assertEquals "$(fakeBootFilePack disks/good/os20.16.empty.dsk 'Filene/Smalltalk-76/QuickSilver.boot!1' '_cd8_/alto/calendar.boot!2' '_cd8_/alto/xmcalendar.boot!2')" "$(cat "${KEPT_PACK}" 2>&1)" "fetch-resources keeps a pack apart from the one it places, so that a change in one does not reach the other"
echo "damaged" > "${KEPT_PACK}"
runAssemblePacks > /dev/null 2>&1 || true
assertEquals "${ASSEMBLED}" "$(contentsOfAssembledPacks)" "fetch-resources assembles again a pack whose kept copy is damaged"

echo "st76-boots.dsk44 $(fakeBootFilePack disks/good/os20.16.empty.dsk '_cd8_/alto/calendar.boot!2' | shasum -a 256 | cut -d ' ' -f 1) disks/good/os20.16.empty.dsk _cd8_/alto/calendar.boot!2" > "${SANDBOX}/tools/chm-boot-file-packs"
runAssemblePacks > /dev/null 2>&1 || true
assertEquals "$(fakeBootFilePack disks/good/os20.16.empty.dsk '_cd8_/alto/calendar.boot!2')" "$(cat "${PACK}" 2>&1)" "fetch-resources assembles again a pack whose row pins another sha256"
cp "${SANDBOX}/boot-file-packs" "${SANDBOX}/tools/chm-boot-file-packs"

assertEachRow "gypsy-pack/files" "https://xeroxparcarchive\.computerhistory\.org/[^ ]+ [^ /]+\. ${SHA256}" \
   "tools/gypsy-pack/files pins each file of Gypsy in the second PARC archive to a sha256, with its name in the pack"
assertNoRepeated "gypsy-pack/files" 2 "tools/gypsy-pack/files names nothing twice"
assertEachRow "gypsy-pack/pack" "gypsy\.dsk ${SHA256}" "tools/gypsy-pack/pack pins the pack of Gypsy to a sha256"

MUSIC_PACK="${SANDBOX}/resources/.cache/Contralto2/Contralto/Disks/music.dsk"
mkdir -p "$(dirname "${MUSIC_PACK}")"
echo "the pack of the Music System" > "${MUSIC_PACK}"
rm -f "${SANDBOX}/par-calls" "${RECORDED_DOWNLOADS}"
STATUS=0
runBuildGypsyPack > /dev/null 2>&1 || STATUS=$?
PACK="${CACHE}/converted-disks/gypsy.dsk"
assertEquals "0" "${STATUS}" "build_gypsy_pack builds the pack of Gypsy to its pinned sha256"
assertEquals "$(fakeGypsyPack)" "$(cat "${PACK}" 2>&1)" "build_gypsy_pack takes the pack of the Music System, which has the OS of 1975, adds the files of Gypsy and prepares it for that OS"
assertEquals "chrisrock.sv2. emusic.sv2. fbrand3.sv2. feasting.sv2. ftest.sv2." "$(grep -F -- "-1 ${PACK} -r " "${SANDBOX}/par-calls" 2>&1 | cut -d ' ' -f 4 | tr '\n' ' ' | sed 's/ $//')" "build_gypsy_pack removes Smalltalk-72 snapshots of the Music System to make room for Gypsy"
assertEquals "the pack of the Music System" "$(cat "${MUSIC_PACK}")" "build_gypsy_pack leaves the pack of the Music System as it is"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/gypsy-pack/files" | LC_ALL=C sort)" "$(downloadedUrls)" "build_gypsy_pack downloads the files of Gypsy from the archive of the Computer History Museum"

rm -f "${PACK}" "${DOWNLOADS}/gypsy/empty."
grep " empty\. " "${ROOT}/tools/gypsy-pack/files" | cut -d ' ' -f 1 > "${FAILING_URLS}"
STATUS=0
runBuildGypsyPack > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "build_gypsy_pack goes on when it could not download a file"
assertMissing "${PACK}" "build_gypsy_pack leaves out the pack of Gypsy when it could not download one of its files"
rm -f "${FAILING_URLS}"

echo "a different pack" > "${MUSIC_PACK}"
STATUS=0
OUTPUT="$(runBuildGypsyPack 2>&1)" || STATUS=$?
assertFails "${STATUS}" "build_gypsy_pack fails when the pack does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: gypsy.dsk does not convert to the pinned sha256 $(cut -d ' ' -f 2 "${SANDBOX}/tools/gypsy-pack/pack")" "build_gypsy_pack names the pack that does not have its pinned sha256"

assertEachRow "pygmalion-pack/pack" "pygmalion\.dsk ${SHA256}" "tools/pygmalion-pack/pack pins the pack of Pygmalion to a sha256"
echo "pygmalion.dsk $(echo "the pack of Pygmalion" | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/pygmalion-pack/pack"
PACK="${CACHE}/converted-disks/pygmalion.dsk"

installRecipe pygmalion 'exit 1'
STATUS=0
OUTPUT="$(runBuildRecipePack pygmalion 2>&1)" || STATUS=$?
assertEquals "0" "${STATUS}" "build_pygmalion_pack goes on when its recipe fails, as when it cannot download"
assertMissing "${PACK}" "build_pygmalion_pack leaves out the pack of Pygmalion when its recipe fails"
assertContains "${OUTPUT}" "fetch-resources: leaving out pygmalion.dsk, whose recipe did not build it" "build_pygmalion_pack says that it leaves out the pack"
assertEquals "could not build pygmalion.dsk with its recipe" "$(tail -1 <<< "${OUTPUT}")" "build_pygmalion_pack notes that the recipe failed, and not that it could not be downloaded"

installRecipe pygmalion 'echo "the pack of Pygmalion" > "$1"'
STATUS=0
runBuildRecipePack pygmalion > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "build_pygmalion_pack builds the pack of Pygmalion to its pinned sha256"
assertEquals "the pack of Pygmalion" "$(cat "${PACK}" 2>&1)" "build_pygmalion_pack takes the pack that the recipe writes"
assertEquals "${SANDBOX}/recoveries/alto/pygmalion/build-pygmalion-pack.sh" "$(cat "${SANDBOX}/recipes" 2>&1)" "build_pygmalion_pack follows the recipe of this repository"

rm -f "${PACK}"
runBuildRecipePack pygmalion > /dev/null 2>&1 || true
assertEquals "the pack of Pygmalion" "$(cat "${PACK}" 2>&1)" "build_pygmalion_pack takes the pack it already built"
assertMissing "${SANDBOX}/recipes" "build_pygmalion_pack does not follow the recipe again when it already has the pack"

echo "an older pack" > "${DOWNLOADS}/pygmalion/pygmalion.dsk"
runBuildRecipePack pygmalion > /dev/null 2>&1 || true
assertEquals "the pack of Pygmalion" "$(cat "${PACK}" 2>&1)" "build_pygmalion_pack follows the recipe again when the pack it built is another one"

assertEachRow "poplar-pack/pack" "poplar-sources\.dsk44 ${SHA256}" "tools/poplar-pack/pack pins the pack of the sources of Poplar to a sha256"
cp -R "${ROOT}/tools/poplar-pack" "${SANDBOX}/tools/"
fakePoplarPack() {
   echo "the pack of the recipe"
   fakeOurFiles poplar programs.txt
}
echo "poplar-sources.dsk44 $(fakePoplarPack | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/poplar-pack/pack"
PACK="${CACHE}/converted-disks/poplar-sources.dsk44"

installRecipe poplar 'exit 1'
OUTPUT="$(runBuildRecipePack poplar 2>&1)" || true
assertMissing "${PACK}" "build_poplar_pack leaves out the pack of the sources of Poplar when its recipe fails"
assertContains "${OUTPUT}" "fetch-resources: leaving out poplar-sources.dsk44, whose recipe did not build it" "build_poplar_pack says that it leaves out the pack"

installRecipe poplar 'echo "the pack of the recipe" > "$1"'
STATUS=0
runBuildRecipePack poplar > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "build_poplar_pack builds the pack of the sources of Poplar to its pinned sha256"
assertEquals "$(fakePoplarPack)" "$(cat "${PACK}" 2>&1)" "build_poplar_pack adds to the pack that the recipe writes our file of programs, with the line ends of the Alto"
rm -f "${PACK}" "${DOWNLOADS}/poplar/poplar-sources.dsk44"
installRecipe poplar 'if [ "${LC_ALL:-}" == "C" ]; then echo "the pack of the recipe"; else echo "its files in another order"; fi > "$1"'
LC_ALL=en_US.UTF-8 runBuildRecipePack poplar > /dev/null 2>&1 || true
assertEquals "$(fakePoplarPack)" "$(cat "${PACK}" 2>&1)" "build_poplar_pack follows the recipe with the order of the files of LC_ALL=C, whatever the language of the terminal"
runBuildRecipePack poplar > /dev/null 2>&1 || true
assertEquals "$(fakePoplarPack)" "$(cat "${PACK}" 2>&1)" "build_poplar_pack adds our file once to the pack it already built"
assertMissing "${SANDBOX}/recipes" "build_poplar_pack does not follow the recipe again when it already has the pack"

assertEachRow "bounce-pack/pack" "bounce-sources\.dsk ${SHA256}" "tools/bounce-pack/pack pins the pack of the sources of BOUNCE to a sha256"
assertEquals "$(sed -n 's/^readonly PACK_SHA256="\(.*\)"$/\1/p' "${ROOT}/recoveries/alto/bounce/build-bounce-pack.sh")" "$(cut -d ' ' -f 2 "${ROOT}/tools/bounce-pack/pack")" "tools/bounce-pack/pack pins the pack that the recipe of BOUNCE builds"
mkdir -p "${SANDBOX}/tools/bounce-pack"
echo "bounce-sources.dsk $(echo "the pack of the recipe" | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/bounce-pack/pack"
installRecipe bounce 'echo "the pack of the recipe" > "$1"'
STATUS=0
runBuildRecipePack bounce > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "build_bounce_pack builds the pack of the sources of BOUNCE to its pinned sha256"
assertEquals "the pack of the recipe" "$(cat "${CACHE}/converted-disks/bounce-sources.dsk" 2>&1)" "build_bounce_pack takes the pack that the recipe writes"

assertEachRow "blackjack-pack/pack" "blackjack\.dsk ${SHA256}" "tools/blackjack-pack/pack pins the pack of BlackJack to a sha256"
assertEquals "$(sed -n 's/^readonly PACK_SHA256="\(.*\)"$/\1/p' "${ROOT}/recoveries/alto/blackjack/build-blackjack-pack.sh")" "$(cut -d ' ' -f 2 "${ROOT}/tools/blackjack-pack/pack")" "tools/blackjack-pack/pack pins the pack that the recipe of BlackJack builds"
mkdir -p "${SANDBOX}/tools/blackjack-pack"
echo "blackjack.dsk $(echo "the pack of the recipe" | shasum -a 256 | cut -d ' ' -f 1)" > "${SANDBOX}/tools/blackjack-pack/pack"
installRecipe blackjack 'echo "the pack of the recipe" > "$1"'
STATUS=0
runBuildRecipePack blackjack > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "build_blackjack_pack builds the pack of BlackJack to its pinned sha256"
assertEquals "the pack of the recipe" "$(cat "${CACHE}/converted-disks/blackjack.dsk" 2>&1)" "build_blackjack_pack takes the pack that the recipe writes"

assertEachRow "tex-pack/files" "https://xeroxparcarchive\.computerhistory\.org/[^ ]+![0-9]+ [^ /]+ ${SHA256}" \
   "tools/tex-pack/files pins each file of TeX in the second PARC archive to a sha256, with its name"
assertNoRepeated "tex-pack/files" 2 "tools/tex-pack/files names nothing twice"
assertEachRow "tex-pack/pack" "tex-sources\.dsk44 ${SHA256}" "tools/tex-pack/pack pins the pack of the sources of TeX to a sha256"

cat > "${FAKE_BIN}/patch" <<'SCRIPT'
#!/bin/bash
echo "$(LC_ALL=C tr -d '\r' < "$4") with $(basename "$5")" > "$3"
SCRIPT
chmod +x "${FAKE_BIN}/patch"
mkdir -p "${RESTRICTED}/chm/_cd8_/alto"
echo "copydisk _cd8_/alto/empress.run!2" > "${RESTRICTED}/chm/_cd8_/alto/empress.run!2"
rm -f "${RECORDED_DOWNLOADS}"
STATUS=0
runBuildTexPack > /dev/null 2>&1 || STATUS=$?
PACK="${CACHE}/converted-disks/tex-sources.dsk44"
assertEquals "$(fakeTexPack)" "$(cat "${PACK}" 2>&1)" "build_tex_pack puts in a Diablo 44 pack with the OS the Mesa compiler, the sources of TeX with our patches, the metrics of the fonts and our own files with the line ends of the Alto"
assertEquals "0" "${STATUS}" "build_tex_pack builds the pack of the sources of TeX to its pinned sha256"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/tex-pack/files" | LC_ALL=C sort)" "$(downloadedUrls)" "build_tex_pack downloads the files of TeX from the archive of the Computer History Museum"

echo "different fonts" > "${DOWNLOADS}/tex/CMSY10.TFM"
sed "s|^\(.* CMSY10.TFM\) .*|\1 $(shasum -a 256 < "${DOWNLOADS}/tex/CMSY10.TFM" | cut -d ' ' -f 1)|" "${SANDBOX}/tools/tex-pack/files" > "${SANDBOX}/files-of-tex"
mv "${SANDBOX}/files-of-tex" "${SANDBOX}/tools/tex-pack/files"
STATUS=0
OUTPUT="$(runBuildTexPack 2>&1)" || STATUS=$?
assertFails "${STATUS}" "build_tex_pack fails when the pack does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: tex-sources.dsk44 does not convert to the pinned sha256 $(cut -d ' ' -f 2 "${SANDBOX}/tools/tex-pack/pack")" "build_tex_pack names the pack that does not have its pinned sha256"

assertEachRow "mockingbird-pack/files" "https://xeroxparcarchive\.computerhistory\.org/[^ ]+![0-9]+(_/[^ ]+)? [^ /]+ ${SHA256}" \
   "tools/mockingbird-pack/files pins each file of Mockingbird in the second PARC archive, some inside a dump, to a sha256, with its name"
assertNoRepeated "mockingbird-pack/files" 2 "tools/mockingbird-pack/files names nothing twice"
assertEachRow "mockingbird-pack/pack" "mockingbird-sources\.dsk44 ${SHA256}" "tools/mockingbird-pack/pack pins the pack of the sources of Mockingbird to a sha256"

rm -f "${RECORDED_DOWNLOADS}"
STATUS=0
runBuildMockingbirdPack > /dev/null 2>&1 || STATUS=$?
assertEquals "$(fakeMockingbirdPack)" "$(cat "${CACHE}/converted-disks/mockingbird-sources.dsk44" 2>&1)" "build_mockingbird_pack puts in a Diablo 44 pack with the OS the Mesa compiler and the reals of Mesa 6, the sources of Mockingbird with our patches, its scores and fonts, and our command file with the line ends of the Alto"
assertEquals "0" "${STATUS}" "build_mockingbird_pack builds the pack of the sources of Mockingbird to its pinned sha256"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/mockingbird-pack/files" | LC_ALL=C sort)" "$(downloadedUrls)" "build_mockingbird_pack downloads the files of Mockingbird from the archive of the Computer History Museum"
assertContains "$(cat "${SANDBOX}/par-diablo44-calls")" "-1 ${CACHE}/converted-disks/mesa6.dsk44 -e RealImpl.bcd. ${CACHE}/pack-files/RealImpl.bcd." "build_mockingbird_pack takes the reals from a Diablo 44 pack as one"

assertEachRow "straw-pack/files" "https://xeroxparcarchive\.computerhistory\.org/[^ ]+![0-9]+ [^ /]+ ${SHA256}" \
   "tools/straw-pack/files pins each file of Straw in the second PARC archive to a sha256, with its name"
assertNoRepeated "straw-pack/files" 2 "tools/straw-pack/files names nothing twice"
assertEachRow "straw-pack/pack" "straw-sources\.dsk44 ${SHA256}" "tools/straw-pack/pack pins the pack of the sources of Straw to a sha256"

rm -f "${RECORDED_DOWNLOADS}"
STATUS=0
runBuildStrawPack > /dev/null 2>&1 || STATUS=$?
assertEquals "$(fakeStrawPack)" "$(cat "${CACHE}/converted-disks/straw-sources.dsk44" 2>&1)" "build_straw_pack puts in a Diablo 44 pack with the OS the Mesa 6 compiler, the sources of Straw with our patches, its fonts and pages, and our modules and command file with the line ends of the Alto"
assertEquals "0" "${STATUS}" "build_straw_pack builds the pack of the sources of Straw to its pinned sha256"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/straw-pack/files" | LC_ALL=C sort)" "$(downloadedUrls)" "build_straw_pack downloads the files of Straw from the archive of the Computer History Museum"

assertEachRow "telesil-pack/files" "https://xeroxparcarchive\.computerhistory\.org/[^ ]+![0-9]+ [^ /]+ ${SHA256}" \
   "tools/telesil-pack/files pins each file of TeleSil in the second PARC archive to a sha256, with its name"
assertNoRepeated "telesil-pack/files" 2 "tools/telesil-pack/files names nothing twice"
assertEachRow "telesil-pack/pack" "telesil-sources\.dsk44 ${SHA256}" "tools/telesil-pack/pack pins the pack of the sources of TeleSil to a sha256"

rm -f "${RECORDED_DOWNLOADS}"
STATUS=0
runBuildTeleSilPack > /dev/null 2>&1 || STATUS=$?
assertEquals "$(fakeTeleSilPack)" "$(cat "${CACHE}/converted-disks/telesil-sources.dsk44" 2>&1)" "build_telesil_pack puts in a Diablo 44 pack with the OS the Mesa 6 compiler and its Pup package, the sources of TeleSil with our patches, the pictures of its dump, and our modules and command file with the line ends of the Alto"
assertEquals "0" "${STATUS}" "build_telesil_pack builds the pack of the sources of TeleSil to its pinned sha256"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/telesil-pack/files" | LC_ALL=C sort)" "$(downloadedUrls)" "build_telesil_pack downloads the files of TeleSil from the archive of the Computer History Museum"

assertEachRow "grapevine-pack/files" "https://xeroxparcarchive\.computerhistory\.org/[^ ]+![0-9]+ [^ /]+ ${SHA256}" \
   "tools/grapevine-pack/files pins the copydisk of the Grapevine server and the module of its first registry to a sha256 each, with their names"
assertEachRow "grapevine-pack/packs" "grapevine-(dp0|dp1|new-dp0|first-dp0)\.dsk ${SHA256}" "tools/grapevine-pack/packs pins the packs of the Grapevine servers to a sha256 each"
assertNoRepeated "grapevine-pack/packs" 1 "tools/grapevine-pack/packs names nothing twice"

installFakeCopydisks
rm -f "${SANDBOX}/par-calls" "${RECORDED_DOWNLOADS}"
STATUS=0
runBuildGrapevinePacks > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "build_grapevine_packs builds the packs of the Grapevine servers to their pinned sha256"
for GRAPEVINE_PACK in grapevine-dp0.dsk grapevine-dp1.dsk; do
   assertEquals "$(fakeGrapevinePack "${GRAPEVINE_PACK}")" "$(cat "${CACHE}/converted-disks/${GRAPEVINE_PACK}" 2>&1)" "build_grapevine_packs converts the copydisk of the server into ${GRAPEVINE_PACK}, as it was found"
done
assertEquals "$(fakeGrapevinePack grapevine-new-dp0.dsk)" "$(cat "${CACHE}/converted-disks/grapevine-new-dp0.dsk" 2>&1)" "build_grapevine_packs takes the registry and the queues of the used server out of a copy of its drive 0, for a new server"
assertEquals "$(fakeGrapevinePack grapevine-first-dp0.dsk)" "$(cat "${CACHE}/converted-disks/grapevine-first-dp0.dsk" 2>&1)" "build_grapevine_packs adds RegRestart.bcd to a copy of the drive 0 of a new server, so that the debugger can make the registry of the first one"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/grapevine-pack/files" | LC_ALL=C sort)" "$(downloadedUrls)" "build_grapevine_packs downloads the copydisk of the server and RegRestart.bcd from the archive of the Computer History Museum"
assertEquals "4" "$(ls "${CACHE}/converted-disks" | grep -c '^grapevine.*\.dsk$')" "build_grapevine_packs leaves four packs, as the drive 1 of a new server is that of the used one"

rm -rf "${DOWNLOADS}/grapevine" "${CACHE}"/converted-disks/grapevine*
cut -d ' ' -f 1 "${ROOT}/tools/grapevine-pack/files" > "${FAILING_URLS}"
STATUS=0
OUTPUT="$(runBuildGrapevinePacks 2>&1)" || STATUS=$?
rm -f "${FAILING_URLS}"
assertEquals "0" "${STATUS}" "build_grapevine_packs goes on without the packs of the servers when their copydisk cannot be downloaded"
assertContains "${OUTPUT}" "fetch-resources: leaving out the packs of Grapevine, which lack a file that could not be downloaded" "build_grapevine_packs says that it leaves them out"

assertEachRow "beads-pack/files" "https://xeroxparcarchive\.computerhistory\.org/[^ ]+![0-9]+_/[^ /]+ [^ /]+ ${SHA256}" \
   "tools/beads-pack/files pins each file of Beads in the second PARC archive to a sha256, with its name"
assertNoRepeated "beads-pack/files" 2 "tools/beads-pack/files names nothing twice"
assertEachRow "beads-pack/pack" "beads-sources\.dsk44 ${SHA256}" "tools/beads-pack/pack pins the pack of the sources of Beads to a sha256"

rm -f "${RECORDED_DOWNLOADS}" "${SANDBOX}/par-diablo44-calls"
STATUS=0
runBuildBeadsPack > /dev/null 2>&1 || STATUS=$?
assertEquals "$(fakeBeadsPack)" "$(cat "${CACHE}/converted-disks/beads-sources.dsk44" 2>&1)" "build_beads_pack puts in a Diablo 44 pack with the OS the Mesa 5 compiler, the sources of Beads with our patch, its drawings, and our command file with the line ends of the Alto"
assertEquals "0" "${STATUS}" "build_beads_pack builds the pack of the sources of Beads to its pinned sha256"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/beads-pack/files" | LC_ALL=C sort)" "$(downloadedUrls)" "build_beads_pack downloads the files of Beads from the archive of the Computer History Museum"
assertContains "$(cat "${SANDBOX}/par-diablo44-calls")" "-1 ${CACHE}/converted-disks/Mesa5-DP0.dsk44 -2 ${CACHE}/converted-disks/Mesa5-DP1.dsk44 -e Compiler.image. ${CACHE}/pack-files/Compiler.image." "build_beads_pack takes the Mesa 5 compiler from the two packs of its disk, whose files are on both"

PACK="${CACHE}/converted-disks/beads-sources.dsk44"
rm -rf "${ASSEMBLED_PACKS}" "${PACK}"
runBuildPackOnce beads > /dev/null 2>&1 || true
rm -f "${PACK}" "${SANDBOX}/par-diablo44-calls"
STATUS=0
runBuildPackOnce beads > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "build_pack_once goes on when it already has the pack"
assertEquals "$(fakeBeadsPack)" "$(cat "${PACK}" 2>&1)" "build_pack_once takes the pack that it built before"
assertMissing "${SANDBOX}/par-diablo44-calls" "build_pack_once does not build again a pack that it already has"
echo "damaged" | tee "${ASSEMBLED_PACKS}"/* > /dev/null
rm -f "${PACK}"
runBuildPackOnce beads > /dev/null 2>&1 || true
assertEquals "$(fakeBeadsPack)" "$(cat "${PACK}" 2>&1)" "build_pack_once builds again a pack whose kept copy is damaged"

assertEachRow "shazam-pack/files" "https://raw\.githubusercontent\.com/sumim/altorb/[0-9a-f]{40}/setup/[^ /]+ [^ /]+ ${SHA256}" \
   "tools/shazam-pack/files pins each file of altorb that SHAZAM needs to a commit and a sha256, with its name"
assertNoRepeated "shazam-pack/pack-files" 1 "tools/shazam-pack/pack-files names nothing twice"
assertEachRow "shazam-pack/pack" "shazam-sources\.dsk ${SHA256}" "tools/shazam-pack/pack pins the pack of the sources of SHAZAM to a sha256"

ANIMATION_PACK="${CACHE}/Contralto2/Contralto/Disks/animation.dsk"
echo "the pack of the animation Smalltalk" > "${ANIMATION_PACK}"
fakeAllDefinitions > "${SANDBOX}/ALLDEFS"
rm -f "${SANDBOX}/par-calls" "${RECORDED_DOWNLOADS}"
PACK="${CACHE}/converted-disks/shazam-sources.dsk"
STATUS=0
runBuildShazamPack > /dev/null 2>&1 || STATUS=$?
assertEquals "$(fakeShazamPack)" "$(cat "${PACK}" 2>&1)" "build_shazam_pack puts in a new Diablo 31 pack the files of the animation Smalltalk that SHAZAM needs, its virtual memory as new, the display source and the definitions that altorb corrects, the menu pictures, the movie of the pack of the Music System, and our command file with the line ends of the Alto, and prepares it for the OS of 1975"
assertEquals "0" "${STATUS}" "build_shazam_pack builds the pack of the sources of SHAZAM to its pinned sha256, though par finds the damaged file of the animation pack"
assertEquals "-1 ${PACK} -f -rw
-1 ${PACK} -b BOOT. -rw" "$(grep -E -- "^-1 ${PACK} -(f|b)" "${SANDBOX}/par-calls" 2>&1)" "build_shazam_pack formats the pack and makes it boot the OS of 1975"
assertEquals "the pack of the animation Smalltalk" "$(cat "${ANIMATION_PACK}")" "build_shazam_pack leaves the animation pack as it is"
assertEquals "$(cut -d ' ' -f 1 "${ROOT}/tools/shazam-pack/files" | LC_ALL=C sort)" "$(downloadedUrls)" "build_shazam_pack downloads from altorb the corrections of SHAZAM"

rm -f "${PACK}" "${DOWNLOADS}/shazam/shazamfix.sm"
grep " shazamfix\.sm " "${ROOT}/tools/shazam-pack/files" | cut -d ' ' -f 1 > "${FAILING_URLS}"
STATUS=0
OUTPUT="$(runBuildShazamPack 2>&1)" || STATUS=$?
assertEquals "0" "${STATUS}" "build_shazam_pack goes on when it could not download a file"
assertMissing "${PACK}" "build_shazam_pack leaves out the pack of SHAZAM when it could not download one of its files"
assertContains "${OUTPUT}" "fetch-resources: leaving out shazam-sources.dsk, which lacks a file that could not be downloaded" "build_shazam_pack says that it leaves out the pack"
rm -f "${FAILING_URLS}"

assertNoRepeated "simpulafns-pack/pack-files" 1 "tools/simpulafns-pack/pack-files names nothing twice"
assertEachRow "simpulafns-pack/pack" "simpulafns\.dsk ${SHA256}" "tools/simpulafns-pack/pack pins the pack of SIMPULAFNS to a sha256"
assertEquals "3" "$(grep -c '^-to ' "${ROOT}/tools/simpulafns-pack/simpulafns.txt.patch")" "tools/simpulafns-pack changes three lines of the listing of SIMPULAFNS"
assertEquals "$(grep '^-to ' "${ROOT}/tools/simpulafns-pack/simpulafns.txt.patch" | tr '|' ':' | cut -c 2-)" "$(grep '^+to ' "${ROOT}/tools/simpulafns-pack/simpulafns.txt.patch" | cut -c 2-)" "tools/simpulafns-pack changes in them only the bar, a colon in the Smalltalk-72 of 1975"

rm -f "${SANDBOX}/ALLDEFS" "${SANDBOX}/par-calls"
PACK="${CACHE}/converted-disks/simpulafns.dsk"
STATUS=0
runBuildSimpulafnsPack > /dev/null 2>&1 || STATUS=$?
assertEquals "$(fakeSimpulafnsPack)" "$(cat "${PACK}" 2>&1)" "build_simpulafns_pack puts in a new Diablo 31 pack the files of the animation pack that Smalltalk-72 needs, the listing of SIMPULAFNS with its three changes and the lines of the manual, both as Smalltalk-72 reads them, and prepares it for the OS of 1975"
assertEquals "0" "${STATUS}" "build_simpulafns_pack builds the pack of SIMPULAFNS to its pinned sha256"
assertEquals "the pack of the animation Smalltalk" "$(cat "${ANIMATION_PACK}")" "build_simpulafns_pack leaves the animation pack as it is"

assertNoRepeated "wopr-pack/our-files" 1 "tools/wopr-pack/our-files names nothing twice"
assertEachRow "wopr-pack/pack" "wopr-sources\.dsk ${SHA256}" "tools/wopr-pack/pack pins the pack of the sources of WOPR to a sha256"
assertEquals "$(cd "${ROOT}" && find bcpl/wopr -name '*.[acd]' | LC_ALL=C sort)" "$(grep '^bcpl/' "${ROOT}/tools/wopr-pack/our-files" | LC_ALL=C sort)" "tools/wopr-pack/our-files names every source of WOPR and of its tests"

PACK="${CACHE}/converted-disks/wopr-sources.dsk"
STATUS=0
runBuildWOPRPack > /dev/null 2>&1 || STATUS=$?
assertEquals "$(fakeWOPRPack)" "$(cat "${PACK}" 2>&1)" "build_wopr_pack puts on a copy of the pack with BCPL the symbols that its loader needs, the sources of WOPR and of its tests, and our command files, with the line ends of the Alto"
assertEquals "0" "${STATUS}" "build_wopr_pack builds the pack of the sources of WOPR to its pinned sha256"

rm -f "${PACK}" "${DOWNLOADS}/wopr/Sys.bk"
cut -d ' ' -f 1 "${ROOT}/tools/wopr-pack/files" > "${FAILING_URLS}"
STATUS=0
OUTPUT="$(runBuildWOPRPack 2>&1)" || STATUS=$?
rm -f "${FAILING_URLS}"
assertEquals "0" "${STATUS}" "build_wopr_pack goes on when it could not download a file"
assertMissing "${PACK}" "build_wopr_pack leaves out the pack of WOPR when it could not download the symbols"
assertContains "${OUTPUT}" "fetch-resources: leaving out wopr-sources.dsk, which lacks a file that could not be downloaded" "build_wopr_pack says that it leaves out the pack"

echo "${XMST76_URL}" > "${DIFFERENT_URLS}"
rm -rf "${RESTRICTED}/disks" "${CACHE}/placed-disks"
rm -f "${DOWNLOADS}/github/xmst76.dsk44"
STATUS=0
OUTPUT="$(runPlaceGitHubDisks 2>&1)" || STATUS=$?
assertEquals "0" "${STATUS}" "place_github_disks goes on when a disk does not have its pinned sha256"
assertMissing "${RESTRICTED}/disks/diablo/good/xmst76.dsk44" "place_github_disks does not place a disk that does not have its pinned sha256"
assertEquals "document at $(grep -F " spruce-server.dsk " "${ROOT}/tools/github-disks" | cut -d ' ' -f 1)" "$(cat "${RESTRICTED}/disks/diablo/good/spruce-server.dsk" 2>&1)" "place_github_disks places the disks after one that does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: ${XMST76_URL} does not have the pinned sha256 $(grep -F " xmst76.dsk44 " "${SANDBOX}/tools/github-disks" | cut -d ' ' -f 3)" "place_github_disks names the disk that does not have its pinned sha256"
rm -f "${DIFFERENT_URLS}"

mkdir -p "${ASSEMBLED_PACKS}"
echo "a pack" > "${ASSEMBLED_PACKS}/its-sha256"
runMainWithoutMirrors > /dev/null 2>&1 || true
assertEquals "a pack" "$(cat "${ASSEMBLED_PACKS}/its-sha256" 2>&1)" "fetch-resources keeps the packs that it assembled for the next run"
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || true
assertMissing "${ASSEMBLED_PACKS}/its-sha256" "fetch-resources --write-manifest assembles every pack again, so that the manifest comes from the recipes as they are now"
rm -f "${SANDBOX}/pack-steps"

mkdir -p "${INSTALLED}/screenshots"
echo "a screenshot the user saved" > "${INSTALLED}/screenshots/games.png"
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || true
assertEquals "repair_packs
assemble_program_packs" "$(cat "${SANDBOX}/pack-steps" 2>&1)" "main repairs the packs before it assembles the ones that start from them"
assertEquals "gypsy tex mockingbird straw telesil beads shazam simpulafns wopr" "$(head -9 "${SANDBOX}/packs-built-once" 2>&1 | tr '\n' ' ' | sed 's/ $//')" "main builds only once each pack that takes long to build"
assertEquals "a screenshot the user saved" "$(cat "${INSTALLED}/screenshots/games.png" 2>&1)" "fetch-resources keeps the run screenshots in restricted/screenshots/: it does not fetch them, the user saves them"
assertEquals "0" "$(grep -c " restricted/screenshots/" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the run screenshots, which differ on each computer"

mkdir -p "${INSTALLED}/backgrounds"
echo "an image the user prepared" > "${INSTALLED}/backgrounds/byte-1981-08.jpg"
mkdir -p "${INSTALLED}/snapshots"
echo "a room, as it was" > "${INSTALLED}/snapshots/time-server.snapshot"
mkdir -p "${INSTALLED}/preservation/byte"
echo "a magazine the user preserved" > "${INSTALLED}/preservation/byte/BYTE April 1982.pdf"
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || true
assertEquals "a magazine the user preserved" "$(cat "${INSTALLED}/preservation/byte/BYTE April 1982.pdf" 2>&1)" "fetch-resources keeps the preservation downloads in restricted/preservation/: fetch-preservation fetches them"
assertEquals "0" "$(grep -c " restricted/preservation/" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the preservation downloads, which fetch-preservation verifies"
assertEquals "an image the user prepared" "$(cat "${INSTALLED}/backgrounds/byte-1981-08.jpg" 2>&1)" "fetch-resources keeps the images of restricted/backgrounds/, which the user prepares and nothing fetches"
assertEquals "0" "$(grep -c " restricted/backgrounds/" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the images of restricted/backgrounds/"
assertEquals "a room, as it was" "$(cat "${INSTALLED}/snapshots/time-server.snapshot" 2>&1)" "fetch-resources keeps the snapshots of restricted/snapshots/, which are made by hand and nothing fetches"
assertEquals "0" "$(grep -c " restricted/snapshots/" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the snapshots of restricted/snapshots/"

mkdir -p "${RESTRICTED}/chm"
echo "a disk with a space in its name" > "${RESTRICTED}/chm/Alto Disk.dsk"
runWriteManifest > /dev/null 2>&1 || true
assertContains "$(cat "${MANIFEST}" 2>&1)" "$(echo "a disk with a space in its name" | shasum -a 256 | cut -d ' ' -f 1)  restricted/chm/Alto Disk.dsk" "fetch-resources --write-manifest records a file with a space in its path"

rm -rf "${RESTRICTED}"
mkdir -p "${INSTALLED}/chm" "${RESTRICTED}/microcode" "${SANDBOX}/resources/.cache/next/gpl"
echo "a disk Finder shows" > "${INSTALLED}/chm/xmsmall.dsk"
installFinderWritingWhileRemoving
runInstallNextResourcesWhileFinderWrites > /dev/null 2>&1 && status=0 || status=$?
assertEquals "0" "${status}" "fetch-resources goes on when Finder writes a .DS_Store in a folder it is removing"
assertMissing "${INSTALLED}/chm" "fetch-resources removes a folder that it no longer fetches"
assertMissing "${REPLACED}" "fetch-resources removes the resources it replaced, though Finder wrote a .DS_Store in them while it was removing them"

FETCHED_DISKS="${SANDBOX}/disks-of-this-fetch"
mkdir -p "${FETCHED_DISKS}"
echo "Smalltalk-76" > "${FETCHED_DISKS}/xmst76.dsk44"
echo "games" > "${FETCHED_DISKS}/games.dsk"
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || true
OUTPUT="$(runMainWithoutMirrors 2>&1)" || true
assertEquals "Smalltalk-76" "$(cat "${SANDBOX}/disk-while-fetching" 2>&1)" "fetch-resources leaves the disks in restricted/ while it prepares the next ones, so that an app built meanwhile has them"
assertEquals "Smalltalk-76" "$(cat "${INSTALLED}/disks/xmst76.dsk44" 2>&1)" "fetch-resources installs in restricted/ the disks it prepared"
assertContains "${OUTPUT}" "fetch-resources: downloaded nothing: everything was already in resources/.cache" "fetch-resources says that it downloaded nothing when everything was already downloaded"
assertContains "${OUTPUT}" "fetch-resources: changed nothing in resources" "fetch-resources says that nothing changed when it prepared the same files"

echo "${SPRUCE_URL}" > "${FAILING_URLS}"
rm -rf "${INSTALLED}" "${DOWNLOADS}/github/spruce-server.dsk"
STATUS=0
OUTPUT="$(runMainWithoutMirrors 2>&1)" || STATUS=$?
assertFails "${STATUS}" "fetch-resources fails when it could not download everything"
assertEquals "Smalltalk-76" "$(cat "${INSTALLED}/disks/xmst76.dsk44" 2>&1)" "fetch-resources installs the disks it has when it could not download another"
assertEquals "fetch-resources: could not get ${SPRUCE_URL}
fetch-resources: left out restricted/${SPRUCE}
fetch-resources: installed everything else: run ./fetch-resources.sh again to get what is left out" "$(tail -3 <<< "${OUTPUT}")" "fetch-resources ends saying what it could not download, which files it left out, and to run it again"

MANIFEST_OF_ALL="$(cat "${MANIFEST}")"
STATUS=0
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || STATUS=$?
assertFails "${STATUS}" "fetch-resources --write-manifest fails when it could not download everything"
assertEquals "${MANIFEST_OF_ALL}" "$(cat "${MANIFEST}")" "fetch-resources --write-manifest leaves the manifest as it was when it could not download everything"

rm -f "${FAILING_URLS}"
runMainWithoutMirrors > /dev/null 2>&1 && STATUS=0 || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-resources, run again, succeeds once the site answers"
echo "${SPRUCE_URL}" > "${FAILING_URLS}"
rm -f "${DOWNLOADS}/github/spruce-server.dsk"
OUTPUT="$(runMainWithoutMirrors 2>&1)" && STATUS=0 || STATUS=$?
assertEquals "document at ${SPRUCE_URL}" "$(cat "${INSTALLED}/${SPRUCE}" 2>&1)" "fetch-resources keeps the file it installed before when it could not download it again"
assertEquals "0" "${STATUS}" "fetch-resources succeeds when it could not download again a file it had installed"
rm -f "${DOWNLOADS}/github/spruce-server.dsk"
echo "an older pack" > "${INSTALLED}/${SPRUCE}"
runMainWithoutMirrors > /dev/null 2>&1 || true
assertMissing "${INSTALLED}/${SPRUCE}" "fetch-resources does not keep an installed file that differs from the manifest"
echo "a changed disk" > "${FETCHED_DISKS}/xmst76.dsk44"
OUTPUT="$(runMainWithoutMirrors 2>&1)" && STATUS=0 || STATUS=$?
assertEquals "Smalltalk-76" "$(cat "${INSTALLED}/disks/xmst76.dsk44" 2>&1)" "fetch-resources installs nothing when a file it prepared differs from the manifest, though it could not download another"
echo "Smalltalk-76" > "${FETCHED_DISKS}/xmst76.dsk44"
rm -f "${FAILING_URLS}"
runMainWithoutMirrors > /dev/null 2>&1 || true

rm -f "${FETCHED_DISKS}/games.dsk" "${DOWNLOADS}/github/spruce-server.dsk"
echo "Smalltalk-76, resumed" > "${FETCHED_DISKS}/xmst76.dsk44"
echo "Laurel" > "${FETCHED_DISKS}/laurel mail.dsk"
OUTPUT="$(runMainWithoutMirrors 2>&1)" && STATUS=0 || STATUS=$?
assertFails "${STATUS}" "fetch-resources fails when the disks it prepared differ from the manifest"
assertEquals "Smalltalk-76" "$(cat "${INSTALLED}/disks/xmst76.dsk44" 2>&1)" "fetch-resources leaves restricted/ as it was when the files it prepared differ from the manifest"

rm -f "${DOWNLOADS}/github/spruce-server.dsk"
installDiffQuotingNamesWithSpaces
OUTPUT="$(runMainWithoutMirrors --write-manifest 2>&1)" || true
rm -f "${FAKE_BIN}/diff"
assertContains "${OUTPUT}" "fetch-resources: downloaded ${SPRUCE_URL}" "fetch-resources ends saying what it downloaded"
assertEquals "fetch-resources: changed restricted/disks/xmst76.dsk44
fetch-resources: new restricted/disks/laurel mail.dsk
fetch-resources: removed restricted/disks/games.dsk" "$(grep -E "^fetch-resources: (new|changed|removed) " <<< "${OUTPUT}" | LC_ALL=C sort)" "fetch-resources ends saying which files are new, changed or removed, and not the ones that the user keeps in restricted/, also with a diff that quotes the names with spaces"
assertMissing "${INSTALLED}/disks/games.dsk" "fetch-resources removes a disk that it no longer places"

mkdir -p "${INSTALLED}/disks/trident"
echo "the pack of Ivy" > "${INSTALLED}/disks/trident/ivy.dsk300"
echo "the pack of Indigo" > "${INSTALLED}/disks/trident/indigo.dsk300"
mkdir -p "${INSTALLED}/disks/diablo"
echo "the pack of TeX" > "${INSTALLED}/disks/diablo/tex.dsk44"
echo "the pack of Mockingbird" > "${INSTALLED}/disks/diablo/mockingbird.dsk44"
echo "the pack of Straw" > "${INSTALLED}/disks/diablo/straw.dsk44"
echo "the pack of Beads" > "${INSTALLED}/disks/diablo/beads.dsk44"
echo "the pack of SHAZAM" > "${INSTALLED}/disks/diablo/shazam.dsk"
echo "the pack of Poplar" > "${INSTALLED}/disks/diablo/poplar.dsk44"
echo "the pack of TeleSil" > "${INSTALLED}/disks/diablo/telesil.dsk44"
echo "the pack of BOUNCE" > "${INSTALLED}/disks/diablo/bounce.dsk"
echo "the pack of WOPR" > "${INSTALLED}/disks/diablo/wopr.dsk"
echo "the pack of Ivy, compressed" > "${INSTALLED}/disks/trident/ivy.dsk300.gz"
OUTPUT="$(runMainWithoutMirrors --write-manifest 2>&1)" || true
assertEquals "the pack of Ivy" "$(cat "${INSTALLED}/disks/trident/ivy.dsk300" 2>&1)" "fetch-resources keeps the pack of Ivy, which build-ivy-pack builds and nothing fetches"
assertEquals "the pack of Indigo" "$(cat "${INSTALLED}/disks/trident/indigo.dsk300" 2>&1)" "fetch-resources keeps the pack of Indigo, which build-indigo-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "indigo.dsk300" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of Indigo, which each computer builds"
assertEquals "the pack of TeX" "$(cat "${INSTALLED}/disks/diablo/tex.dsk44" 2>&1)" "fetch-resources keeps the pack of TeX, which build-tex-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "tex.dsk44" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of TeX, which each computer builds"
assertEquals "the pack of Mockingbird" "$(cat "${INSTALLED}/disks/diablo/mockingbird.dsk44" 2>&1)" "fetch-resources keeps the pack of Mockingbird, which build-mockingbird-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "mockingbird.dsk44" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of Mockingbird, which each computer builds"
assertEquals "the pack of Straw" "$(cat "${INSTALLED}/disks/diablo/straw.dsk44" 2>&1)" "fetch-resources keeps the pack of Straw, which build-straw-pack builds and nothing fetches"
assertEquals "the pack of Beads" "$(cat "${INSTALLED}/disks/diablo/beads.dsk44" 2>&1)" "fetch-resources keeps the pack of Beads, which build-beads-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "straw.dsk44" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of Straw, which each computer builds"
assertEquals "0" "$(grep -c "beads.dsk44" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of Beads, which each computer builds"
assertEquals "the pack of SHAZAM" "$(cat "${INSTALLED}/disks/diablo/shazam.dsk" 2>&1)" "fetch-resources keeps the pack of SHAZAM, which build-shazam-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "shazam.dsk" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of SHAZAM, which each computer builds"
assertEquals "the pack of Poplar" "$(cat "${INSTALLED}/disks/diablo/poplar.dsk44" 2>&1)" "fetch-resources keeps the pack of Poplar, which build-poplar-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "poplar.dsk44" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of Poplar, which each computer builds"
assertEquals "the pack of TeleSil" "$(cat "${INSTALLED}/disks/diablo/telesil.dsk44" 2>&1)" "fetch-resources keeps the pack of TeleSil, which build-telesil-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "telesil.dsk44" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of TeleSil, which each computer builds"
assertEquals "the pack of BOUNCE" "$(cat "${INSTALLED}/disks/diablo/bounce.dsk" 2>&1)" "fetch-resources keeps the pack of BOUNCE, which build-bounce-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "bounce.dsk" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of BOUNCE, which each computer builds"
assertEquals "the pack of WOPR" "$(cat "${INSTALLED}/disks/diablo/wopr.dsk" 2>&1)" "fetch-resources keeps the pack of WOPR, which build-wopr-pack builds and nothing fetches"
assertEquals "0" "$(grep -c "wopr.dsk" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of WOPR, which each computer builds"
assertMissing "${INSTALLED}/disks/trident/ivy.dsk300.gz" "fetch-resources removes the compressed copy of the pack of Ivy that serve-wasm used to write"
assertEquals "0" "$(grep -c "ivy.dsk300" "${MANIFEST}" 2>&1)" "fetch-resources --write-manifest leaves out the pack of Ivy, which each computer builds"
assertEquals "fetch-resources: removed restricted/disks/trident/ivy.dsk300.gz" "$(grep "ivy.dsk300" <<< "${OUTPUT}")" "fetch-resources says that it removed that copy, and not the pack of Ivy"
OUTPUT="$(runMainWithoutMirrors --write-manifest 2>&1)" || true
assertContains "${OUTPUT}" "fetch-resources: changed nothing in resources" "fetch-resources says that nothing changed when only the pack of Ivy is not a download"

DOCUMENTS="${INSTALLED}/preservation/schematics-manuals/bitsavers/pdf"
mkdir -p "${INSTALLED}/bitsavers/schematics" "${INSTALLED}/bitsavers/manuals" "${DOCUMENTS}"
echo "a schematic" > "${INSTALLED}/bitsavers/schematics/Tricon.pdf"
echo "a manual" > "${INSTALLED}/bitsavers/manuals/AltoHWRef.part1.pdf"
echo "a manual downloaded before" > "${INSTALLED}/bitsavers/manuals/AltoHWRef.part2.pdf"
echo "a manual downloaded by fetch-documentation" > "${DOCUMENTS}/AltoHWRef.part2.pdf"
bash -c 'source "$1"; move_documents_to_preservation' moveDocuments "${SANDBOX}/tools/fetch-resources.sh" > /dev/null
assertMissing "${INSTALLED}/bitsavers/schematics" "move_documents_to_preservation removes the folder it empties, so that fetch-resources does not say that it removed the schematics"
OUTPUT="$(runMainWithoutMirrors 2>&1)" || true
assertEquals "a schematic" "$(cat "${DOCUMENTS}/schematics/Tricon.pdf" 2>&1)" "fetch-resources moves the schematics it used to download to where fetch-documentation keeps them"
assertEquals "a manual" "$(cat "${DOCUMENTS}/AltoHWRef.part1.pdf" 2>&1)" "fetch-resources moves the manuals it used to download to where fetch-documentation keeps them"
assertEquals "a manual downloaded by fetch-documentation" "$(cat "${DOCUMENTS}/AltoHWRef.part2.pdf")" "fetch-resources does not replace a document that fetch-documentation already downloaded"
assertMissing "${INSTALLED}/bitsavers/schematics" "fetch-resources leaves no schematics in their old folder"
assertContains "${OUTPUT}" "fetch-resources: moved the schematics and manuals to resources/restricted/preservation/schematics-manuals" "fetch-resources says where it moved the documents"

PINNED_REPOSITORY="${SANDBOX}/pinned-repository"
PINNED_COMMIT="$(installPinnedRepository "${PINNED_REPOSITORY}")"
CHECKOUT="${SANDBOX}/resources/.cache/Contralto2"
runFetchRepository "file://${PINNED_REPOSITORY}" "${PINNED_COMMIT}" "${CHECKOUT}" > /dev/null 2>&1 || true
echo "a local patch" > "${CHECKOUT}/CPU.cs"
echo "a file the patch added" > "${CHECKOUT}/Patched.cs"
runFetchRepository "file://${PINNED_REPOSITORY}" "${PINNED_COMMIT}" "${CHECKOUT}" > /dev/null 2>&1 || true
assertEquals "the pinned source" "$(cat "${CHECKOUT}/CPU.cs" 2>&1)" "fetch_repository restores a checkout at its pinned commit whose files were changed by hand"
assertMissing "${CHECKOUT}/Patched.cs" "fetch_repository removes the files added by hand to a checkout at its pinned commit"

mkdir -p "${SANDBOX}/tree-to-copy/microcode"
echo "microcode" > "${SANDBOX}/tree-to-copy/microcode/AltoIICode3.mu"
installSystemThatClones Darwin
runCopyTree > /dev/null 2>&1 || true
assertEquals "microcode" "$(cat "${SANDBOX}/copied-tree/microcode/AltoIICode3.mu" 2>&1)" "copy_tree copies a folder on a Mac"
assertEquals "-R ${SANDBOX}/tree-to-copy/. ${SANDBOX}/copied-tree/" "$(cat "${SANDBOX}/clones" 2>&1)" "copy_tree clones the files on a Mac, which takes no time and no room"
touch "${SANDBOX}/cannot-clone"
STATUS=0
runCopyTree > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "copy_tree goes on when the disk of the Mac cannot clone"
assertEquals "microcode" "$(cat "${SANDBOX}/copied-tree/microcode/AltoIICode3.mu" 2>&1)" "copy_tree copies the files when the disk of the Mac cannot clone them"
rm -f "${SANDBOX}/cannot-clone"
installSystemThatClones Linux
runCopyTree > /dev/null 2>&1 || true
assertEquals "microcode" "$(cat "${SANDBOX}/copied-tree/microcode/AltoIICode3.mu" 2>&1)" "copy_tree copies a folder on Linux"
assertMissing "${SANDBOX}/clones" "copy_tree does not ask the cp of Linux for a clone, which it writes another way"

installFakeMirrors
runPlaceMirrors > /dev/null 2>&1 || true
assertEquals "the Ethernet boot files of 11 games" "$(cat "${RESTRICTED}/bitsavers/Alto_Netboot_Files.zip" 2>&1)" "place_mirrors places the bitsavers Alto_Netboot_Files.zip in restricted/bitsavers"
assertContains "$(cat "${ROOT}/resources/MANIFEST.sha256")" "92bba1fbaab054990e92190f3390f1dd065b08e2bf5c2ab471c3a2f16c8f9fa2  restricted/bitsavers/Alto_Netboot_Files.zip" "resources/MANIFEST.sha256 records the bitsavers Alto_Netboot_Files.zip"

[ "${FAILURES}" -eq 0 ]
