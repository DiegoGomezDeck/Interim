readonly COULD_NOT_DOWNLOAD=1
readonly DIFFERENT_DOWNLOAD=2
readonly SITE_DOES_NOT_ANSWER=3

readonly CURL_COULD_NOT_RESOLVE=6
readonly CURL_COULD_NOT_CONNECT=7
readonly CURL_TIMED_OUT=28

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
  local failure=0
  curl -f -L --retry 3 --connect-timeout 20 --speed-time 60 $DOWNLOAD_OPTIONS -o "$target.part" "$url" || failure=$?
  case "$failure" in
    0) ;;
    "$CURL_COULD_NOT_RESOLVE" | "$CURL_COULD_NOT_CONNECT" | "$CURL_TIMED_OUT") return "$SITE_DOES_NOT_ANSWER" ;;
    *) return "$COULD_NOT_DOWNLOAD" ;;
  esac
  if ! "$@" "$target.part"; then
    rm -f "$target.part"
    return "$DIFFERENT_DOWNLOAD"
  fi
  mv "$target.part" "$target"
}
