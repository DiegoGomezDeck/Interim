#!/bin/bash

set -euo pipefail

runs="$1"
restricted="$2"
bundle="$3"
rooms="$4"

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
   local path="$1" run="$2"
   if [ -f "${restricted}/${path}" ] && isTridentPack "${path}"; then
      bundleCompressed "${path}"
   elif [ -f "${restricted}/${path}" ]; then
      bundleResource "${path}"
   else
      echo "warning: the run $(basename "${run}") names ${path}, which is not in ${restricted}: the iOS app shows it as unavailable (./fetch-resources.sh)" >&2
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

bundleScreenshot() {
   local path="$1"
   if [ -f "${restricted}/${path}" ]; then
      bundleResource "${path}"
   fi
}

rm -rf "${bundle}/runs" "${bundle}/rooms" "${bundle}/restricted"
mkdir -p "${bundle}/runs" "${bundle}/rooms" "${bundle}/restricted"
for run in "${runs}"/*.json; do
   if [ -e "${run}" ] && [ "$(basename "${run}")" != "index.json" ]; then
      cp "${run}" "${bundle}/runs/"
      while IFS= read -r path; do
         bundlePack "${path}" "${run}"
      done < <(namedPath drive0 "${run}"; namedPath drive1 "${run}"; tridentPaths "${run}")
      while IFS= read -r path; do
         bundleScreenshot "${path}"
      done < <(namedPath screenshot "${run}")
   fi
done
for room in "${rooms}"/*.json; do
   if [ -e "${room}" ] && [ "$(basename "${room}")" != "index.json" ]; then
      cp "${room}" "${bundle}/rooms/"
   fi
done
