#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
RECORDED_DOWNLOADS="${SANDBOX}/downloads"
FAILING_URLS="${SANDBOX}/failing-urls"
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
echo "document at \${url}" > "\${target}"
SCRIPT
   chmod +x "${FAKE_BIN}/curl"
}

installSandboxedScript() {
   mkdir -p "${SANDBOX}/tools"
   cp "${ROOT}/tools/fetch-resources.sh" "${ROOT}/tools/bitsavers-documents" "${SANDBOX}/tools/"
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

downloadedUrls() {
   cut -d ' ' -f 1 "${RECORDED_DOWNLOADS}" 2>/dev/null | LC_ALL=C sort
}

SCHEMATICS="https://bitsavers.org/pdf/xerox/alto/schematics"
EXPECTED_SCHEMATICS="216389H_Disk_Control_May78.pdf
216389D_Disk_Control_Oct76.pdf
AltoIIMaintSchem_1978.pdf
AltoII_nonXM_Schematics.pdf
216645B_AIM_XM.pdf
216643A_CRAM_XM.pdf
216642A_2K_XM_Control.pdf
216695A_1K_XM_Control.pdf
217115A_DIM_XM.pdf
218094A_CTL2K.pdf
218094B_CTL3K.pdf
217812C_3kCRAM_Mar80.pdf
217812E_CRAM3K.pdf"
EXPECTED_MANUALS="https://bitsavers.org/pdf/xerox/alto/Alto_Hardware_Manual_Aug76.pdf
https://bitsavers.org/pdf/xerox/alto/memos_1979/Alto_Hardware_Manual_May79.pdf
https://bitsavers.org/pdf/xerox/alto/memos_1979/AltoHWRef.part1.pdf
https://bitsavers.org/pdf/xerox/alto/memos_1979/AltoHWRef.part2.pdf"
EXPECTED_URLS="$( (sed "s|^|${SCHEMATICS}/|" <<< "${EXPECTED_SCHEMATICS}"; echo "${EXPECTED_MANUALS}") | LC_ALL=C sort)"

installRecordingCurl
installSandboxedScript

runPlaceBitsaversDocuments > /dev/null
assertEquals "$(downloadedUrls)" "${EXPECTED_URLS}" "place_bitsavers_documents downloads the pinned schematics and Hardware Manuals from bitsavers"
assertContains "$(cat "${RECORDED_DOWNLOADS}")" "${SCHEMATICS}/216389H_Disk_Control_May78.pdf -f -s -S -L --retry 3 --retry-delay 5" "place_bitsavers_documents fails on HTTP errors, follows redirects and retries"
while read -r schematic; do
   assertPlaced "bitsavers/schematics/${schematic}" "${SCHEMATICS}/${schematic}" "place_bitsavers_documents places ${schematic} in restricted/bitsavers/schematics"
done <<< "${EXPECTED_SCHEMATICS}"
while read -r manual; do
   assertPlaced "bitsavers/manuals/$(basename "${manual}")" "${manual}" "place_bitsavers_documents places $(basename "${manual}") in restricted/bitsavers/manuals"
done <<< "${EXPECTED_MANUALS}"

rm -rf "${RESTRICTED}"
runPlaceBitsaversDocuments > /dev/null
assertEquals "$(downloadedUrls)" "" "place_bitsavers_documents does not download again the documents it already downloaded"
assertPlaced "bitsavers/schematics/AltoIIMaintSchem_1978.pdf" "${SCHEMATICS}/AltoIIMaintSchem_1978.pdf" "place_bitsavers_documents places the documents it already downloaded"

FAILING_URL="${SCHEMATICS}/216389H_Disk_Control_May78.pdf"
echo "${FAILING_URL}" > "${FAILING_URLS}"
rm -f "${DOWNLOADS}/bitsavers/schematics/216389H_Disk_Control_May78.pdf"
STATUS=0
OUTPUT="$(runPlaceBitsaversDocuments 2>&1)" || STATUS=$?
assertFails "${STATUS}" "place_bitsavers_documents fails when a download fails"
assertContains "${OUTPUT}" "fetch-resources: could not download ${FAILING_URL}" "place_bitsavers_documents names the URL it could not download"
assertMissing "${DOWNLOADS}/bitsavers/schematics/216389H_Disk_Control_May78.pdf" "place_bitsavers_documents keeps no part of a failed download, so the next run downloads it again"
rm -f "${FAILING_URLS}"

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
