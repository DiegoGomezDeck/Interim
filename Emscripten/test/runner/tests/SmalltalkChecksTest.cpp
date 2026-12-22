#include "doctest.h"

#include "JSON.hpp"
#include "SmalltalkChecks.hpp"


namespace {
  JSON altoThat(bool showsTheExecutive, bool runsToTheEnd, bool showsSmalltalk80) {
    return JSON::object({ { "smalltalk80", showsSmalltalk80 }, { "executive", showsTheExecutive }, { "ended", runsToTheEnd } });
  }
}

TEST_CASE("SmalltalkChecks says that an Alto does not run Smalltalk-80 when it runs from the Executive to the end without showing it") {
  CHECK(SmalltalkChecks::doesNotRunSmalltalk80(altoThat(true, true, false)));
  CHECK_FALSE(SmalltalkChecks::doesNotRunSmalltalk80(altoThat(true, true, true)));
}

TEST_CASE("SmalltalkChecks does not say that an Alto does not run Smalltalk-80 when it never shows the Executive or does not run to the end") {
  CHECK_FALSE(SmalltalkChecks::doesNotRunSmalltalk80(altoThat(false, true, false)));
  CHECK_FALSE(SmalltalkChecks::doesNotRunSmalltalk80(altoThat(true, false, false)));
  CHECK_FALSE(SmalltalkChecks::doesNotRunSmalltalk80(JSON()));
}
