#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SANDBOX="$(mktemp -d)"

trap 'rm -rf "${SANDBOX}"' EXIT

expect() {
   local name="$1" expected="$2" actual="$3"
   if [ "${actual}" != "${expected}" ]; then
      echo "FAILED: ${name}: expected"
      echo "${expected}"
      echo "not"
      echo "${actual}"
      exit 1
   fi
   echo "ok: ${name}"
}

word_at() {
   od -A n -t u1 -j $(( ($1) * 2 )) -N 2 "${SANDBOX}/bjfont" | awk '{ print $1 * 256 + $2 }'
}

address_of() {
   local character="$1"
   echo $(( 1 + character + $(word_at "1 + ${character}") ))
}

height_of() {
   echo $(( $(word_at "$(address_of "$1") + 1") % 256 ))
}

row_as_dots() {
   local word="$1" columns="$2" bit dots=""
   for (( bit = 15; bit > 15 - columns; bit-- )); do
      (( word >> bit & 1 )) && dots+="#" || dots+="."
   done
   echo "${dots}"
}

picture_of() {
   local character="$1" columns="$2" address height row
   address="$(address_of "${character}")"
   height="$(height_of "${character}")"
   for (( row = address - height; row < address; row++ )); do
      row_as_dots "$(word_at "${row}")" "${columns}"
   done
}

make_font_of() {
   cat > "${SANDBOX}/cards.txt"
   "${ROOT}/make-bjfont" "${SANDBOX}/cards.txt" "${SANDBOX}/bjfont"
}

make_font_of <<CARDS
0 12 club
.#.
###

- 16 A
#..
##.
###

11 - back
#.................##
##................#.
CARDS

expect "the font begins with how many words follow" "$(( $(wc -c < "${SANDBOX}/bjfont") / 2 - 1 ))" "$(word_at 0)"
expect "the first character of a drawing has its dots" $'.#.\n###' "$(picture_of 0 3)"
expect "the second character of a drawing has it turned round" $'###\n.#.' "$(picture_of $(( 012 )) 3)"
expect "a character says how wide it is, with a blank column, and that it ends there" "$(( 2 * 4 + 1 ))" "$(word_at "$(address_of 0)")"
expect "a drawing can be only turned round" $'###\n.##\n..#' "$(picture_of $(( 016 )) 3)"
expect "a wide drawing begins with its first 16 columns" $'#...............\n##..............' "$(picture_of $(( 011 )) 16)"
expect "a wide drawing goes on in an extension of the font" "0" "$(( $(word_at "$(address_of $(( 011 )))") % 2 ))"
EXTENSION="$(( 0400 + $(word_at "$(address_of $(( 011 )))") / 2 ))"
expect "the extension has the columns that are left" $'..##\n..#.' "$(picture_of "${EXTENSION}" 4)"
expect "a character with no drawing is blank" "." "$(picture_of $(( 0101 )) 1)"
