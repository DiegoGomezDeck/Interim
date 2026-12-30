convertToJava() {
   "${ROOT}/java/InterimBabel/convert.sh" || return
   formatJava "${SDK_SOURCES}"
}

formatJava() {
   if [ $# -eq 0 ] || { [ "$1" == "--check" ] && [ $# -eq 1 ]; }; then
      "${BROWNIELIBS_HOME}/scripts/format-java.sh" "$@" "${HANDWRITTEN_JAVA_SOURCES}"
   else
      "${BROWNIELIBS_HOME}/scripts/format-java.sh" "$@"
   fi
}

failIfJavaIsNotFormatted() {
   formatJava --check
}

compileJava() {
   rm -rf "${SDK_CLASSES}"
   mkdir -p "${SDK_CLASSES}"
   javac -encoding UTF-8 -Xlint:all -Werror -d "${SDK_CLASSES}" $(find "${SDK_SOURCES}" "${SDK_SOURCES_BY_HAND}" -name '*.java') || return
   echo "Java SDK compiled into ${SDK_CLASSES}"
}

failIfSdkIsStale() {
   if [ -n "$(git -C "${ROOT}" status --porcelain -- java/InterimSDK)" ]; then
      git -C "${ROOT}" status --short -- java/InterimSDK
      echo "Java SDK changed after conversion: review and commit it."
      return 1
   fi
   echo "Java SDK is up to date."
}

failIfConvertedSourcesAreNotCommitted() {
   local uncommitted
   uncommitted="$(git -C "${ROOT}" status --porcelain -- cpp/Interim cpp/InterimShared cpp/InterimHost)" || return
   if [ -n "${uncommitted}" ]; then
      echo "${uncommitted}"
      echo "The Java SDK comes from this C++, which is not committed: commit it or put it aside, then run ./update-java-sdk.sh again."
      return 1
   fi
}

updateJavaSdk() {
   failIfConvertedSourcesAreNotCommitted \
      && convertToJava \
      && compileJava \
      && commitRegeneratedJava \
      && git -C "${ROOT}" push
}

commitRegeneratedJava() {
   retryWhileIndexIsLocked git -C "${ROOT}" add java/InterimSDK || return
   if git -C "${ROOT}" diff --cached --quiet -- java/InterimSDK; then
      echo "The Java SDK did not change: no commit for it."
   else
      retryWhileIndexIsLocked git -C "${ROOT}" commit -m "Regenerate the Java SDK" -- java/InterimSDK
   fi
}
