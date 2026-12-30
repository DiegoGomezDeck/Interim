#!/usr/bin/env bash
# Usage: ./build-blackjack-pack.sh [blackjack.dsk]

set -euo pipefail

readonly ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "$ROOT/../shared/diablo31.sh"
trap 'rm -rf "$WORK"' EXIT

readonly PACK="${1:-blackjack.dsk}"
readonly PACK_SHA256="196a012302bc7574b7b2be49f7b592a9a243ddc8c883e0ee2fa2005d770bcea7"
readonly GAMES_PACK_SHA256="1d7728c29eea69b0396d298c7980374f9166e3aa54911afae167b1121080eb7a"

copy_games_pack() {
  fetch_palo
  build_par par-diablo31 203 12
  download "$ALTO_FILES_URL/disks/good/games.dsk" "$1" "$GAMES_PACK_SHA256"
}

insert_cards() {
  "$ROOT/make-bjfont" "$ROOT/cards.txt" "$WORK/bjfont"
  insert_in_diablo31 "$WORK/pack" "$WORK/bjfont" bjfont.
}

copy_games_pack "$WORK/pack"
insert_downloads "$WORK/pack" "$ROOT/blackjack-files"
insert_cards
deliver_pack "$WORK/pack" "$PACK_SHA256" "$PACK"
