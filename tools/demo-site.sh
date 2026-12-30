#!/bin/bash
# Usage: tools/demo-site.sh <built page> <run> <folder of the site>

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
source "${root}/tools/run-files.sh"

app="$1"
demo="$2"
site="$3"
run="runs/${demo}.json"
help="help/runs/${demo}.html"

refuse() {
   echo "- $1" >&2
   exit 1
}

needsFilesOfXerox() {
   usesROMsOfXerox "$1" || [ -n "$(packPaths "$1")" ] || grep -qE '"(restricted|snapshots)/' "$1"
}

filesOfThePage() {
   grep -oE '(src|href)="[^"#]+\.[a-z]+"' "${app}/room.html" | sed -E 's/^[a-z]+="(.*)"$/\1/'
   printf '%s\n' splash.png room-worker.js InterimAppEmscripten.wasm
}

sharedSectionsOf() {
   grep -oE 'data-include="[^"]+"' "$1" | sed -E 's|^data-include="(.*)"$|help/shared/\1.html|' || true
}

filesOfTheHelp() {
   echo "help/shared/version.html"
   if [ -f "${app}/${help}" ]; then
      echo "${help}"
      sharedSectionsOf "${app}/${help}"
   fi
}

filesOfTheROMs() {
   local folder
   namedPath roms "${app}/${run}" | while IFS= read -r folder; do
      (cd "${app}" && find "${folder}" -type f)
   done
}

copyToTheSite() {
   local file
   while IFS= read -r file; do
      mkdir -p "${site}/$(dirname "${file}")"
      cp "${app}/${file}" "${site}/${file}"
   done
}

writeThePageOfTheDemo() {
   sed "s|<html |<html data-demo=\"${run}\" |" "${app}/room.html" > "${site}/index.html"
}

[ -f "${app}/${run}" ] || refuse "There is no run ${demo}"
! needsFilesOfXerox "${app}/${run}" || refuse "${demo} needs files of Xerox: its site cannot be made"
rm -rf "${site}"
{ echo "${run}"; filesOfThePage; filesOfTheHelp; filesOfTheROMs; } | copyToTheSite
writeThePageOfTheDemo
chmod -R a+rX "${site}"
