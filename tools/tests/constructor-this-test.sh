#!/bin/bash

set -euo pipefail

TESTS_HOME="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "${TESTS_HOME}/../.." && pwd)"
FAILURES=0

report() {
   local found="$1" test="$2"
   if [ -z "${found}" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      echo "${found}" | head -5 | sed -e 's/^/   /'
      FAILURES=$((FAILURES + 1))
   fi
}

thisInConstructors() {
   local file
   for file in "$@"; do
      awk -v file="${file#"${ROOT}/"}" '
         function opens(line) { return gsub(/\{/, "{", line) }
         function closes(line) { return gsub(/\}/, "}", line) }
         /^class [A-Za-z_][A-Za-z0-9_]*/ { split($2, name, /[^A-Za-z0-9_]/); class = name[1] }
         !inside && match($0, /^[A-Za-z_][A-Za-z0-9_]*::[A-Za-z_][A-Za-z0-9_]*\(/) {
            split(substr($0, RSTART, RLENGTH - 1), parts, "::")
            if (parts[1] == parts[2]) { inside = 1; depth = 0; opened = 0 }
         }
         !inside && class != "" && $0 ~ ("^[ \t]+(explicit[ \t]+)?" class "\\(") { inside = 1; depth = 0; opened = 0 }
         inside {
            if ($0 ~ /(^|[^A-Za-z0-9_])this([^A-Za-z0-9_]|$)/) { print file ":" FNR ":" $0 }
            depth += opens($0) - closes($0)
            if (opens($0) > 0) { opened = 1 }
            if ((opened && depth == 0) || (!opened && $0 ~ /;[ \t]*$/)) { inside = 0 }
         }
      ' "${file}"
   done
}

convertedSources() {
   git -C "${ROOT}" ls-files -- 'cpp/Interim/*.cpp' 'cpp/Interim/*.hpp' 'cpp/InterimShared/*.cpp' 'cpp/InterimShared/*.hpp' | sed -e "s|^|${ROOT}/|"
}

report "$(thisInConstructors $(convertedSources))" \
   "no constructor of cpp/Interim or cpp/InterimShared uses this, which javac -Xlint:all -Werror rejects as a this-escape in the Java SDK Babel converts them to"

[ "${FAILURES}" -eq 0 ]
