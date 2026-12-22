#include "doctest.h"

#include "JavaScriptCore.hpp"
#include "TemporaryFolder.hpp"

#include <sys/stat.h>


namespace {
  std::string fakeJSC(const TemporaryFolder& folder) {
    const std::string jsc = folder.write("jsc", "#!/bin/sh\n"
                                                "case \"$2\" in\n"
                                                "  0) exit 0 ;;\n"
                                                "  checkSyntax*) file=$(echo \"$2\" | sed -e 's/^checkSyntax(\"//' -e 's/\")$//'); if grep -q broken \"$file\"; then echo \"Exception: SyntaxError: Unexpected identifier 'broken'\"; echo more; exit 3; fi ;;\n"
                                                "esac\n");
    chmod(jsc.c_str(), 0755);
    return jsc;
  }
}

TEST_CASE("JavaScriptCore is available when its jsc runs") {
  const TemporaryFolder folder;
  CHECK(JavaScriptCore(fakeJSC(folder)).isAvailable());
  CHECK_FALSE(JavaScriptCore("no-such-jsc-of-interim").isAvailable());
}

TEST_CASE("JavaScriptCore gives the first line jsc writes for each script that does not parse, and the start of the script") {
  const TemporaryFolder          folder;
  const std::vector<std::string> errors = JavaScriptCore(fakeJSC(folder)).syntaxErrors({ "const fine = 1;", "a broken \"script\"" });
  REQUIRE(errors.size() == 1);
  CHECK(errors[0] == "Exception: SyntaxError: Unexpected identifier 'broken' in \"a broken \\\"script\\\"\"");
}

TEST_CASE("JavaScriptCore runs the jsc JSC_EXECUTABLE names, or jsc") {
  CHECK(JavaScriptCore::fromTheEnvironment().executable() == (std::getenv("JSC_EXECUTABLE") == nullptr ? "jsc" : std::getenv("JSC_EXECUTABLE")));
}
