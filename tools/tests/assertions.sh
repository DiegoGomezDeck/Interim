FAILURES=0

report() {
   local passed="$1" test="$2" detail="${3:-}"
   if [ "${passed}" == "yes" ]; then
      echo "ok: ${test}"
   else
      echo "FAILED: ${test}"
      [ -z "${detail}" ] || sed -e 's/^/   /' <<< "${detail}"
      FAILURES=$((FAILURES + 1))
   fi
}

passes() {
   if "$@"; then echo yes; else echo no; fi
}

assertEquals() {
   local expected="$1" actual="$2" test="$3"
   report "$(passes [ "${actual}" == "${expected}" ])" "${test}" "expected: ${expected}
actual:   ${actual}"
}

assertContains() {
   local text="$1" expected="$2" test="$3"
   report "$(passes grep -qxF -e "${expected}" <<< "${text}")" "${test}" "expected the line \"${expected}\" in: ${text}"
}

assertFails() {
   local status="$1" test="$2"
   report "$(passes [ "${status}" -ne 0 ])" "${test}" "expected a failure, got status ${status}"
}

assertNothingFound() {
   local found="$1" test="$2"
   report "$(passes [ -z "${found}" ])" "${test}" "$(head -5 <<< "${found}")"
}

assertMissing() {
   local file="$1" test="$2"
   report "$(passes [ ! -e "${file}" ])" "${test}" "expected no ${file}"
}
