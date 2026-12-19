#!/bin/bash

set -euo pipefail

source "$(dirname "${BASH_SOURCE[0]}")/tools/tasks.sh"

runAcceptanceTests "${1:-release}"
