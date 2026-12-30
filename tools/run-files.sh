namedPath() {
   valuesOf "$1" "$2"
}

packPaths() {
   valuesOf 'drive[01]|trident[0-7]' "$1" | grep -v -e '^blank T-' || true
}

usesROMsOfXerox() {
   local file="$1" altos altosWithTheirOwn
   altos="$(grep -oE '"drive0" *:' "${file}" | wc -l)"
   altosWithTheirOwn="$(namedPath roms "${file}" | wc -l)"
   [ "${altos}" -gt "${altosWithTheirOwn}" ]
}

valuesOf() {
   local keys="$1" file="$2"
   grep -oE "\"(${keys})\" *: *\"[^\"]*\"" "${file}" | sed -e 's/.*: *"\(.*\)"/\1/' || true
}
