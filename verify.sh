#!/bin/bash

set -euo pipefail

source "$(dirname "${BASH_SOURCE[0]}")/tools/tasks.sh"

runToolsTests
runTests debug
runTests release
convertToJava
failIfJavaIsNotFormatted
compileJava
failIfSdkIsStale
