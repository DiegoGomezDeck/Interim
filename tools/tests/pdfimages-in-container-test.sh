#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${TESTS_HOME}/assertions.sh"
PDFIMAGES_HOME="${TESTS_HOME}/../pdfimages-in-container"
FAKES="$(mktemp -d)"

trap 'rm -rf "${FAKES}"' EXIT

installFakeContainerRuntime() {
   mkdir -p "${FAKES}/bin" "${FAKES}/container/bin" "${FAKES}/container/tmp"
   cat > "${FAKES}/bin/docker" <<SCRIPT
#!/bin/bash
echo "docker \$1" >> "${FAKES}/commands"
[ "\$1" != "\${FAILING_COMMAND:-}" ] || exit 1
if [ "\$1" == "build" ]; then
   cat > "${FAKES}/built-dockerfile"
   echo "sha256:0123"
   exit 0
fi
while [ "\$1" != "interim-pdfimages" ]; do shift; done
shift
export PATH="${FAKES}/container/bin:/usr/bin:/bin" TMPDIR="${FAKES}/container/tmp"
exec "\$@"
SCRIPT
   cat > "${FAKES}/container/bin/pdfimages" <<SCRIPT
#!/bin/bash
[ "\$(cat "\$1")" == "two sheets" ] || exit 1
echo "first" > "\$2-000.pbm"
echo "second" > "\$2-001.pbm"
SCRIPT
   chmod +x "${FAKES}/bin/docker" "${FAKES}/container/bin/pdfimages"
}

runPdfimages() {
   status=0
   rm -rf "${FAKES}/commands" "${FAKES}/print"
   mkdir -p "${FAKES}/print"
   printf '%s' "$1" > "${FAKES}/print/sheets.pdf"
   output="$(PATH="${FAKES}/bin:/usr/bin:/bin" CONTAINER_RUNTIME=docker \
      "${PDFIMAGES_HOME}/pdfimages" "${FAKES}/print/sheets.pdf" "${FAKES}/print/sheet" 2>&1)" || status=$?
}

installFakeContainerRuntime

runPdfimages "two sheets"
assertEquals "0" "${status}" "pdfimages in the container ends well when the one in the image does"
assertEquals "" "${output}" "pdfimages in the container prints nothing of its own"
assertEquals "first second" "$(cat "${FAKES}/print/sheet-000.pbm" "${FAKES}/print/sheet-001.pbm" 2> /dev/null | tr '\n' ' ' | sed -e 's/ $//')" \
   "pdfimages in the container leaves the images where the one of poppler does, at the prefix it is given"
assertEquals "docker build
docker run" "$(cat "${FAKES}/commands" 2> /dev/null)" \
   "pdfimages in the container builds its image before it runs it"
assertEquals "$(cat "${PDFIMAGES_HOME}/Dockerfile" 2> /dev/null || echo "a Dockerfile")" "$(cat "${FAKES}/built-dockerfile" 2> /dev/null)" \
   "pdfimages in the container builds its image from its Dockerfile"

runPdfimages "not a PDF"
assertFails "${status}" "pdfimages in the container fails when the one in the image fails"

FAILING_COMMAND=build runPdfimages "two sheets"
assertFails "${status}" "pdfimages in the container fails when its image cannot be built"

[ "${FAILURES}" -eq 0 ]
