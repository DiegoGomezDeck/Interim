#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
RECORDED_DOWNLOADS="${SANDBOX}/downloads"
FAILING_URLS="${SANDBOX}/failing-urls"
DIFFERENT_URLS="${SANDBOX}/different-urls"
INSTALLED="${SANDBOX}/resources/restricted"
RESTRICTED="${SANDBOX}/resources/.cache/next/restricted"
REPLACED="${SANDBOX}/resources/.cache/replaced"
DOWNLOADS="${SANDBOX}/resources/.cache/downloads"
MANIFEST="${SANDBOX}/resources/MANIFEST.sha256"
FAILURES=0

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
   cp "${ROOT}/tools/fetch-resources.sh" "${SANDBOX}/tools/"
   cp -R "${ROOT}/tools/gateway-pack" "${SANDBOX}/tools/"
   while read -r url path sha1; do
      echo "${url} ${path} $(echo "document at ${url}" | shasum -a 1 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/bitsavers-documents" > "${SANDBOX}/tools/bitsavers-documents"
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
   while read -r name sha256 os_disk copydisk drives; do
      echo "${name} $(fake14SectorPack "${os_disk}" "${copydisk}" "${drives}" | shasum -a 256 | cut -d ' ' -f 1) ${os_disk} ${copydisk} ${drives}"
   done < "${ROOT}/tools/chm-14-sector-copydisks" > "${SANDBOX}/tools/chm-14-sector-copydisks"
   touch "${SANDBOX}/tools/chm-copydisk-orphan-pages"
   cat > "${SANDBOX}/tools/split-two-drive-copydisk" <<'SCRIPT'
#!/bin/bash
echo "drive 0 of $(cat "$1")" > "$2"
echo "drive 1 of $(cat "$1")" > "$3"
SCRIPT
   chmod +x "${SANDBOX}/tools/split-two-drive-copydisk"
}

fakeBootFilePack() {
   local os_disk="$1" os_file boot_file name
   shift
   echo converted
   for os_file in Sys.Boot. Executive.Run. SysFont.Al. Swat. Swatee. SYS.ERRORS. user.cm.; do
      echo "${os_file} from ${os_file} of ${SANDBOX}/resources/.cache/alto_files/${os_disk}"
   done
   echo converted
   for boot_file in "$@"; do
      name="$(basename "${boot_file}")"
      name="${name%!*}"
      if [[ "${boot_file}" == *=* ]]; then
         name="${boot_file#*=}"
      fi
      echo "${name#*:}. from $(fakePackFile "${boot_file%%=*}")"
   done
}

fakePackFile() {
   local source="$1"
   if [[ "${source}" == *.zip:* ]]; then
      echo "${source#*:} of ${source%%:*}"
      return
   fi
   if [[ "${source}" == *.dsk:* ]]; then
      echo "${source#*:}. of ${SANDBOX}/resources/.cache/converted-disks/${source%%:*}"
      return
   fi
   if [[ "${source}" == tools/* ]]; then
      tr '\n' '\r' < "${SANDBOX}/${source}"
      echo
      return
   fi
   echo "copydisk ${source}"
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
   echo "\$5 from \$(cat "\$4")" >> "\$2"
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
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; convert_copydisks; assemble_boot_file_packs' runAssembleBootFilePacks "${SANDBOX}/tools/fetch-resources.sh"
}

runCopy14SectorCopydisks() {
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; convert_copydisks; copy_14_sector_copydisks' runCopy14SectorCopydisks "${SANDBOX}/tools/fetch-resources.sh"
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

runPlaceBitsaversDocuments() {
   rm -f "${RECORDED_DOWNLOADS}"
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; place_bitsavers_documents' runPlaceBitsaversDocuments "${SANDBOX}/tools/fetch-resources.sh"
}

runPlaceMirrors() {
   bash -c 'source "$1"; place_mirrors' runPlaceMirrors "${SANDBOX}/tools/fetch-resources.sh"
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
      }
      build_par() { :; }
      convert_copydisks() { :; }
      assemble_boot_file_packs() { :; }
      copy_14_sector_copydisks() { :; }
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

report() {
   local passed="$1" test="$2" detail="$3"
   if [ "${passed}" == "yes" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "   ${detail}"
      FAILURES=$((FAILURES + 1))
   fi
}

assertEquals() {
   local actual="$1" expected="$2" test="$3"
   if [ "${actual}" == "${expected}" ]; then
      report yes "${test}" ""
   else
      report no "${test}" "expected \"${expected}\", got \"${actual}\""
   fi
}

assertFails() {
   local status="$1" test="$2"
   if [ "${status}" -ne 0 ]; then
      report yes "${test}" ""
   else
      report no "${test}" "expected a failure, got status 0"
   fi
}

assertMissing() {
   local file="$1" test="$2"
   if [ ! -e "${file}" ]; then
      report yes "${test}" ""
   else
      report no "${test}" "expected no ${file}"
   fi
}

assertContains() {
   local text="$1" expected="$2" test="$3"
   if grep -qxF -- "${expected}" <<< "${text}"; then
      report yes "${test}" ""
   else
      report no "${test}" "expected the line \"${expected}\" in: ${text}"
   fi
}

assertPlaced() {
   local path="$1" url="$2" test="$3"
   assertEquals "$(cat "${RESTRICTED}/${path}" 2>&1)" "document at ${url}" "${test}"
}

documentUrl() {
   grep -F "/$1 " <<< "${EXPECTED_DOCUMENTS}" | cut -d ' ' -f 1
}

downloadedUrls() {
   cut -d ' ' -f 1 "${RECORDED_DOWNLOADS}" 2>/dev/null | LC_ALL=C sort
}

EXPECTED_DOCUMENTS="https://archive.org/download/bitsavers_xeroxaltoskControlMay78_2798626/216389H_Disk_Control_May78.pdf bitsavers/schematics/216389H_Disk_Control_May78.pdf d7d30e8c95394e4edf7a9e16d14129017ee6aaab
https://archive.org/download/bitsavers_xeroxaltoskControlOct76_2585480/216389D_Disk_Control_Oct76.pdf bitsavers/schematics/216389D_Disk_Control_Oct76.pdf 301b39f0e43a458979d13fce742b3f1f5aa618be
https://archive.org/download/bitsavers_xeroxaltoi_5789583/Tricon.pdf bitsavers/schematics/Tricon.pdf f69d2acc7151bdc12bb872c9ccf9a5ac0f1a783d
https://archive.org/download/bitsavers_xeroxaltostSchem1978_18619276/AltoIIMaintSchem_1978.pdf bitsavers/schematics/AltoIIMaintSchem_1978.pdf 92bb9c6b8deffeabd3f4748c11bf73f1185fb136
https://archive.org/download/bitsavers_xeroxaltosMSchematics_11599454/AltoII_nonXM_Schematics.pdf bitsavers/schematics/AltoII_nonXM_Schematics.pdf d6aec6421cb60df7d475a3d05560e63cb239b79d
https://archive.org/download/bitsavers_xeroxaltosXM_2496125/216645B_AIM_XM.pdf bitsavers/schematics/216645B_AIM_XM.pdf cd49d47c48d05eefb7862d6b7122fd7a8d4d4b3a
https://archive.org/download/bitsavers_xeroxaltosMXM_2479946/216643A_CRAM_XM.pdf bitsavers/schematics/216643A_CRAM_XM.pdf ee2604514e0e7147ea9e98d650f2db0de05fd90e
https://archive.org/download/bitsavers_xeroxaltosMControl_2065717/216642A_2K_XM_Control.pdf bitsavers/schematics/216642A_2K_XM_Control.pdf b5e65057fe52b0c6676d82082a219428fe8e009b
https://archive.org/download/bitsavers_xeroxaltosMControl_1724439/216695A_1K_XM_Control.pdf bitsavers/schematics/216695A_1K_XM_Control.pdf c59b7aa6c602c699b652a6e3f63f359537679c02
https://archive.org/download/bitsavers_xeroxaltosXM_2204073/217115A_DIM_XM.pdf bitsavers/schematics/217115A_DIM_XM.pdf d78c2dfcf31080f0ac9e8f4ae1dbc3214ae631a0
https://archive.org/download/bitsavers_xeroxaltos2K_996639/218094A_CTL2K.pdf bitsavers/schematics/218094A_CTL2K.pdf 8bab92ce2647f42fbca13d4286f5c3c28acf39fd
https://archive.org/download/bitsavers_xeroxaltos3K_954307/218094B_CTL3K.pdf bitsavers/schematics/218094B_CTL3K.pdf 3bfb3af5cbc06bf432d4c926580197391d6aa80b
https://archive.org/download/bitsavers_xeroxaltosRAMMar80_1381933/217812C_3kCRAM_Mar80.pdf bitsavers/schematics/217812C_3kCRAM_Mar80.pdf a5fe64b4b174fb3b4a6d81bccb5cf03598532bda
https://archive.org/download/bitsavers_xeroxaltosM3K_1233336/217812E_CRAM3K.pdf bitsavers/schematics/217812E_CRAM3K.pdf 13c52d9e8830482b4ce9b8b2662b07dc57bc297b
https://archive.org/download/bitsavers_xeroxaltoAg76_5083383/Alto_Hardware_Manual_Aug76.pdf bitsavers/manuals/Alto_Hardware_Manual_Aug76.pdf 3d51000d3e4b743a5010574581ef7ad58e9d4884
https://archive.org/download/bitsavers_xeroxaltomeManualMay79_6571329/Alto_Hardware_Manual_May79.pdf bitsavers/manuals/Alto_Hardware_Manual_May79.pdf dcbee680681c4fb74b00e8bc37aa12de79daa4fb
https://archive.org/download/bitsavers_xeroxaltoA_3443752/AltoHWRef.part1.pdf bitsavers/manuals/AltoHWRef.part1.pdf f0ff40a4665a54787a54bf365db9900e37c1bef1
https://archive.org/download/bitsavers_xeroxaltoA_3589290/AltoHWRef.part2.pdf bitsavers/manuals/AltoHWRef.part2.pdf 8398a88f3cfe6228e18ef4b11614d78ba4a47eac"
EXPECTED_URLS="$(cut -d ' ' -f 1 <<< "${EXPECTED_DOCUMENTS}" | LC_ALL=C sort)"

assertEquals "$(cat "${ROOT}/tools/bitsavers-documents")" "${EXPECTED_DOCUMENTS}" "tools/bitsavers-documents pins the sha1 that archive.org gives for each document"

installRecordingCurl
installSandboxedScript

runPlaceBitsaversDocuments > /dev/null
assertEquals "$(downloadedUrls)" "${EXPECTED_URLS}" "place_bitsavers_documents downloads the pinned schematics and Hardware Manuals from the archive.org mirror of bitsavers"
assertContains "$(cat "${RECORDED_DOWNLOADS}")" "$(documentUrl 216389H_Disk_Control_May78.pdf) -f -s -S -L --retry 3 --retry-delay 5" "place_bitsavers_documents fails on HTTP errors, follows redirects and retries"
while read -r url path sha1; do
   assertPlaced "${path}" "${url}" "place_bitsavers_documents places $(basename "${path}") in restricted/$(dirname "${path}")"
done <<< "${EXPECTED_DOCUMENTS}"

rm -rf "${RESTRICTED}"
runPlaceBitsaversDocuments > /dev/null
assertEquals "$(downloadedUrls)" "" "place_bitsavers_documents does not download again the documents it already downloaded"
assertPlaced "bitsavers/schematics/AltoIIMaintSchem_1978.pdf" "$(documentUrl AltoIIMaintSchem_1978.pdf)" "place_bitsavers_documents places the documents it already downloaded"

FAILING_URL="$(documentUrl 216389H_Disk_Control_May78.pdf)"
echo "${FAILING_URL}" > "${FAILING_URLS}"
rm -f "${DOWNLOADS}/bitsavers/schematics/216389H_Disk_Control_May78.pdf"
STATUS=0
OUTPUT="$(runPlaceBitsaversDocuments 2>&1)" || STATUS=$?
assertFails "${STATUS}" "place_bitsavers_documents fails when a download fails"
assertContains "${OUTPUT}" "fetch-resources: could not download ${FAILING_URL}" "place_bitsavers_documents names the URL it could not download"
assertMissing "${DOWNLOADS}/bitsavers/schematics/216389H_Disk_Control_May78.pdf" "place_bitsavers_documents keeps no part of a failed download, so the next run downloads it again"
rm -f "${FAILING_URLS}"

DIFFERENT_URL="$(documentUrl 216389D_Disk_Control_Oct76.pdf)"
DIFFERENT_SHA1="$(grep -F "${DIFFERENT_URL} " "${SANDBOX}/tools/bitsavers-documents" | cut -d ' ' -f 3)"
echo "${DIFFERENT_URL}" > "${DIFFERENT_URLS}"
rm -f "${DOWNLOADS}/bitsavers/schematics/216389D_Disk_Control_Oct76.pdf"
STATUS=0
OUTPUT="$(runPlaceBitsaversDocuments 2>&1)" || STATUS=$?
assertFails "${STATUS}" "place_bitsavers_documents fails when a downloaded document does not have its pinned sha1"
assertContains "${OUTPUT}" "fetch-resources: ${DIFFERENT_URL} does not have the pinned sha1 ${DIFFERENT_SHA1}" "place_bitsavers_documents names the document that does not have its pinned sha1"
assertMissing "${DOWNLOADS}/bitsavers/schematics/216389D_Disk_Control_Oct76.pdf" "place_bitsavers_documents keeps nothing of a document that does not have its pinned sha1"
assertMissing "${DOWNLOADS}/bitsavers/schematics/216389D_Disk_Control_Oct76.pdf.part" "place_bitsavers_documents keeps no part of a document that does not have its pinned sha1"
rm -f "${DIFFERENT_URLS}"

MAINTENANCE_SCHEMATICS_DIGEST="$(shasum -a 256 < "${DOWNLOADS}/bitsavers/schematics/AltoIIMaintSchem_1978.pdf" | cut -d ' ' -f 1)"
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || true
assertContains "$(cat "${MANIFEST}" 2>&1)" "${MAINTENANCE_SCHEMATICS_DIGEST}  restricted/bitsavers/schematics/AltoIIMaintSchem_1978.pdf" "fetch-resources --write-manifest records the bitsavers documents"

STATUS=0
runMainWithoutMirrors > /dev/null 2>&1 || STATUS=$?
assertEquals "${STATUS}" "0" "fetch-resources verifies the bitsavers documents it recorded"

echo "a different scan" > "${DOWNLOADS}/bitsavers/schematics/AltoIIMaintSchem_1978.pdf"
STATUS=0
runMainWithoutMirrors > /dev/null 2>&1 || STATUS=$?
assertFails "${STATUS}" "fetch-resources fails when a bitsavers document differs from the manifest"

EXPECTED_GITHUB_DISKS="https://raw.githubusercontent.com/livingcomputermuseum/ContrAlto/9d1cd933382458c38ab19830fcf66efb6d4fc5bf/Contralto/Disk/xmst76.dsk44 xmst76.dsk44 cfb9562a73b6ba084bde2b7571caf791f5f61dbf42ce58fff1ceb6eebe1f38cd
https://raw.githubusercontent.com/livingcomputermuseum/ContrAlto/9d1cd933382458c38ab19830fcf66efb6d4fc5bf/Contralto/Disk/diablo44-blank.dsk44 diablo44-blank.dsk44 4956a76ccc61b020e78bbfdf19dce72fb5a9b7c516c307fefed143564858a338
https://raw.githubusercontent.com/jdersch/Contralto2/158729572672b2c39f45021a352ae6a5a37c71a2/Contralto/Disks/spruce-server.dsk spruce-server.dsk 53c25b60922e3b68e00229cd3a563d57903060f24444627ed0014fc2221c4a07"
GITHUB_DISK_URLS="$(cut -d ' ' -f 1 <<< "${EXPECTED_GITHUB_DISKS}" | LC_ALL=C sort)"
XMST76_URL="$(grep -F " xmst76.dsk44 " <<< "${EXPECTED_GITHUB_DISKS}" | cut -d ' ' -f 1)"

assertEquals "$(cat "${ROOT}/tools/github-disks" 2>&1)" "${EXPECTED_GITHUB_DISKS}" "tools/github-disks pins each disk deleted from a GitHub repository to a commit and a sha256"

rm -rf "${RESTRICTED}"
runPlaceGitHubDisks > /dev/null 2>&1 || true
assertEquals "$(downloadedUrls)" "${GITHUB_DISK_URLS}" "place_github_disks downloads the pinned disks from GitHub"
while read -r url name sha256; do
   assertEquals "$(cat "${RESTRICTED}/disks/diablo/good/${name}" 2>&1)" "document at ${url}" "place_github_disks places ${name} with the good Diablo disks"
done <<< "${EXPECTED_GITHUB_DISKS}"

rm -rf "${RESTRICTED}"
runPlaceDisksWithoutMirrors > /dev/null 2>&1 || true
assertEquals "$(cat "${RESTRICTED}/disks/diablo/good/xmst76.dsk44" 2>&1)" "document at ${XMST76_URL}" "place_disks places the GitHub disks"

mkdir -p "${SANDBOX}/disks-to-place"
echo "a Diablo 44 disk" > "${SANDBOX}/disks-to-place/Mesa5-DP0.dsk44"
runPlaceDisksFrom "${SANDBOX}/disks-to-place" > /dev/null 2>&1 || true
assertEquals "$(cat "${RESTRICTED}/disks/diablo/good/Mesa5-DP0.dsk44" 2>&1)" "a Diablo 44 disk" "place_disks_from places the Diablo 44 disks of a directory too"

mkdir -p "${SANDBOX}/diablo-31-disks"
echo "a Diablo 31 disk" > "${SANDBOX}/diablo-31-disks/only.dsk"
assertEquals "$(set -e; runPlaceDisksFrom "${SANDBOX}/diablo-31-disks" > /dev/null 2>&1; echo continues)" "continues" "place_disks_from lets the script continue after a directory with no Diablo 44 disks"
assertEquals "$(cat "${RESTRICTED}/disks/diablo/good/only.dsk" 2>&1)" "a Diablo 31 disk" "place_disks_from places the disks of a directory with no Diablo 44 disks"

CACHE="${SANDBOX}/resources/.cache"
assertContains "$(cat "${SANDBOX}/placed-from" 2>&1)" "${CACHE}/converted-disks good chm" "place_disks places the disks converted from CHM copydisks with the good Diablo disks"

EXPECTED_COPYDISKS="Indigo/BasicDisks/BcplProg.BFS!13 BcplProg.dsk 3f26dbf6e5404a36618dd34586778c20775793b4b43648b2413fc8814dd52742
Indigo/BasicDisks/NonProg.BFS!16 NonProg-BFS.dsk 7643d128e6fa74ef7b7d2689cf59d98ea4ccffe3b839ad4882f0e03d7e349bf6
Indigo/BasicDisks/BravoX.BFS!2 BravoX-BFS.dsk 1246017b2e67e2e838eb366fb6943a9339b902c05a58ff85feeb91c24c662434
Indigo/BasicDisks/MesaProg.BFS!12 MesaProg.dsk 6b7d44dcddb3b1bcbd4838ba798e5e3c938d21ba5ffc1e26cd9a099f090d2aa1
Indigo/BasicDisks/ProofReader.BFS!12 ProofReader.dsk 3a99fec6e7855a17ed771c82e570d2ec3213c831aa4bc12f081e1d858ac5e4b4
Indigo/BasicDisks/IFS.BFS!3 IFS.dsk edc867a3442927baa23add347795526aab1593a94c6babd3fd971d8e2c69ca8b
Indigo/IFS/BoggsIFSScavDisk.copydisk!1 BoggsIFSScavDisk.dsk 9e62f5af36d3019169995d69078530ad75e2da8a2aedaae4c40b7957a4fbcd07
_cd8_/grapevine/onedisklily.bfs!1 OneDiskLily.dsk 3cb201aab69b012d5b774909dcc37acf114b6e66c66652e312a7fa8ae90e7d30"

assertEquals "$(cat "${ROOT}/tools/chm-copydisks" 2>&1)" "${EXPECTED_COPYDISKS}" "tools/chm-copydisks pins the sha256 of each Diablo disk that par converts from a CHM copydisk"

installRecordingCompiler
rm -f "${SANDBOX}/fetched-repositories" "${SANDBOX}/compilations"
PALO="${CACHE}/palo/src"
mkdir -p "${PALO}/fs"
printf '    dg.num_disks = 1;\n    dg.num_cylinders = 203;\n    dg.num_heads = 2;\n    dg.num_sectors = 12;\n' > "${PALO}/par.c"
printf '    increment_serial_number(fs);\n    time(&finfo.created);\n    finfo.written = finfo.created;\n' > "${PALO}/fs/file.c"
printf 'int fs_format(void);\n' > "${PALO}/fs/disk.c"
runBuildPar > /dev/null 2>&1 || true
assertEquals "$(cat "${SANDBOX}/fetched-repositories" 2>&1)" "https://github.com/hsnaves/palo.git 5998a08186660786566d16b57f386d90083012d9 ${CACHE}/palo" "build_par fetches palo at a pinned commit"
assertEquals "$(cat "${SANDBOX}/compilations" 2>&1)" "-O2 -I${PALO} -o ${CACHE}/par ${PALO}/par.c ${CACHE}/par-fs/disk.c ${CACHE}/par-fs/file.c ${PALO}/common/utils.c
-O2 -I${PALO} -o ${CACHE}/par-diablo44 ${CACHE}/par-diablo44.c ${CACHE}/par-fs/disk.c ${CACHE}/par-fs/file.c ${PALO}/common/utils.c
-O2 -I${PALO} -o ${CACHE}/par-14-sectors ${CACHE}/par-14-sectors.c ${CACHE}/par-fs/disk.c ${CACHE}/par-fs/file.c ${PALO}/common/utils.c" "build_par compiles par from palo, a par for the Diablo 44 and a par for the 14-sector packs from copies of its main, all from a copy of its file system"
assertEquals "$(cat "${CACHE}/par-fs/disk.c" 2>&1)" "int fs_format(void);" "build_par copies the file system of palo"
assertEquals "$(cat "${CACHE}/par-fs/file.c" 2>&1)" "    increment_serial_number(fs);
    finfo.created = 315532800;
    finfo.written = finfo.created;" "build_par copies the file system of palo with a fixed creation time, 1 January 1980, for the files that par inserts, so that a pack that par builds always has the same sha256"
assertEquals "$(cat "${CACHE}/par-diablo44.c" 2>&1)" "    dg.num_disks = 1;
    dg.num_cylinders = 406;
    dg.num_heads = 2;
    dg.num_sectors = 12;" "build_par copies the main of par for the Diablo 44 with its 406 cylinders instead of the 203 of the Diablo 31"
assertEquals "$(cat "${CACHE}/par-14-sectors.c" 2>&1)" "    dg.num_disks = 1;
    dg.num_cylinders = 406;
    dg.num_heads = 2;
    dg.num_sectors = 14;" "build_par copies the main of par for the Diablo 44 into a par for the 14-sector packs, with 14 sectors instead of the 12 of the Alto"

installFakePar
installFakeCopydisks
rm -f "${SANDBOX}/par-calls"
runConvertCopydisks > /dev/null 2>&1 || true
assertEquals "$(cat "${CACHE}/converted-disks/BcplProg.dsk" 2>&1)" "copydisk Indigo/BasicDisks/BcplProg.BFS!13
converted" "convert_copydisks converts each pinned CHM copydisk with par"
assertContains "$(cat "${SANDBOX}/par-calls" 2>&1)" "-1 ${CACHE}/converted-disks/OneDiskLily.dsk -ibfs -wfp -rw" "convert_copydisks asks par to read a copydisk into a Diablo 31 disk, wipe its free pages and write it"

EXPECTED_COPYDISK_PAIRS="Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP0.altodisk!1 Johnsson-3KRamTest-DP0.dsk 43584c65754a2ba1d6a66ee3e4e161fe95ce9d8a4326dadc6816e507b25f4bd6 Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 Johnsson-3KRamTest-DP1.dsk 7accec74d1be25e05be313b9f07a39c8a4918caf4981d1e04a7b7896d70fceba"

assertEquals "$(cat "${ROOT}/tools/chm-copydisk-pairs" 2>&1)" "${EXPECTED_COPYDISK_PAIRS}" "tools/chm-copydisk-pairs pins the sha256 of the two Diablo disks that par converts from each pair of CHM copydisks of one file system on two drives"
assertContains "$(cat "${SANDBOX}/par-calls" 2>&1)" "-1 ${CACHE}/converted-disks/Johnsson-3KRamTest-DP0.dsk -2 ${CACHE}/converted-disks/Johnsson-3KRamTest-DP1.dsk -ibfs -wfp -rw" "convert_copydisks asks par to read a pair of copydisks into the Diablo disks of drives 0 and 1 together, wipe their free pages and write them"
assertEquals "$(cat "${CACHE}/converted-disks/Johnsson-3KRamTest-DP1.dsk" 2>&1)" "copydisk Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1
converted" "convert_copydisks converts the copydisk of drive 1 of a pair"

echo "a different copydisk" > "${RESTRICTED}/chm/Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1"
STATUS=0
OUTPUT="$(runConvertCopydisks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "convert_copydisks fails when the converted disk of drive 1 of a pair does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 does not convert to the pinned sha256 $(cut -d ' ' -f 6 "${SANDBOX}/tools/chm-copydisk-pairs")" "convert_copydisks names the copydisk of a pair that does not convert to its pinned sha256"
installFakeCopydisks

EXPECTED_TWO_DRIVE_COPYDISKS="Indigo/BasicDisks/Mesa5.bfs!1 Mesa5-DP0.dsk44 dd939a44330f758e5a2f3c25e7a9dbe9ce8958443e6fbcc8374da037160059c9 Mesa5-DP1.dsk44 391225f78d3d2aa95000d0067e7e534b1d3b03bcac0f123d1247ad32d8c63902"

assertEquals "$(cat "${ROOT}/tools/chm-two-drive-copydisks" 2>&1)" "${EXPECTED_TWO_DRIVE_COPYDISKS}" "tools/chm-two-drive-copydisks pins the sha256 of the two Diablo 44 disks that par converts from each CHM copydisk of one file system on two drives"
rm -f "${SANDBOX}/par-diablo44-calls"
runConvertCopydisks > /dev/null 2>&1 || true
assertEquals "$(cat "${SANDBOX}/par-diablo44-calls" 2>&1)" "-1 ${CACHE}/converted-disks/Mesa5-DP0.dsk44 -2 ${CACHE}/converted-disks/Mesa5-DP1.dsk44 -ibfs -wfp -rw" "convert_copydisks splits a copydisk of two drives and asks the par for the Diablo 44 to read the halves into the disks of drives 0 and 1 together, wipe their free pages and write them"
assertEquals "$(cat "${CACHE}/converted-disks/Mesa5-DP0.dsk44" 2>&1)" "drive 0 of copydisk Indigo/BasicDisks/Mesa5.bfs!1
converted" "convert_copydisks converts the drive 0 half of a copydisk of two drives"
assertEquals "$(cat "${CACHE}/converted-disks/Mesa5-DP1.dsk44" 2>&1)" "drive 1 of copydisk Indigo/BasicDisks/Mesa5.bfs!1
converted" "convert_copydisks converts the drive 1 half of a copydisk of two drives"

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

EXPECTED_ORPHAN_PAGES="Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1043640
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1061328
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1080624
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1106352
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1118144
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1135832
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1151912
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1176568
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1194792
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1202296
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1210872
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1218376
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1230704
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1245176
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1251072
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1255896
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1256432
Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 1258040"

assertEquals "$(cat "${ROOT}/tools/chm-copydisk-orphan-pages" 2>&1)" "${EXPECTED_ORPHAN_PAGES}" "tools/chm-copydisk-orphan-pages pins the offset of the label of each page that a CHM copydisk keeps in a file it no longer reaches"

installFakeCopydisks
echo "Indigo/BasicDisks/BcplProg.BFS!13 9" > "${SANDBOX}/tools/chm-copydisk-orphan-pages"
runConvertCopydisks > /dev/null 2>&1 || true
{ printf 'copydisk \377\377\377\377\377\377'; printf 'Indigo/BasicDisks/BcplProg.BFS!13\nconverted\n' | tail -c +7; } > "${SANDBOX}/freed-copydisk"
assertEquals "$(cmp "${CACHE}/converted-disks/BcplProg.dsk" "${SANDBOX}/freed-copydisk" 2>&1)" "" "convert_copydisks frees the orphan pages of a copydisk before par converts it: it sets the version and the serial number of their labels to all ones, as a free page has"

installFakeCopydisks
echo "Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1 9" > "${SANDBOX}/tools/chm-copydisk-orphan-pages"
runConvertCopydisks > /dev/null 2>&1 || true
{ printf 'copydisk \377\377\377\377\377\377'; printf 'Indigo/CSLCopyDisk/Johnsson-3KRamTest-DP1.altodisk!1\nconverted\n' | tail -c +7; } > "${SANDBOX}/freed-copydisk"
assertEquals "$(cmp "${CACHE}/converted-disks/Johnsson-3KRamTest-DP1.dsk" "${SANDBOX}/freed-copydisk" 2>&1)" "" "convert_copydisks frees the orphan pages of the copydisks of a pair too"
: > "${SANDBOX}/tools/chm-copydisk-orphan-pages"

EXPECTED_BOOT_FILE_PACKS="st76-boots.dsk44 783b966c052db7bcf61d90024ca4a89bcd8e6be66a03e67a5c65f10469db6834 disks/good/os20.16.empty.dsk Filene/Smalltalk-76/QuickSilver.boot!1 _cd8_/alto/calendar.boot!2 _cd8_/alto/xmcalendar.boot!2
alto-boots.dsk44 c84eb5a68aa191c20f78fa84300fb62c4d2b1d0da211fefecf144b634d9c22e7 disks/good/os20.16.empty.dsk Io/Murray/AlphaMesaMesaNetExec.boot!1 Io/Murray/BFSTest.boot!1 Io/Murray/Boggs.boot!1 Io/Murray/CRTTest.boot!1 Io/Murray/Chat.boot!1 Io/Murray/CopyDisk.boot!1 Io/Murray/DMT.boot!1 Io/Murray/DiEx.boot!1 Io/Murray/EDP.boot!1 Io/Murray/EtherLoad.boot!1 Io/Murray/FTP.boot!1 Io/Murray/Fly.boot!1 Io/Murray/GateControl.boot!1 Io/Murray/Invaders.boot!1 Io/Murray/Johnsson.boot!1 Io/Murray/Kal.boot!1 Io/Murray/KeyTest.boot!1 Io/Murray/MadTest.boot!1 Io/Murray/MazeWar.boot!1 Io/Murray/MesaNetExec.boot!1 Io/Murray/Messenger.boot!1 Io/Murray/MissileCommand.boot!1 Io/Murray/Murray.boot!1 Io/Murray/Neptune.boot!1 Io/Murray/NetExec.boot!1 Io/Murray/NewOs.boot!1 Io/Murray/PPong.boot!1 Io/Murray/PinBall.boot!1 Io/Murray/Pool.boot!1 Io/Murray/PupTest.boot!1 Io/Murray/Pupwatch.boot!1 Io/Murray/Reversi.boot!1 Io/Murray/Scavenger.boot!1 Io/Murray/ShowAIS.boot!1 Io/Murray/StarWars.boot!1 Io/Murray/Trek.boot!1 Io/Murray/TriEx.boot!1 Io/Murray/What.boot!1 _cd8_/bootfiles/dmt.boot!22=DMT-bootfiles.boot _cd8_/bootfiles/ftp.boot!58=FTP-bootfiles.boot _cd8_/bootfiles/what.boot!1=What-bootfiles.boot _cd8_/alto/newos.boot!21=NewOs-alto.boot _cd8_/alto/newosv.boot!21 Indigo/BravoX/OS18/OS18.boot!2 Indigo/Alto-1822/Comm/PupTest.boot!1=PupTest-1822.boot
gateway.dsk44 dc4043d8d8dec1a8b77d342a9588c2d98810ab4ff8447c8965c84b1587a751d2 disks/good/os20.16.empty.dsk Ibis/AltoGateway/Fixed/Gateway.image!1 Ibis/AltoGateway/Gateway/NewGateway-user.cm!1=user.cm MesaProg.dsk:RunMesa.run MesaProg.dsk:MesaFont.strike MesaProg.dsk:MesaFont.strike=SysFont.strike _cd8_/alto/installswat.run!4=InstallSwat.run tools/gateway-pack/NewGateway.txt tools/gateway-pack/Pup-Network.directory Io/Murray/DMT.boot!1 Io/Murray/NewOs.boot!1 Io/Murray/FTP.boot!1 Io/Murray/Scavenger.boot!1 Io/Murray/CopyDisk.boot!1 Io/Murray/CRTTest.boot!1 Io/Murray/MadTest.boot!1 Io/Murray/Chat.boot!1 Io/Murray/NetExec.boot!1 Io/Murray/PupTest.boot!1 Io/Murray/EtherWatch.boot!1 Io/Murray/KeyTest.boot!1 Io/Murray/Calculator.boot!1 Io/Murray/DiEx.boot!1 Io/Murray/TriEx.boot!1 Io/Murray/EDP.boot!1 Io/Murray/BFSTest.boot!1 Io/Murray/GateControl.boot!1 Io/Murray/EtherLoad.boot!1 Io/Murray/Neptune.boot!1 Io/Murray/What.boot!1 Io/Murray/Pupwatch.boot!1 Io/Murray/MesaNetExec.boot!1 Io/Murray/ShowAIS.boot!1 Io/Murray/StarWars.boot!1 Io/Murray/Fly.boot!1 Io/Murray/Kal.boot!1 Io/Murray/PinBall.boot!1 Io/Murray/Pool.boot!1 Io/Murray/MazeWar.boot!1 Io/Murray/Trek.boot!1 Io/Murray/Invaders.boot!1 Io/Murray/AstroRoids.boot!1 Io/Murray/Clock.boot!1 Io/Murray/Galaxian.boot!1 Io/Murray/PPong.boot!1 Io/Murray/Messenger.boot!1 Io/Murray/Reversi.boot!1 Io/Murray/MissileCommand.boot!1 Io/Murray/Boggs.boot!1 Io/Murray/Murray.boot!1 Io/Murray/Johnsson.boot!1 Io/Murray/AlphaMesaMesaNetExec.boot!1
netboot-games.dsk44 c7dbbfbd3bb66ca68988885e52a980eddd3319b921c589e7fa08e7d91dfa3786 disks/good/os20.16.empty.dsk bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1000.Boot=DMT-netboot.boot bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1001.Boot=StarWars-netboot.boot bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1004.Boot=Pinball-netboot.boot bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1005.Boot=Pool-netboot.boot bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1007.Boot=StarTrek.boot bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1012.Boot=IranWars.boot bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1014.Boot=Invaders-netboot.boot bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1015.Boot=Galaxians.boot bitsavers/Alto_Netboot_Files.zip:Alto_Netboot_Files/1016.Boot=AstroRoids.boot"

assertEquals "$(cat "${ROOT}/tools/chm-boot-file-packs" 2>&1)" "${EXPECTED_BOOT_FILE_PACKS}" "tools/chm-boot-file-packs pins the sha256 of each Diablo 44 pack that par builds from the files of an Alto OS disk and some CHM files, files of converted CHM disks, text files of tools/ and files of zips of restricted/"

installFakeCopydisks
rm -f "${SANDBOX}/par-diablo44-calls" "${SANDBOX}/par-calls"
runAssembleBootFilePacks > /dev/null 2>&1 || true
OS_DISK="${CACHE}/alto_files/disks/good/os20.16.empty.dsk"
PACK="${CACHE}/converted-disks/st76-boots.dsk44"
OS_FILES="${CACHE}/os-files"
assertEquals "$(grep -F -- "${OS_DISK}" "${SANDBOX}/par-calls" 2>&1 | head -7)" "-1 ${OS_DISK} -e Sys.Boot. ${OS_FILES}/Sys.Boot.
-1 ${OS_DISK} -e Executive.Run. ${OS_FILES}/Executive.Run.
-1 ${OS_DISK} -e SysFont.Al. ${OS_FILES}/SysFont.Al.
-1 ${OS_DISK} -e Swat. ${OS_FILES}/Swat.
-1 ${OS_DISK} -e Swatee. ${OS_FILES}/Swatee.
-1 ${OS_DISK} -e SYS.ERRORS. ${OS_FILES}/SYS.ERRORS.
-1 ${OS_DISK} -e user.cm. ${OS_FILES}/user.cm." "assemble_boot_file_packs asks par to extract the files that the Alto OS needs to boot the Executive from the OS disk of a pack"
assertEquals "$(grep -F "${PACK}" "${SANDBOX}/par-diablo44-calls" 2>&1)" "-1 ${PACK} -f -rw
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
-1 ${PACK} -i ${RESTRICTED}/chm/_cd8_/alto/xmcalendar.boot!2 xmcalendar.boot. -rw" "assemble_boot_file_packs asks the par for the Diablo 44 to format a pack, insert the files of the OS, install Sys.Boot as its boot file and insert each CHM boot file without its version"
assertEquals "$(cat "${PACK}" 2>&1)" "$(fakeBootFilePack disks/good/os20.16.empty.dsk 'Filene/Smalltalk-76/QuickSilver.boot!1' '_cd8_/alto/calendar.boot!2' '_cd8_/alto/xmcalendar.boot!2')" "assemble_boot_file_packs builds the pack in the converted disks, from the files that par extracts from the OS disk and the CHM boot files"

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
assertEquals "${STATUS}" "0" "assemble_boot_file_packs builds a pack with a renamed boot file to its pinned sha256"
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
assertEquals "${STATUS}" "0" "assemble_boot_file_packs builds a pack with files of a converted CHM disk to its pinned sha256"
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
assertEquals "$(od -c "${CACHE}/pack-files/Host.txt" 2>&1)" "$(printf '[Gateway]\rBUFFERS: 20\r' | od -c)" "assemble_boot_file_packs ends the lines of a text file of tools/ with a CR, as Alto text files do"
assertEquals "${STATUS}" "0" "assemble_boot_file_packs builds a pack with a text file of tools/ to its pinned sha256"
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
assertEquals "$(cat "${CACHE}/pack-files/1012.Boot" 2>&1)" "Netboot/1012.Boot of bitsavers/Netboot.zip" "assemble_boot_file_packs extracts a file of a zip of restricted/ from that zip"
assertEquals "${STATUS}" "0" "assemble_boot_file_packs builds a pack with files of a zip of restricted/ to its pinned sha256"
cp "${SANDBOX}/boot-file-packs" "${SANDBOX}/tools/chm-boot-file-packs"
installFakeCopydisks

EXPECTED_14_SECTOR_COPYDISKS="st80-dec80.dsk44 bb7c78d8a30b8bfd376365225f8d8b5982901380cfe632925876e7925754b766 disks/good/os20.16.empty.dsk Indigo/BasicDisks/Smalltalk14.bfs!1 2
mesa6.dsk44 83f2b7ea93f2f52b73c0e682f7c0a0ff861ef7ea9369c4e4d359821f536b1e88 disks/good/os20.16.empty.dsk Indigo/BasicDisks/Mesa6-14.bfs!4 1"

assertEquals "$(cat "${ROOT}/tools/chm-14-sector-copydisks" 2>&1)" "${EXPECTED_14_SECTOR_COPYDISKS}" "tools/chm-14-sector-copydisks pins the sha256 of each Diablo 44 pack that par builds from the files of an Alto OS disk and the files of a CHM copydisk of a 14-sector pack on one or two drives"

installFakeCopydisks
rm -f "${SANDBOX}/par-14-sectors-calls" "${SANDBOX}/par-diablo44-calls"
runCopy14SectorCopydisks > /dev/null 2>&1 || true
DRIVE0="${CACHE}/14-sector-disks/drive0"
DRIVE1="${CACHE}/14-sector-disks/drive1"
FILES="${CACHE}/14-sector-files"
PACK="${CACHE}/converted-disks/st80-dec80.dsk44"
assertEquals "$(cat "${SANDBOX}/par-14-sectors-calls" 2>&1)" "-1 ${DRIVE0} -2 ${DRIVE1} -ibfs -wfp -rw
-1 ${DRIVE0} -2 ${DRIVE1} -d <SysDir.
-1 ${DRIVE0} -2 ${DRIVE1} -e Executive.Run. ${FILES}/Executive.Run.
-1 ${DRIVE0} -2 ${DRIVE1} -e small.boot. ${FILES}/small.boot.
-1 ${DRIVE0} -ibfs -wfp -rw
-1 ${DRIVE0} -d <SysDir.
-1 ${DRIVE0} -e Executive.Run. ${FILES}/Executive.Run.
-1 ${DRIVE0} -e small.boot. ${FILES}/small.boot." "copy_14_sector_copydisks splits a copydisk of two drives and copies a copydisk of one drive, asks the par for the 14-sector packs to read the drives together, list their files and extract each one but the file system and the OS of the pack"
assertEquals "$(grep -F "${PACK}" "${SANDBOX}/par-diablo44-calls" 2>&1 | tail -3)" "-1 ${PACK} -b Sys.Boot. -rw
-1 ${PACK} -i ${FILES}/Executive.Run. Executive.Run. -rw
-1 ${PACK} -i ${FILES}/small.boot. small.boot. -rw" "copy_14_sector_copydisks asks the par for the Diablo 44 to insert each extracted file, after the files of the Alto OS, into a pack with 12 sectors"
assertEquals "$(cat "${PACK}" 2>&1)" "$(fake14SectorPack disks/good/os20.16.empty.dsk 'Indigo/BasicDisks/Smalltalk14.bfs!1' 2)" "copy_14_sector_copydisks builds the pack in the converted disks, from the files of the OS disk and the files of the copydisk"
assertEquals "$(cat "${CACHE}/converted-disks/mesa6.dsk44" 2>&1)" "$(fake14SectorPack disks/good/os20.16.empty.dsk 'Indigo/BasicDisks/Mesa6-14.bfs!4' 1)" "copy_14_sector_copydisks builds a pack from a copydisk of one drive, which par reads without splitting it"

echo "a different copydisk" > "${RESTRICTED}/chm/Indigo/BasicDisks/Smalltalk14.bfs!1"
STATUS=0
OUTPUT="$(runCopy14SectorCopydisks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "copy_14_sector_copydisks fails when a pack does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: st80-dec80.dsk44 does not convert to the pinned sha256 $(head -1 "${SANDBOX}/tools/chm-14-sector-copydisks" | cut -d ' ' -f 2)" "copy_14_sector_copydisks names the pack that does not have its pinned sha256"
installFakeCopydisks

echo "${XMST76_URL}" > "${DIFFERENT_URLS}"
rm -f "${DOWNLOADS}/github/xmst76.dsk44"
STATUS=0
OUTPUT="$(runPlaceGitHubDisks 2>&1)" || STATUS=$?
assertFails "${STATUS}" "place_github_disks fails when a disk does not have its pinned sha256"
assertContains "${OUTPUT}" "fetch-resources: ${XMST76_URL} does not have the pinned sha256 $(grep -F " xmst76.dsk44 " "${SANDBOX}/tools/github-disks" | cut -d ' ' -f 3)" "place_github_disks names the disk that does not have its pinned sha256"
rm -f "${DIFFERENT_URLS}"

mkdir -p "${INSTALLED}/screenshots"
echo "a screenshot the user saved" > "${INSTALLED}/screenshots/games.png"
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || true
assertEquals "$(cat "${INSTALLED}/screenshots/games.png" 2>&1)" "a screenshot the user saved" "fetch-resources keeps the run screenshots in restricted/screenshots/: it does not fetch them, the user saves them"
assertEquals "$(grep -c " restricted/screenshots/" "${MANIFEST}" 2>&1)" "0" "fetch-resources --write-manifest leaves out the run screenshots, which differ on each computer"

mkdir -p "${INSTALLED}/backgrounds"
echo "an image the user prepared" > "${INSTALLED}/backgrounds/byte-1981-08.jpg"
mkdir -p "${INSTALLED}/preservation/byte"
echo "a magazine the user preserved" > "${INSTALLED}/preservation/byte/BYTE April 1982.pdf"
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || true
assertEquals "$(cat "${INSTALLED}/preservation/byte/BYTE April 1982.pdf" 2>&1)" "a magazine the user preserved" "fetch-resources keeps the preservation downloads in restricted/preservation/: fetch-preservation fetches them"
assertEquals "$(grep -c " restricted/preservation/" "${MANIFEST}" 2>&1)" "0" "fetch-resources --write-manifest leaves out the preservation downloads, which fetch-preservation verifies"
assertEquals "$(cat "${INSTALLED}/backgrounds/byte-1981-08.jpg" 2>&1)" "an image the user prepared" "fetch-resources keeps the images of restricted/backgrounds/, which the user prepares and nothing fetches"
assertEquals "$(grep -c " restricted/backgrounds/" "${MANIFEST}" 2>&1)" "0" "fetch-resources --write-manifest leaves out the images of restricted/backgrounds/"

mkdir -p "${RESTRICTED}/chm"
echo "a disk with a space in its name" > "${RESTRICTED}/chm/Alto Disk.dsk"
runWriteManifest > /dev/null 2>&1 || true
assertContains "$(cat "${MANIFEST}" 2>&1)" "$(echo "a disk with a space in its name" | shasum -a 256 | cut -d ' ' -f 1)  restricted/chm/Alto Disk.dsk" "fetch-resources --write-manifest records a file with a space in its path"

rm -rf "${RESTRICTED}"
mkdir -p "${INSTALLED}/chm" "${RESTRICTED}/microcode" "${SANDBOX}/resources/.cache/next/gpl"
echo "a disk Finder shows" > "${INSTALLED}/chm/xmsmall.dsk"
installFinderWritingWhileRemoving
runInstallNextResourcesWhileFinderWrites > /dev/null 2>&1 && status=0 || status=$?
assertEquals "${status}" "0" "fetch-resources goes on when Finder writes a .DS_Store in a folder it is removing"
assertMissing "${INSTALLED}/chm" "fetch-resources removes a folder that it no longer fetches"
assertMissing "${REPLACED}" "fetch-resources removes the resources it replaced, though Finder wrote a .DS_Store in them while it was removing them"

FETCHED_DISKS="${SANDBOX}/disks-of-this-fetch"
mkdir -p "${FETCHED_DISKS}"
echo "Smalltalk-76" > "${FETCHED_DISKS}/xmst76.dsk44"
echo "games" > "${FETCHED_DISKS}/games.dsk"
runMainWithoutMirrors --write-manifest > /dev/null 2>&1 || true
OUTPUT="$(runMainWithoutMirrors 2>&1)" || true
assertEquals "$(cat "${SANDBOX}/disk-while-fetching" 2>&1)" "Smalltalk-76" "fetch-resources leaves the disks in restricted/ while it prepares the next ones, so that an app built meanwhile has them"
assertEquals "$(cat "${INSTALLED}/disks/xmst76.dsk44" 2>&1)" "Smalltalk-76" "fetch-resources installs in restricted/ the disks it prepared"
assertContains "${OUTPUT}" "fetch-resources: downloaded nothing: everything was already in resources/.cache" "fetch-resources says that it downloaded nothing when everything was already downloaded"
assertContains "${OUTPUT}" "fetch-resources: changed nothing in resources" "fetch-resources says that nothing changed when it prepared the same files"

rm -f "${FETCHED_DISKS}/games.dsk" "${DOWNLOADS}/bitsavers/schematics/Tricon.pdf"
echo "Smalltalk-76, resumed" > "${FETCHED_DISKS}/xmst76.dsk44"
echo "Laurel" > "${FETCHED_DISKS}/laurel mail.dsk"
OUTPUT="$(runMainWithoutMirrors 2>&1)" && STATUS=0 || STATUS=$?
assertFails "${STATUS}" "fetch-resources fails when the disks it prepared differ from the manifest"
assertEquals "$(cat "${INSTALLED}/disks/xmst76.dsk44" 2>&1)" "Smalltalk-76" "fetch-resources leaves restricted/ as it was when the files it prepared differ from the manifest"

rm -f "${DOWNLOADS}/bitsavers/schematics/Tricon.pdf"
OUTPUT="$(runMainWithoutMirrors --write-manifest 2>&1)" || true
assertContains "${OUTPUT}" "fetch-resources: downloaded $(documentUrl Tricon.pdf)" "fetch-resources ends saying what it downloaded"
assertEquals "$(grep -E "^fetch-resources: (new|changed|removed) " <<< "${OUTPUT}" | LC_ALL=C sort)" "fetch-resources: changed restricted/disks/xmst76.dsk44
fetch-resources: new restricted/disks/laurel mail.dsk
fetch-resources: removed restricted/disks/games.dsk" "fetch-resources ends saying which files are new, changed or removed, and not the ones that the user keeps in restricted/"
assertMissing "${INSTALLED}/disks/games.dsk" "fetch-resources removes a disk that it no longer places"

mkdir -p "${INSTALLED}/disks/trident"
echo "the pack of Ivy" > "${INSTALLED}/disks/trident/ivy.dsk300"
echo "the pack of Ivy, compressed" > "${INSTALLED}/disks/trident/ivy.dsk300.gz"
OUTPUT="$(runMainWithoutMirrors --write-manifest 2>&1)" || true
assertEquals "$(cat "${INSTALLED}/disks/trident/ivy.dsk300" 2>&1)" "the pack of Ivy" "fetch-resources keeps the pack of Ivy, which build-ivy-pack builds and nothing fetches"
assertEquals "$(cat "${INSTALLED}/disks/trident/ivy.dsk300.gz" 2>&1)" "the pack of Ivy, compressed" "fetch-resources keeps the compressed pack of Ivy, which serve-wasm serves"
assertEquals "$(grep -c "ivy.dsk300" "${MANIFEST}" 2>&1)" "0" "fetch-resources --write-manifest leaves out the pack of Ivy, which each computer builds"
assertContains "${OUTPUT}" "fetch-resources: changed nothing in resources" "fetch-resources does not say that it removed the pack of Ivy, as it keeps it"

PINNED_REPOSITORY="${SANDBOX}/pinned-repository"
PINNED_COMMIT="$(installPinnedRepository "${PINNED_REPOSITORY}")"
CHECKOUT="${SANDBOX}/resources/.cache/Contralto2"
runFetchRepository "file://${PINNED_REPOSITORY}" "${PINNED_COMMIT}" "${CHECKOUT}" > /dev/null 2>&1 || true
echo "a local patch" > "${CHECKOUT}/CPU.cs"
echo "a file the patch added" > "${CHECKOUT}/Patched.cs"
runFetchRepository "file://${PINNED_REPOSITORY}" "${PINNED_COMMIT}" "${CHECKOUT}" > /dev/null 2>&1 || true
assertEquals "$(cat "${CHECKOUT}/CPU.cs" 2>&1)" "the pinned source" "fetch_repository restores a checkout at its pinned commit whose files were changed by hand"
assertMissing "${CHECKOUT}/Patched.cs" "fetch_repository removes the files added by hand to a checkout at its pinned commit"

installFakeMirrors
runPlaceMirrors > /dev/null 2>&1 || true
assertEquals "$(cat "${RESTRICTED}/bitsavers/Alto_Netboot_Files.zip" 2>&1)" "the Ethernet boot files of 11 games" "place_mirrors places the bitsavers Alto_Netboot_Files.zip in restricted/bitsavers"
assertContains "$(cat "${ROOT}/resources/MANIFEST.sha256")" "92bba1fbaab054990e92190f3390f1dd065b08e2bf5c2ab471c3a2f16c8f9fa2  restricted/bitsavers/Alto_Netboot_Files.zip" "resources/MANIFEST.sha256 records the bitsavers Alto_Netboot_Files.zip"

[ "${FAILURES}" -eq 0 ]
