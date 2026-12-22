readonly COULD_NOT_DOWNLOAD=1
readonly DIFFERENT_DOWNLOAD=2

digest_of() {
  shasum -a "$1" "$2" | cut -d ' ' -f 1
}

has_digest() {
  local algorithm="$1" digest="$2" file="$3"
  [ "$(digest_of "$algorithm" "$file")" = "$digest" ]
}

download_verified() {
  local url="$1" target="$2"
  shift 2
  mkdir -p "$(dirname "$target")"
  curl -f -L --retry 3 $DOWNLOAD_OPTIONS -o "$target.part" "$url" || return "$COULD_NOT_DOWNLOAD"
  if ! "$@" "$target.part"; then
    rm -f "$target.part"
    return "$DIFFERENT_DOWNLOAD"
  fi
  mv "$target.part" "$target"
}
