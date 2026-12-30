publishWeb() {
   local destination
   destination="$(publishDestination)" || return
   fetchResources \
      && buildPacks \
      && rm -rf "${WASM_BUILD}" \
      && buildWasm MODE=release \
      && publishPage "${destination}"
}

publishDestination() {
   [ -e "${PUBLISH_DESTINATION_FILE}" ] || askPublishDestination || return
   cat "${PUBLISH_DESTINATION_FILE}"
}

askPublishDestination() {
   local destination=""
   read -r -p "Where to publish, as rsync takes it (user@server:/folder/): " destination || true
   if [ -z "${destination}" ]; then
      echo "- Nothing published: no destination" >&2
      return 1
   fi
   mkdir -p "$(dirname "${PUBLISH_DESTINATION_FILE}")" && echo "${destination}" > "${PUBLISH_DESTINATION_FILE}"
}

publishPage() {
   "${ROOT}/tools/publish-page.sh" "${WASM_BUILD}/release/app" "${RESOURCES}/restricted" "$1"
}

buildDemoSite() {
   local demo="$1"
   buildWasm MODE=release && makeDemoSite "${demo}"
}

makeDemoSite() {
   local site="${DEMO_SITES}/$1"
   "${ROOT}/tools/demo-site.sh" "${WASM_BUILD}/release/app" "$1" "${site}" \
      && echo "The site is in ${site}"
}
