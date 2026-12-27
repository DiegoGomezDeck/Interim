#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
PROJECT="${ROOT}/iOS/Interim.xcodeproj/project.pbxproj"
LINKED_BY_UIKIT="CoreGraphics Foundation QuartzCore UIKit XCTest"

importedFrameworks() {
   grep -rhoE '^#import <[A-Za-z]+/' "$1" | sed -e 's/^#import <//' -e 's|/$||' | sort -u | while read -r framework; do
      case " ${LINKED_BY_UIKIT} dispatch objc " in
         *" ${framework} "*) ;;
         *) echo "${framework}" ;;
      esac
   done
}

configurationsOf() {
   awk -v bundle="PRODUCT_BUNDLE_IDENTIFIER = $1;" '
      /isa = XCBuildConfiguration;/ { block = "" }
      { block = block $0 " " }
      /^\t\t};$/ { if (index(block, bundle)) print block; block = "" }
   ' "${PROJECT}" | tr '\t' ' ' | tr -s ' '
}

assertLinksItsFrameworks() {
   local folder="$1" bundle="$2" framework
   assertEquals "2" "$(configurationsOf "${bundle}" | wc -l | tr -d ' ')" "${bundle} has its Debug and its Release configurations"
   for framework in $(importedFrameworks "${ROOT}/iOS/${folder}"); do
      assertEquals "2" "$(configurationsOf "${bundle}" | grep -c -e "\"-framework\", ${framework}," || true)" \
         "${bundle}, Debug and Release, links ${framework}, whose header iOS/${folder} imports"
   done
}

assertLinksItsFrameworks Interim com.consultar.interim.iOS
assertLinksItsFrameworks InterimTests com.consultar.interim.iOSTests

[ "${FAILURES}" -eq 0 ]
