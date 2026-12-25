#!/usr/bin/env bash

set -euo pipefail

readonly ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
readonly PRESERVATION="$ROOT/resources/restricted/preservation"
readonly PRESERVATION_FILES="$ROOT/tools/preservation-files"
readonly DOWNLOAD_OPTIONS="-C -"

source "$ROOT/tools/download.sh"

downloaded=0
already_present=0
failed=0
selected_groups=""

log() {
  echo "fetch-preservation: $*"
}

fail() {
  log "$*" >&2
  failed=$((failed + 1))
}

size_of() {
  wc -c < "$1" | tr -d ' '
}

md5_of() {
  if command -v md5 > /dev/null; then
    md5 -q "$1"
  else
    md5sum "$1" | cut -d ' ' -f 1
  fi
}

matches() {
  local expected="$1" actual="$2"
  [ -z "$expected" ] || [ "$expected" = "$actual" ]
}

verifies() {
  local bytes="$1" sha1="$2" md5="$3" file="$4"
  matches "$bytes" "$(size_of "$file")" &&
    matches "$sha1" "$(digest_of 1 "$file")" &&
    matches "$md5" "$(md5_of "$file")"
}

fetch_file() {
  local url="$1" target="$2" bytes="$3" sha1="$4" md5="$5"
  log "downloading $url"
  local failure=0
  download_verified "$url" "$target" verifies "$bytes" "$sha1" "$md5" || failure=$?
  if [ "$failure" -eq "$COULD_NOT_DOWNLOAD" ] || [ "$failure" -eq "$SITE_DOES_NOT_ANSWER" ]; then
    fail "could not download $url"
    return
  fi
  if [ "$failure" -eq "$DIFFERENT_DOWNLOAD" ]; then
    fail "${target#"$PRESERVATION/"} from $url does not have its bytes, sha1 and md5"
    return
  fi
  downloaded=$((downloaded + 1))
}

fetch_row() {
  local group="$1" url="$2" path="$3" bytes="$4" sha1="$5" md5="$6"
  local target="$PRESERVATION/$group/$path"
  if [ -f "$target" ] && verifies "$bytes" "$sha1" "$md5" "$target"; then
    already_present=$((already_present + 1))
    return
  fi
  fetch_file "$url" "$target" "$bytes" "$sha1" "$md5"
}

rows_separated_by_unit_separators() {
  tr '\t' '\037' < "$PRESERVATION_FILES"
}

selected() {
  local group="$1"
  [ -z "$selected_groups" ] || [[ " $selected_groups " == *" $group "* ]]
}

check_groups_exist() {
  local group
  for group in "$@"; do
    if ! cut -f 1 "$PRESERVATION_FILES" | grep -xF -- "$group" > /dev/null; then
      log "no files in group $group" >&2
      return 1
    fi
  done
}

summarize() {
  log "$downloaded downloaded, $already_present already present, $failed failed"
}

main() {
  local group url path bytes sha1 md5
  check_groups_exist "$@"
  selected_groups="$*"
  while IFS=$'\037' read -r group url path bytes sha1 md5; do
    if selected "$group"; then
      fetch_row "$group" "$url" "$path" "$bytes" "$sha1" "$md5"
    fi
  done < <(rows_separated_by_unit_separators)
  summarize
  [ "$failed" -eq 0 ]
}

main "$@"
