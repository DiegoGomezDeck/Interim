#!/usr/bin/env bash

set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

if grep -n '^ ' "${ROOT}"/patches/*.patch; then
   echo "FAILED: the patches quote lines of PARC that they do not change"
   exit 1
fi
echo "ok: the patches quote only the lines of PARC that they change"
