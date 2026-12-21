#include "doctest.h"

#include "panels/MarkedRun.hpp"


static const bool LIT   = true;
static const bool UNLIT = false;

TEST_CASE("MarkedRun marks a lamp's word as a lamp, lit or unlit, and not as code, as the activity panel shows its lights") {
  const MarkedRun lit   = MarkedRun::lamp("read", LIT);
  const MarkedRun unlit = MarkedRun::lamp("read", UNLIT);
  CHECK(lit.text() == "read");
  CHECK(lit.isLamp());
  CHECK(lit.isLit());
  CHECK_FALSE(lit.isCode());
  CHECK(unlit.isLamp());
  CHECK_FALSE(unlit.isLit());
  CHECK_FALSE(unlit.isCode());
}

TEST_CASE("MarkedRun tells a lit lamp from an unlit one and from a plain run of the same word") {
  CHECK_FALSE(MarkedRun::lamp("seek", LIT) == MarkedRun::lamp("seek", UNLIT));
  CHECK_FALSE(MarkedRun::lamp("seek", UNLIT) == MarkedRun("seek", false));
  CHECK(MarkedRun::lamp("seek", LIT) == MarkedRun::lamp("seek", LIT));
}

TEST_CASE("MarkedRun marks neither a plain run nor a command as a lamp") {
  CHECK_FALSE(MarkedRun("Type ", false).isLamp());
  CHECK_FALSE(MarkedRun("Bravo", true).isLamp());
  CHECK_FALSE(MarkedRun("Bravo", true).isLit());
}
