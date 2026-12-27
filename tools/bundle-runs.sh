#!/bin/bash

set -euo pipefail

runs="$1"
restricted="$2"
bundle="$3"
rooms="$4"
backgrounds="$5"
help="$6"
style="$7"
screenshots="$8"
icon="$9"

namedPath() {
   local key="$1" run="$2"
   grep -o "\"${key}\" *: *\"[^\"]*\"" "${run}" | sed -e 's/.*: *"\(.*\)"/\1/' || true
}

bundleResource() {
   local path="$1"
   mkdir -p "$(dirname "${bundle}/restricted/${path}")"
   cp "${restricted}/${path}" "${bundle}/restricted/${path}"
}

bundleCompressed() {
   local path="$1"
   mkdir -p "$(dirname "${bundle}/restricted/${path}")"
   gzip -c "${restricted}/${path}" > "${bundle}/restricted/${path}"
}

bundlePack() {
   local path="$1" owner="$2"
   if [ -f "${restricted}/${path}" ] && isTridentPack "${path}"; then
      bundleCompressed "${path}"
   elif [ -f "${restricted}/${path}" ]; then
      bundleResource "${path}"
   else
      echo "warning: ${owner} names ${path}, which is not in ${restricted}: the iOS app shows it as unavailable (./fetch-resources.sh)" >&2
   fi
}

isTridentPack() {
   local path="$1"
   [[ "${path}" == *.dsk80 || "${path}" == *.dsk300 ]]
}

tridentPaths() {
   local run="$1" drive
   for drive in 0 1 2 3 4 5 6 7; do
      namedPath "trident${drive}" "${run}" | grep -v -e '^blank T-' || true
   done
}

bundleWhenThere() {
   local path="$1"
   if [ -f "${restricted}/${path}" ]; then
      bundleResource "${path}"
   fi
}

bundleScreenshot() {
   local path="$1" source
   source="${screenshots}/${path#screenshots/}"
   if [ -f "${source}" ]; then
      mkdir -p "$(dirname "${bundle}/${path}")"
      cp "${source}" "${bundle}/${path}"
   fi
}

backgroundSource() {
   local path="$1"
   case "${path}" in
      backgrounds/*) echo "${backgrounds}/${path#backgrounds/}" ;;
      restricted/*)  echo "${restricted}/${path#restricted/}" ;;
   esac
}

bundleBackground() {
   local path="$1" owner="$2" source
   source="$(backgroundSource "${path}")"
   if [ -f "${source}" ]; then
      mkdir -p "$(dirname "${bundle}/${path}")"
      cp "${source}" "${bundle}/${path}"
   else
      echo "warning: ${owner} names ${path}, which is not there: the iOS app shows its backgroundColor alone" >&2
   fi
}

bundleNamedFiles() {
   local file="$1" owner="$2" path
   while IFS= read -r path; do
      bundlePack "${path}" "${owner}"
   done < <(namedPath drive0 "${file}"; namedPath drive1 "${file}"; tridentPaths "${file}")
   while IFS= read -r path; do
      bundleWhenThere "${path}"
   done < <(namedPath file "${file}")
   while IFS= read -r path; do
      bundleScreenshot "${path}"
   done < <(namedPath screenshot "${file}")
   while IFS= read -r path; do
      bundleBackground "${path}" "${owner}"
   done < <(namedPath backgroundImage "${file}")
}

bundleHelp() {
   local kind
   for kind in "${help}"/*/; do
      mkdir -p "${bundle}/help/$(basename "${kind}")"
      cp "${kind}"*.html "${bundle}/help/$(basename "${kind}")/"
   done
   cp -R "${help}/encyclopedia/pictures" "${bundle}/help/encyclopedia/"
   cp "${help}"/*.html "${style}" "$(dirname "${style}")/encyclopedia.css" "$(dirname "${style}")/pressed-buttons.js" "${bundle}/help/"
   mkdir -p "${bundle}/help/icons"
   cp "${icon}" "${bundle}/help/icons/"
   "$(dirname "$0")/stamp-version.sh" "${help}/shared/version.html" "${bundle}/help/shared/version.html"
}

rm -rf "${bundle}/help" "${bundle}/runs" "${bundle}/rooms" "${bundle}/restricted" "${bundle}/screenshots" "${bundle}/backgrounds"
mkdir -p "${bundle}/runs" "${bundle}/rooms" "${bundle}/restricted"
for run in "${runs}"/*.json; do
   if [ -e "${run}" ] && [ "$(basename "${run}")" != "index.json" ]; then
      cp "${run}" "${bundle}/runs/"
      bundleNamedFiles "${run}" "the run $(basename "${run}")"
   fi
done
for room in "${rooms}"/*.json; do
   if [ -e "${room}" ] && [ "$(basename "${room}")" != "index.json" ]; then
      cp "${room}" "${bundle}/rooms/"
      bundleNamedFiles "${room}" "the room $(basename "${room}")"
   fi
done
bundleHelp
