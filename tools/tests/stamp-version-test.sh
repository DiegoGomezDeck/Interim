#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAKES="$(mktemp -d)"

trap 'rm -rf "${FAKES}"' EXIT

CHECKOUT="${FAKES}/checkout"
VERSION="${CHECKOUT}/version.html"
STAMPED="${FAKES}/app/help/shared/version.html"

inCheckout() {
   GIT_COMMITTER_DATE="2026-12-26T10:00:00Z" git -C "${CHECKOUT}" -c user.name=Ada -c user.email=ada@example.com "$@"
}

stampedVersion() {
   "${ROOT}/tools/stamp-version.sh" "${VERSION}" "${STAMPED}"
   cat "${STAMPED}"
}

mkdir -p "${CHECKOUT}"
echo "Version 1.0" > "${VERSION}"
export GIT_CEILING_DIRECTORIES="${FAKES}"
assertEquals "Version 1.0" "$(stampedVersion)" \
   "stamp-version.sh leaves the version as it is in a folder that is no git checkout"

inCheckout init -q
inCheckout add version.html
inCheckout commit -q -m "First"
COMMIT="$(inCheckout rev-parse --short=8 HEAD)"
assertEquals "Version 1.0 (2026-12-26, ${COMMIT})" "$(stampedVersion)" \
   "stamp-version.sh adds the day and the commit of the checkout"

echo "notes" > "${CHECKOUT}/notes"
assertEquals "Version 1.0 (2026-12-26, ${COMMIT})" "$(stampedVersion)" \
   "stamp-version.sh takes a file that git does not follow for no change"

echo "Version 1.1" > "${VERSION}"
assertEquals "Version 1.1 (2026-12-26, ${COMMIT}, changed)" "$(stampedVersion)" \
   "stamp-version.sh says that the files built were not those of the commit"

assertEquals "Version $(sed -n 's/^.*MARKETING_VERSION = \(.*\);$/\1/p' "${ROOT}/iOS/Interim.xcodeproj/project.pbxproj" | sort -u)" "$(cat "${ROOT}/resources/help/shared/version.html")" \
   "the version that both apps show is that of the iOS project"

[ "${FAILURES}" -eq 0 ]
