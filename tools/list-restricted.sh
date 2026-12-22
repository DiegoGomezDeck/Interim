#!/bin/bash

set -euo pipefail

restricted="$1"
pattern="$2"
names=()
for file in "${restricted}"/${pattern}; do
   if [ -e "${file}" ]; then
      names+=("\"${file#"${restricted}/"}\"")
   fi
done
(IFS=,; echo "[${names[*]:-}]")
