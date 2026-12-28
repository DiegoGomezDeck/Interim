namedPath() {
   valuesOf "$1" "$2"
}

packPaths() {
   valuesOf 'drive[01]|trident[0-7]' "$1" | grep -v -e '^blank T-' || true
}

valuesOf() {
   local keys="$1" file="$2"
   grep -oE "\"(${keys})\" *: *\"[^\"]*\"" "${file}" | sed -e 's/.*: *"\(.*\)"/\1/' || true
}
