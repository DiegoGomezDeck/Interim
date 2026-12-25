#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
SANDBOX="$(mktemp -d)"
MESSAGES="${SANDBOX}/messages.txt"
MAIL_FILE="${SANDBOX}/Messages.mail"

trap 'rm -rf "${SANDBOX}"' EXIT

mailFileOf() {
   printf "$1" > "${MESSAGES}"
   shift
   rm -f "${MAIL_FILE}"
   "${ROOT}/tools/laurel-mail-file" "${MESSAGES}" "${MAIL_FILE}" "$@"
}

bytes() {
   od -An -c "$@" 2>&1
}

mailFileOf '*start*\nSubject: one\n'
assertEquals "$(printf '*start*\r00037 00024 US \rSubject: one\r' | bytes)" "$(bytes "${MAIL_FILE}")" "laurel-mail-file stamps a message with its length, stamp included, and the length of the stamp, and ends its lines as the Alto does"

mailFileOf '*start*\nSubject: one\n*start*\nSubject: two\n\nText\n'
assertEquals "$(printf '*start*\r00037 00024 US \rSubject: one\r*start*\r00043 00024 US \rSubject: two\r\rText\r' | bytes)" "$(bytes "${MAIL_FILE}")" "laurel-mail-file stamps each message"

mailFileOf '*start*\nTube: {number}\n'
assertEquals "$(printf '*start*\r00039 00024 US \rTube: \001number\002\r' | bytes)" "$(bytes "${MAIL_FILE}")" "laurel-mail-file writes a name in braces as a field to fill in"

printf 'Push\t800\004C\r' > "${SANDBOX}/PUSH.R"
mailFileOf '*start*\nSubject: one\n*start*\nSubject: two\n\n' "${SANDBOX}/PUSH.R"
assertEquals "$(printf '*start*\r00037 00024 US \rSubject: one\r*start*\r00049 00024 US \rSubject: two\r\rPush\t800\004C\r' | bytes)" "$(bytes "${MAIL_FILE}")" "laurel-mail-file ends the last message with the Alto text of a file, as it is"

[ "${FAILURES}" -eq 0 ]
