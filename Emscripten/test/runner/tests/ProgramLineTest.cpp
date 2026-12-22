#include "doctest.h"

#include "ProgramLine.hpp"


TEST_CASE("ProgramLine reads a PASS or FAIL line a test program logs as a check: its name before the first (got, what it got in the last") {
  const ProgramLine line("FAIL draws (got a) the frame (got 3)");
  CHECK(line.isCheck());
  CHECK_FALSE(line.passed());
  CHECK(line.name() == "draws");
  CHECK(line.got() == "3");
  CHECK(ProgramLine("PASS keys reach the Alto (got [1,2])").passed());
  CHECK(ProgramLine("PASS keys reach the Alto (got [1,2])").name() == "keys reach the Alto");
}

TEST_CASE("ProgramLine takes a line with no (got as its own name and what it got") {
  CHECK(ProgramLine("PASS done").name() == "done");
  CHECK(ProgramLine("PASS done").got() == "PASS done");
}

TEST_CASE("ProgramLine is no check for any other line") {
  CHECK_FALSE(ProgramLine("DONE display-test").isCheck());
  CHECK_FALSE(ProgramLine("PASSED").isCheck());
}
