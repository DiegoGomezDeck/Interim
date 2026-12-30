#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
FAKE_BIN="${SANDBOX}/bin"
SITES="${SANDBOX}/sites"
ASKED_URLS="${SANDBOX}/asked-urls"
RESOURCES="${SANDBOX}/resources"
RESTRICTED="${RESOURCES}/restricted"
MANIFEST="${RESOURCES}/MANIFEST.sha256"
CONTRALTO2="raw.githubusercontent.com/jdersch/Contralto2/$(sed -n 's/^readonly CONTRALTO2_COMMIT="\(.*\)"/\1/p' "${ROOT}/tools/fetch-resources.sh")"
ALTO_FILES="raw.githubusercontent.com/hsnaves/alto_files/$(sed -n 's/^readonly ALTO_FILES_COMMIT="\(.*\)"/\1/p' "${ROOT}/tools/fetch-resources.sh")"

trap 'rm -rf "${SANDBOX}"' EXIT

installCurlOfFakeSites() {
   mkdir -p "${FAKE_BIN}"
   cat > "${FAKE_BIN}/curl" <<SCRIPT
#!/bin/bash
while [ "\$#" -gt 1 ]; do
   [ "\$1" != "-o" ] || target="\$2"
   shift
done
echo "\$1" >> "${ASKED_URLS}"
cp "${SITES}/\${1#https://}" "\${target}" 2> /dev/null || exit 22
SCRIPT
   chmod +x "${FAKE_BIN}/curl"
}

installTools() {
   mkdir -p "${SANDBOX}/tools" "${RESOURCES}/runs" "${RESOURCES}/rooms"
   cp "${ROOT}"/tools/fetch-resources.sh "${ROOT}"/tools/fetch-demo.sh "${ROOT}"/tools/download.sh "${ROOT}"/tools/run-files.sh \
      "${ROOT}"/tools/chm-* "${ROOT}"/tools/github-disks "${ROOT}"/tools/pack-repairs "${SANDBOX}/tools/"
   cp -R "${ROOT}"/tools/*-pack "${SANDBOX}/tools/"
}

serve() {
   mkdir -p "$(dirname "${SITES}/$1")"
   cat > "${SITES}/$1"
}

pin() {
   echo "$(shasum -a 256 | cut -d ' ' -f 1)  restricted/$1" >> "${MANIFEST}"
}

installRun() {
   echo "{\"name\": \"$2\", \"drive0\": \"$3\", \"drive1\": ${4:-null}}" > "${RESOURCES}/runs/$1.json"
}

fetchDemo() {
   rm -f "${ASKED_URLS}"
   PATH="${FAKE_BIN}:${PATH}" bash "${SANDBOX}/tools/fetch-demo.sh" "$@" 2>&1
}

removeDownloads() {
   rm -rf "${RESTRICTED}" "${RESOURCES}/.cache"
}

installed() {
   [ ! -d "${RESTRICTED}" ] || (cd "${RESTRICTED}" && find . -type f | sed 's|^\./||' | LC_ALL=C sort)
}

assertFetches() {
   local demo="$1" path="$2" contents="$3" test="$4" status=0
   removeDownloads
   fetchDemo "${demo}" > "${SANDBOX}/output" || status=$?
   assertEquals "0 ${contents}" "${status} $(cat "${RESTRICTED}/${path}" 2>&1)" "${test}"
}

installCurlOfFakeSites
installTools

for prom in AltoI/00_23.BIN AltoII/U55 ACSOURCE.OLD; do
   echo "PROM ${prom}" | serve "${CONTRALTO2}/ContraltoLib/ROM/${prom}"
   echo "PROM ${prom}" | pin "contralto2/ROM/${prom}"
done
echo "games" | serve "${CONTRALTO2}/Contralto/Disks/games.dsk"
echo "games" | pin contralto2/Disks/games.dsk
echo "diag" | serve "${CONTRALTO2}/Contralto/Disks/diag.dsk"
echo "diag" | pin contralto2/Disks/diag.dsk
installRun pinball Pinball contralto2/Disks/games.dsk

STATUS=0
OUTPUT="$(fetchDemo pinball)" || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-demo gets a run"
assertEquals "contralto2/Disks/games.dsk
contralto2/ROM/ACSOURCE.OLD
contralto2/ROM/AltoI/00_23.BIN
contralto2/ROM/AltoII/U55" "$(installed)" "fetch-demo installs every PROM, as the iOS app is not built without them all, and only the pack that the run names"
assertEquals "games" "$(cat "${RESTRICTED}/contralto2/Disks/games.dsk")" "fetch-demo installs the pack as its site has it"
assertContains "${OUTPUT}" "fetch-resources: pinball has its PROMs and disks" "fetch-demo says that the demo has all it needs"

fetchDemo pinball > /dev/null || true
assertMissing "${ASKED_URLS}" "fetch-demo downloads nothing again"

echo "a damaged pack" > "${RESTRICTED}/contralto2/Disks/games.dsk"
fetchDemo pinball > /dev/null || true
assertEquals "games" "$(cat "${RESTRICTED}/contralto2/Disks/games.dsk")" "fetch-demo downloads again a pack that is not the one of the manifest"

echo "another pack" > "${RESTRICTED}/another.dsk"
installRun diag Diagnostics contralto2/Disks/diag.dsk
fetchDemo diag > /dev/null || true
assertEquals "another pack games diag" "$(cd "${RESTRICTED}" && cat another.dsk contralto2/Disks/games.dsk contralto2/Disks/diag.dsk 2>&1 | tr '\n' ' ' | sed 's/ $//')" "fetch-demo keeps what is already installed"

removeDownloads
echo "changed games" | serve "${CONTRALTO2}/Contralto/Disks/games.dsk"
STATUS=0
OUTPUT="$(fetchDemo pinball)" || STATUS=$?
assertFails "${STATUS}" "fetch-demo fails when the pack of the site is not the one of the manifest"
assertMissing "${RESTRICTED}/contralto2/Disks/games.dsk" "fetch-demo does not install a pack that is not the one of the manifest"
assertContains "${OUTPUT}" "fetch-resources: could not get contralto2/Disks/games.dsk: run ./fetch-resources.sh pinball again" "fetch-demo names the pack it could not get"
echo "games" | serve "${CONTRALTO2}/Contralto/Disks/games.dsk"

cat > "${RESOURCES}/rooms/two.json" <<'JSON'
{
  "name": "Two Altos (two)",
  "machines": [
    {"name": "First", "drive0": "contralto2/Disks/games.dsk", "drive1": null, "trident0": "blank T-80"},
    {"name": "Second", "drive0": "contralto2/Disks/games.dsk", "drive1": "contralto2/Disks/diag.dsk"}
  ]
}
JSON
removeDownloads
fetchDemo two > /dev/null || true
assertEquals "contralto2/Disks/diag.dsk contralto2/Disks/games.dsk" "$(installed | grep Disks | tr '\n' ' ' | sed 's/ $//')" "fetch-demo gets the packs of every Alto of a room"
assertEquals "1" "$(grep -c games.dsk "${ASKED_URLS}")" "fetch-demo downloads once the pack that two Altos share"

echo "st76" | serve "${ALTO_FILES}/disks/good/st76.dsk"
echo "st76" | pin disks/diablo/good/st76.dsk
installRun st76 "Smalltalk-76" disks/diablo/good/st76.dsk
assertFetches st76 disks/diablo/good/st76.dsk "st76" "fetch-demo gets a good pack from alto_files"

echo "diags" | serve "${ALTO_FILES}/disks/other/good/diags.dsk"
echo "diags" | pin disks/diablo/good/diags.dsk
installRun diags Diagnostics disks/diablo/good/diags.dsk
assertFetches diags disks/diablo/good/diags.dsk "diags" "fetch-demo gets a pack from the other good ones of alto_files"

echo "other games" | serve "${ALTO_FILES}/disks/good/games.dsk"
echo "other games" | pin disks/diablo/good/games-alto-files.dsk
installRun ti-55 "TI-55" disks/diablo/good/games-alto-files.dsk
assertFetches ti-55 disks/diablo/good/games-alto-files.dsk "other games" "fetch-demo gets the pack that fetch-resources renamed, as another one has its name"

echo "st76boot" | serve "${ALTO_FILES}/disks/fixed/st76boot.dsk"
echo "st76boot" | pin disks/diablo/repaired/st76boot.dsk
installRun st76boot "Smalltalk-76" disks/diablo/repaired/st76boot.dsk
assertFetches st76boot disks/diablo/repaired/st76boot.dsk "st76boot" "fetch-demo gets a repaired pack from the fixed ones of alto_files"

read -r URL NAME DIGEST < <(grep ' xmst76.dsk44 ' "${ROOT}/tools/github-disks")
echo "xmst76" | serve "${URL#https://}"
echo "xmst76" | pin disks/diablo/good/xmst76.dsk44
installRun xmst76 "Smalltalk-76" disks/diablo/good/xmst76.dsk44
assertFetches xmst76 disks/diablo/good/xmst76.dsk44 "xmst76" "fetch-demo gets a pack from its row of github-disks"

readonly COMPRESSED_ASPRSTLK='\037\235\220\141\346\300\221\063\207\016\233\065\012\000'
printf "${COMPRESSED_ASPRSTLK}" | serve "${ALTO_FILES}/bitsavers/disk_images/asprstlk.dsk.Z"
echo "asprstlk" | pin disks/diablo/good/asprstlk.dsk
installRun st80-asprstlk "Smalltalk-80" disks/diablo/good/asprstlk.dsk
assertFetches st80-asprstlk disks/diablo/good/asprstlk.dsk "asprstlk" "fetch-demo unpacks a compressed pack of bitsavers"

echo "animbkup" > "${SANDBOX}/animbkup.dsk"
(cd "${SANDBOX}" && zip -q animbkup.zip animbkup.dsk)
serve "${ALTO_FILES}/bitsavers/disk_images/lcm/animbkup.zip" < "${SANDBOX}/animbkup.zip"
echo "animbkup" | pin disks/diablo/good/animbkup.dsk
installRun animbkup Animation disks/diablo/good/animbkup.dsk
assertFetches animbkup disks/diablo/good/animbkup.dsk "animbkup" "fetch-demo unpacks a zipped pack of the LCM"

echo "spruce server" > "${SANDBOX}/spruce-server.dsk300"
(cd "${SANDBOX}" && zip -q t300.zip spruce-server.dsk300)
serve "${CONTRALTO2}/Contralto/Disks/spruce-server-t300.zip" < "${SANDBOX}/t300.zip"
echo "spruce server" | pin disks/trident/spruce-server.dsk300
echo '{"name": "Spruce", "drive0": "contralto2/Disks/diag.dsk", "drive1": null, "trident0": "disks/trident/spruce-server.dsk300"}' > "${RESOURCES}/runs/spruce.json"
assertFetches spruce disks/trident/spruce-server.dsk300 "spruce server" "fetch-demo unpacks the Trident pack of ContrAlto 2"

echo "griffin" | pin disks/diablo/good/griffin.dsk
installRun griffin Griffin disks/diablo/good/griffin.dsk
removeDownloads
STATUS=0
OUTPUT="$(fetchDemo griffin)" || STATUS=$?
assertFails "${STATUS}" "fetch-demo fails for a demo whose pack no site has"
assertEquals "fetch-resources: griffin cannot be fetched alone
fetch-resources: griffin.dsk is built from whole archives
fetch-resources: run ./fetch-resources.sh, which gets every demo: about 2 GB and a few minutes" "${OUTPUT}" "fetch-demo says which pack is built from whole archives, and what to run"
assertMissing "${ASKED_URLS}" "fetch-demo downloads nothing for a demo that it cannot get"

mkdir -p "${RESTRICTED}/disks/diablo/good"
echo "griffin" > "${RESTRICTED}/disks/diablo/good/griffin.dsk"
STATUS=0
fetchDemo griffin > /dev/null || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-demo gets what is missing of a demo whose built pack is already installed"

installRun tex TeX disks/diablo/tex.dsk44
STATUS=0
OUTPUT="$(fetchDemo tex)" || STATUS=$?
assertFails "${STATUS}" "fetch-demo fails for a demo whose pack an emulated Alto makes"
assertEquals "fetch-resources: tex cannot be fetched alone
fetch-resources: tex.dsk44 is made on an emulated Alto, by ./build-tex-pack.sh after ./fetch-resources.sh
fetch-resources: run ./fetch-resources.sh, which gets every demo: about 2 GB and a few minutes" "${OUTPUT}" "fetch-demo says which pack an emulated Alto makes, and what to run"

mkdir -p "${RESTRICTED}/disks/diablo"
echo "TeX" > "${RESTRICTED}/disks/diablo/tex.dsk44"
STATUS=0
fetchDemo tex > /dev/null || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-demo takes the pack that an emulated Alto already made"

STATUS=0
OUTPUT="$(fetchDemo pinbal)" || STATUS=$?
assertFails "${STATUS}" "fetch-demo fails for a demo that does not exist"
assertEquals "fetch-resources: there is no demo pinbal: ./fetch-resources.sh list shows them all" "${OUTPUT}" "fetch-demo says how to see the demos when it does not know one"

for name in IFS.dsk mesa6.dsk44 gypsy.dsk grapevine-dp1.dsk; do
   echo "${name}" | pin "disks/diablo/good/${name}"
done
echo "stancsl" | pin disks/diablo/repaired/stancsl.dsk
cat > "${RESOURCES}/rooms/built.json" <<'JSON'
{
  "name": "Built packs (built)",
  "machines": [
    {"drive0": "disks/diablo/good/IFS.dsk", "drive1": "disks/diablo/good/grapevine-dp1.dsk", "trident0": "disks/trident/ivy.dsk300"},
    {"drive0": "disks/diablo/good/mesa6.dsk44", "drive1": "disks/diablo/good/gypsy.dsk"},
    {"drive0": "disks/diablo/repaired/stancsl.dsk", "drive1": "contralto2/Disks/games.dsk"}
  ]
}
JSON
assertEquals "IFS.dsk grapevine-dp1.dsk gypsy.dsk mesa6.dsk44 stancsl.dsk ivy.dsk300" "$(fetchDemo built | grep ' is ' | cut -d ' ' -f 2 | tr '\n' ' ' | sed 's/ $//')" "fetch-demo names every pack of a room that no site has: from a CopyDisk, a server, an archive of files, a disk of 14 sectors, a repair or an emulated Alto"

rm -f "${RESOURCES}"/runs/*.json "${RESOURCES}"/rooms/*.json
installRun pinball Pinball contralto2/Disks/games.dsk
installRun bravox54 "Bravo X (bravox54)" contralto2/Disks/games.dsk
installRun griffin Griffin disks/diablo/good/griffin.dsk
installRun iran-wars "Iran Wars" disks/diablo/good/netboot-games.dsk44
installRun tex TeX disks/diablo/tex.dsk44
cat > "${RESOURCES}/rooms/network-trek.json" <<'JSON'
{
  "name": "Trek for two",
  "machines": [{"name": "Gateway", "drive0": "contralto2/Disks/games.dsk"}]
}
JSON
removeDownloads
STATUS=0
OUTPUT="$(fetchDemo list)" || STATUS=$?
assertEquals "0" "${STATUS}" "fetch-demo list shows the demos"
assertEquals "Runs, of one Alto, that ./fetch-resources.sh <name> gets alone:
  bravox54                  Bravo X
  pinball                   Pinball

Rooms, of several Altos, that ./fetch-resources.sh <name> gets alone:
  network-trek              Trek for two

Demos that come with all the others, with ./fetch-resources.sh, about 2 GB and a few minutes:
  griffin                   Griffin
  iran-wars                 Iran Wars
  tex                       TeX (and then ./build-tex-pack.sh)" "${OUTPUT}" "fetch-demo list has the name and the title of each demo, and says which can be fetched alone and which script makes the pack of the others"
assertMissing "${ASKED_URLS}" "fetch-demo list needs no network"

installScriptsThatSayTheirName() {
   local script
   mkdir -p "${SANDBOX}/fake-root/tools"
   for script in fetch-resources.sh fetch-demo.sh; do
      printf '#!/bin/bash\necho "%s $*"\n' "${script}" > "${SANDBOX}/fake-root/tools/${script}"
      chmod +x "${SANDBOX}/fake-root/tools/${script}"
   done
}

fetchResourcesOfTasks() {
   (source "${ROOT}/tools/tasks.sh"; ROOT="${SANDBOX}/fake-root"; fetchResources "$@")
}

installScriptsThatSayTheirName
assertEquals "fetch-resources.sh " "$(fetchResourcesOfTasks)" "fetchResources gets everything when it is given no demo"
assertEquals "fetch-resources.sh --write-manifest" "$(fetchResourcesOfTasks --write-manifest)" "fetchResources still writes the manifest"
assertEquals "fetch-demo.sh pinball" "$(fetchResourcesOfTasks pinball)" "fetchResources gets one demo when it is given its name"
assertEquals "fetch-demo.sh list" "$(fetchResourcesOfTasks list)" "fetchResources lists the demos"

removeDownloads
echo '{"name": "Sieve", "roms": "roms/sieve", "drive0": null}' > "${RESOURCES}/runs/sieve.json"
OUTPUT="$(fetchDemo sieve)" || true
assertEquals "" "$(installed)" "fetch-demo installs no PROM of Xerox for a run that names ROMs of its own"
assertMissing "${ASKED_URLS}" "fetch-demo downloads nothing for a run with ROMs of its own and no pack"
assertContains "${OUTPUT}" "fetch-resources: sieve has its PROMs and disks" "fetch-demo says that a run with ROMs of its own is ready"
assertContains "$(fetchDemo list)" "  sieve                     Sieve" "fetch-demo lists a run with ROMs of its own among those it gets alone"

echo '{"name": "Both", "machines": [{"label": "Sieve", "roms": "roms/sieve", "drive0": null}, {"label": "Xerox", "drive0": null}]}' > "${RESOURCES}/rooms/both.json"
OUTPUT="$(fetchDemo both)" || true
assertEquals "contralto2/ROM/ACSOURCE.OLD contralto2/ROM/AltoI/00_23.BIN contralto2/ROM/AltoII/U55" "$(installed | tr '\n' ' ' | sed 's/ $//')" "fetch-demo installs the PROMs of Xerox for a room where any of its Altos names no ROMs of its own"

[ "${FAILURES}" -eq 0 ]
