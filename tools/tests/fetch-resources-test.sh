#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
RECORDED_DOWNLOADS="${SANDBOX}/downloads"
FAILING_URLS="${SANDBOX}/failing-urls"
DIFFERENT_URLS="${SANDBOX}/different-urls"
RESTRICTED="${SANDBOX}/resources/restricted"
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
   while read -r url path sha1; do
      echo "${url} ${path} $(echo "document at ${url}" | shasum -a 1 | cut -d ' ' -f 1)"
   done < "${ROOT}/tools/bitsavers-documents" > "${SANDBOX}/tools/bitsavers-documents"
}

runPlaceBitsaversDocuments() {
   rm -f "${RECORDED_DOWNLOADS}"
   PATH="${FAKE_BIN}:${PATH}" bash -c 'source "$1"; place_bitsavers_documents' runPlaceBitsaversDocuments "${SANDBOX}/tools/fetch-resources.sh"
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
      place_disks() { :; }
      main "$@"
   ' runMainWithoutMirrors "${SANDBOX}/tools/fetch-resources.sh" "$@"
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

[ "${FAILURES}" -eq 0 ]
