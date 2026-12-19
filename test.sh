#!/bin/bash

set -euo pipefail

source "$(dirname "${BASH_SOURCE[0]}")/tools/tasks.sh"

runUnitTests "${1:-debug}"
