#!/bin/bash

set -euo pipefail

version="$1"
stamped="$2"

inCheckout() {
   git -C "$(dirname "${version}")" "$@" 2> /dev/null
}

changes() {
   inCheckout diff --quiet HEAD || echo ", changed"
}

build() {
   if inCheckout rev-parse -q --verify HEAD > /dev/null; then
      echo " ($(inCheckout log -1 --format=%cs), $(inCheckout rev-parse --short=8 HEAD)$(changes))"
   fi
}

mkdir -p "$(dirname "${stamped}")"
echo "$(cat "${version}")$(build)" > "${stamped}"
