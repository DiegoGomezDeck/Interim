#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
RECORDED_DOWNLOADS="${SANDBOX}/downloads"
UNANSWERED_URLS="${SANDBOX}/unanswered-urls"
INTERRUPTED_URLS="${SANDBOX}/interrupted-urls"
DIFFERENT_URLS="${SANDBOX}/different-urls"
PRESERVATION="${SANDBOX}/resources/restricted/preservation"
DATA="${SANDBOX}/tools/preservation-files"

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
offset=0
if [[ " \${options[*]} " == *" -C - "* ]] && [ -f "\${target}" ]; then
   offset="\$(wc -c < "\${target}" | tr -d ' ')"
fi
remainder="\$(printf 'file at %s\n' "\${url}" | tail -c "+\$((offset + 1))")"
if grep -qxF -- "\${url}" "${INTERRUPTED_URLS}" 2>/dev/null; then
   printf '%s' "\${remainder:0:10}" >> "\${target}"
   exit 18
fi
if grep -qxF -- "\${url}" "${UNANSWERED_URLS}" 2>/dev/null; then
   exit 7
fi
if grep -qxF -- "\${url}" "${DIFFERENT_URLS}" 2>/dev/null; then
   remainder="a different copy of \${url}"
fi
printf '%s\n' "\${remainder}" >> "\${target}"
SCRIPT
   chmod +x "${FAKE_BIN}/curl"
}

installSandboxedScript() {
   mkdir -p "${SANDBOX}/tools"
   cp "${ROOT}/tools/fetch-preservation.sh" "${ROOT}/tools/download.sh" "${SANDBOX}/tools/"
   : > "${DATA}"
}

contentOf() {
   printf 'file at %s\n' "$1"
}

sha1Of() {
   shasum -a 1 | cut -d ' ' -f 1
}

md5Of() {
   if command -v md5 > /dev/null; then
      md5 -q
   else
      md5sum | cut -d ' ' -f 1
   fi
}

addRow() {
   local group="$1" url="$2" path="$3"
   local content
   content="$(contentOf "${url}")"
   printf '%s\t%s\t%s\t%s\t%s\t%s\n' "${group}" "${url}" "${path}" \
      "$(printf '%s\n' "${content}" | wc -c | tr -d ' ')" \
      "$(printf '%s\n' "${content}" | sha1Of)" \
      "$(printf '%s\n' "${content}" | md5Of)" >> "${DATA}"
}

recordedDownloads() {
   cat "${RECORDED_DOWNLOADS}" 2>/dev/null || true
}

runFetch() {
   rm -f "${RECORDED_DOWNLOADS}"
   PATH="${FAKE_BIN}:${PATH}" bash "${SANDBOX}/tools/fetch-preservation.sh" "$@"
}

PRESERVATION_FILES="${ROOT}/tools/preservation-files"
assertEquals " 2 magazines
 271 schematics-manuals
 145 software-smalltalk" "$(cut -f 1 "${PRESERVATION_FILES}" 2>&1 | LC_ALL=C sort | uniq -c | tr -s ' ')" "tools/preservation-files lists only the approved groups, the Smalltalk software without emulator disk copies, the schematics and manuals without the museum pieces and the BYTE issues on Smalltalk and the Alto"
assertEquals "" "$(awk -F '\t' 'NF != 6 || $4 == "" || $6 == ""' "${PRESERVATION_FILES}" 2>&1)" "tools/preservation-files gives each file its group, url, path, bytes and md5, and the sha1 where it is known"
assertEquals "0" "$(grep -c '[[:space:]]$' "${PRESERVATION_FILES}" 2>&1)" "tools/preservation-files ends no row with whitespace"
assertEquals "" "$(cut -f 1,3 "${PRESERVATION_FILES}" 2>&1 | LC_ALL=C sort | uniq -d)" "tools/preservation-files gives each file its own path"

MANUAL_URL="https://archive.org/download/item/Alto Manual!1.pdf"
MANUAL_PATH="bitsavers/pdf/Alto Manual!1.pdf"

installRecordingCurl
installSandboxedScript
addRow schematics-manuals "${MANUAL_URL}" "${MANUAL_PATH}"

STATUS=0
OUTPUT="$(runFetch 2>&1)" || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-preservation succeeds when every file downloads and verifies"
assertEquals "$(contentOf "${MANUAL_URL}")" "$(cat "${PRESERVATION}/schematics-manuals/${MANUAL_PATH}" 2>&1)" "fetch-preservation places a file with spaces and ! in restricted/preservation/<group>/<path>"
assertContains "$(cat "${RECORDED_DOWNLOADS}" 2>&1)" "${MANUAL_URL} -f -L --retry 3 --connect-timeout 20 --speed-time 60 -C -" "fetch-preservation fails on HTTP errors, follows redirects, retries and resumes"
assertMissing "${PRESERVATION}/schematics-manuals/${MANUAL_PATH}.part" "fetch-preservation keeps no .part of a verified download"
assertContains "${OUTPUT}" "fetch-preservation: 1 downloaded, 0 already present, 0 failed" "fetch-preservation sums up what it did"

SMALLTALK_URL="https://xeroxalto.computerhistory.org/Indigo/BasicDisks/Smalltalk14.bfs!1_/st80dec16.im"
SMALLTALK_PATH="chm-expanded/Indigo/BasicDisks/Smalltalk14.bfs!1_/st80dec16.im"
SMALLTALK_TARGET="${PRESERVATION}/software-smalltalk/${SMALLTALK_PATH}"
: > "${DATA}"
addRow software-smalltalk "${SMALLTALK_URL}" "${SMALLTALK_PATH}"
echo "${SMALLTALK_URL}" > "${INTERRUPTED_URLS}"
STATUS=0
OUTPUT="$(runFetch 2>&1)" || STATUS=$?
assertEquals "1" "${STATUS}" "fetch-preservation fails when a download is interrupted"
assertEquals "file at ht" "$(cat "${SMALLTALK_TARGET}.part" 2>&1)" "fetch-preservation keeps the .part of an interrupted download"
assertContains "${OUTPUT}" "fetch-preservation: could not download ${SMALLTALK_URL}" "fetch-preservation names the URL it could not download"
assertContains "${OUTPUT}" "fetch-preservation: 0 downloaded, 0 already present, 1 failed" "fetch-preservation counts an interrupted download as failed"
rm -f "${INTERRUPTED_URLS}"

echo "${SMALLTALK_URL}" > "${UNANSWERED_URLS}"
OUTPUT="$(runFetch 2>&1)" || true
assertContains "${OUTPUT}" "fetch-preservation: could not download ${SMALLTALK_URL}" "fetch-preservation names the URL of a site that does not answer"
SOURCES_URL="https://xeroxalto.computerhistory.org/Indigo/BasicDisks/Smalltalk14.bfs!1_/SOURCES"
addRow software-smalltalk "${SOURCES_URL}" "chm-expanded/SOURCES"
OUTPUT="$(runFetch 2>&1)" || true
assertEquals "${SMALLTALK_URL}" "$(recordedDownloads | cut -d ' ' -f 1)" "fetch-preservation asks a site that does not answer only once"
assertContains "${OUTPUT}" "fetch-preservation: 0 downloaded, 0 already present, 2 failed" "fetch-preservation counts as failed the files of a site that does not answer"
: > "${DATA}"
addRow software-smalltalk "${SMALLTALK_URL}" "${SMALLTALK_PATH}"
rm -f "${UNANSWERED_URLS}"

STATUS=0
runFetch > /dev/null 2>&1 || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-preservation succeeds when it resumes an interrupted download"
assertEquals "$(contentOf "${SMALLTALK_URL}")" "$(cat "${SMALLTALK_TARGET}" 2>&1)" "fetch-preservation resumes the .part of an interrupted download"

OUTPUT="$(runFetch 2>&1)"
assertEquals "" "$(recordedDownloads)" "fetch-preservation does not download again a file that is present and verifies"
assertContains "${OUTPUT}" "fetch-preservation: 0 downloaded, 1 already present, 0 failed" "fetch-preservation counts a verified file as already present"

echo "a damaged copy" > "${SMALLTALK_TARGET}"
OUTPUT="$(runFetch 2>&1)"
assertEquals "$(contentOf "${SMALLTALK_URL}")" "$(cat "${SMALLTALK_TARGET}" 2>&1)" "fetch-preservation downloads again a present file that does not verify"
assertContains "${OUTPUT}" "fetch-preservation: 1 downloaded, 0 already present, 0 failed" "fetch-preservation counts a file downloaded again as downloaded"

SCHEMATIC_URL="https://archive.org/download/item/AltoII_nonXM_Schematics.pdf"
SCHEMATIC_PATH="bitsavers/pdf/AltoII_nonXM_Schematics.pdf"
SCHEMATIC_TARGET="${PRESERVATION}/schematics-manuals/${SCHEMATIC_PATH}"
HARDWARE_MANUAL_URL="https://archive.org/download/item/Alto_Hardware_Manual_May79.pdf"
HARDWARE_MANUAL_PATH="bitsavers/pdf/Alto_Hardware_Manual_May79.pdf"
: > "${DATA}"
addRow schematics-manuals "${SCHEMATIC_URL}" "${SCHEMATIC_PATH}"
addRow schematics-manuals "${HARDWARE_MANUAL_URL}" "${HARDWARE_MANUAL_PATH}"
echo "${SCHEMATIC_URL}" > "${DIFFERENT_URLS}"
STATUS=0
OUTPUT="$(runFetch 2>&1)" || STATUS=$?
assertEquals "1" "${STATUS}" "fetch-preservation fails when a downloaded file does not verify"
assertContains "${OUTPUT}" "fetch-preservation: schematics-manuals/${SCHEMATIC_PATH} from ${SCHEMATIC_URL} does not have its bytes, sha1 and md5" "fetch-preservation names the file that does not verify"
assertMissing "${SCHEMATIC_TARGET}" "fetch-preservation does not place a file that does not verify"
assertMissing "${SCHEMATIC_TARGET}.part" "fetch-preservation keeps no .part of a file that does not verify, so the next run downloads it whole"
assertEquals "$(contentOf "${HARDWARE_MANUAL_URL}")" "$(cat "${PRESERVATION}/schematics-manuals/${HARDWARE_MANUAL_PATH}" 2>&1)" "fetch-preservation goes on with the next file after one that does not verify"
assertContains "${OUTPUT}" "fetch-preservation: 1 downloaded, 0 already present, 1 failed" "fetch-preservation counts a file that does not verify as failed"
rm -f "${DIFFERENT_URLS}"

KEYSET_URL="https://archive.decromancer.ca/bitsavers.org/pdf/xerox/alto/Alto_5-Key_Keyset/alto_keyset_01.JPG"
KEYSET_PATH="bitsavers/pdf/Alto_5-Key_Keyset/alto_keyset_01.JPG"
FONT_URL="https://xeroxalto.computerhistory.org/Indigo/BasicDisks/Smalltalk14.bfs!1_/GACHA10.AL"
FONT_PATH="chm-expanded/Indigo/BasicDisks/Smalltalk14.bfs!1_/GACHA10.AL"
: > "${DATA}"
printf '%s\t%s\t%s\n' schematics-manuals "${KEYSET_URL}" "${KEYSET_PATH}" >> "${DATA}"
printf '%s\t%s\t%s\t%s\t\t%s\n' software-smalltalk "${FONT_URL}" "${FONT_PATH}" \
   "$(contentOf "${FONT_URL}" | wc -c | tr -d ' ')" "$(contentOf "${FONT_URL}" | md5Of)" >> "${DATA}"
STATUS=0
OUTPUT="$(runFetch 2>&1)" || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-preservation verifies only the bytes, sha1 and md5 a row gives"
assertEquals "$(contentOf "${KEYSET_URL}")" "$(cat "${PRESERVATION}/schematics-manuals/${KEYSET_PATH}" 2>&1)" "fetch-preservation places a file whose row gives no bytes, sha1 or md5"
assertEquals "$(contentOf "${FONT_URL}")" "$(cat "${PRESERVATION}/software-smalltalk/${FONT_PATH}" 2>&1)" "fetch-preservation places a file whose row gives its bytes and md5 but no sha1"

rm -rf "${PRESERVATION}"
runFetch software-smalltalk > /dev/null 2>&1 || true
assertEquals "${FONT_URL} -f -L --retry 3 --connect-timeout 20 --speed-time 60 -C -" "$(recordedDownloads)" "fetch-preservation downloads only the groups it is given"
assertMissing "${PRESERVATION}/schematics-manuals" "fetch-preservation leaves alone the groups it is not given"

cp "${ROOT}/fetch-documentation.sh" "${SANDBOX}/" 2> /dev/null || true
cp -R "${ROOT}/tools/tasks.sh" "${ROOT}/tools/tasks" "${SANDBOX}/tools/"
rm -rf "${PRESERVATION}" "${RECORDED_DOWNLOADS}"
PATH="${FAKE_BIN}:${PATH}" bash "${SANDBOX}/fetch-documentation.sh" > /dev/null 2>&1 || true
assertEquals "${KEYSET_URL}" "$(recordedDownloads | cut -d ' ' -f 1)" "fetch-documentation.sh downloads the schematics and manuals, and nothing else"

STATUS=0
OUTPUT="$(runFetch software-smalltalk videos 2>&1)" || STATUS=$?
assertEquals "1" "${STATUS}" "fetch-preservation fails when it is given a group the data file does not have"
assertContains "${OUTPUT}" "fetch-preservation: no files in group videos" "fetch-preservation names the group the data file does not have"
assertEquals "" "$(recordedDownloads)" "fetch-preservation downloads nothing when it is given a group the data file does not have"

[ "${FAILURES}" -eq 0 ]
