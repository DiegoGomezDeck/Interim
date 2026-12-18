#!/bin/bash

set -euo pipefail

runs="$1"
names=()
for run in "${runs}"/*.json; do
   if [ -e "${run}" ] && [ "$(basename "${run}")" != "index.json" ]; then
      names+=("\"$(basename "${run}")\"")
   fi
done
(IFS=,; echo "[${names[*]:-}]")
