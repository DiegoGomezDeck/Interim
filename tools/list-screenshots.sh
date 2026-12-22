#!/bin/bash

set -euo pipefail

"$(dirname "${BASH_SOURCE[0]}")/list-restricted.sh" "$1" 'screenshots/*.png'
