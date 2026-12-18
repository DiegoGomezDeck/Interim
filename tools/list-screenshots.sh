#!/bin/bash

set -euo pipefail

restricted="$1"
names=()
for screenshot in "${restricted}"/screenshots/*.png; do
   if [ -e "${screenshot}" ]; then
      names+=("\"screenshots/$(basename "${screenshot}")\"")
   fi
done
(IFS=,; echo "[${names[*]:-}]")
