#!/bin/bash
# Usage: tools/publish-page.sh <built page> <restricted resources> <rsync destination>

set -euo pipefail

root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
app="$1"
restricted="$2"
destination="$3"
site="$(mktemp -d)"
trap 'chmod -R u+w "${site}"; rm -rf "${site}"' EXIT

namedPaths() {
   { grep -hoE "\"$1\" *: *\"[^\"]*/[^\"]*\"" "${app}"/{runs,rooms}/*.json || true; } | sed 's/.*: *"//; s/"$//' | sort -u
}

restrictedBackgrounds() {
   namedPaths backgroundImage | sed -n 's|^restricted/||p'
}

savedSnapshots() {
   local snapshot
   namedPaths file | while IFS= read -r snapshot; do
      if [[ "${snapshot}" == snapshots/* && -f "${restricted}/${snapshot}" ]]; then
         echo "${snapshot}"
      fi
   done
}

copyPage() {
   (cd "${app}" && tar cf - --exclude ./restricted .) | tar xf - -C "${site}"
   chmod -R u+w "${site}"
}

markPagesAsPublic() {
   local page
   for page in "${site}"/*.html; do
      sed 's|<html |<html data-public |' "${page}" > "${page}.public"
      touch -r "${page}" "${page}.public"
      mv "${page}.public" "${page}"
   done
}

copyRestricted() {
   local file
   while IFS= read -r file; do
      mkdir -p "${site}/restricted/$(dirname "${file}")"
      cp -Rp "${restricted}/${file}" "${site}/restricted/${file}"
      chmod -R u+w "${site}/restricted"
   done
}

compressRestricted() {
   local file
   while IFS= read -r file; do
      mkdir -p "${site}/restricted/$(dirname "${file}")"
      gzip -nc "${restricted}/${file}" > "${site}/restricted/${file}.gz"
      touch -r "${restricted}/${file}" "${site}/restricted/${file}.gz"
   done
}

listSnapshots() {
   "${root}/tools/list-restricted.sh" "${site}/restricted" 'snapshots/*.snapshot' > "${site}/snapshots.json"
}

listFiles() {
   local list="${site}.sha256"
   (cd "${site}" && find . -type f | sed 's|^\./||' | LC_ALL=C sort | tr '\n' '\0' | xargs -0 shasum -a 256) > "${list}"
   mv "${list}" "${site}/files.sha256"
}

prepareSite() {
   copyPage
   markPagesAsPublic
   copyRestricted <<< "contralto2/ROM"
   restrictedBackgrounds | copyRestricted
   namedPaths 'drive[01]' | copyRestricted
   namedPaths 'trident[0-7]' | compressRestricted
   savedSnapshots | copyRestricted
   listSnapshots
   listFiles
   chmod -R a+rX "${site}"
}

synchronize() {
   rsync -av --delete "$@" "${site}/" "${destination}"
}

confirmDeletions() {
   local changes deletions answer=""
   changes="$(synchronize --dry-run)"
   deletions="$(grep '^deleting ' <<< "${changes}" || true)"
   if [ -z "${deletions}" ]; then
      return
   fi
   echo "${deletions}"
   read -r -p "Publish, and delete those files from the site? [y/N] " answer || true
   [ "${answer}" = y ] || [ "${answer}" = Y ]
}

prepareSite
confirmDeletions
synchronize
