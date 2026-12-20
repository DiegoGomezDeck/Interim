#include "doctest.h"

#include "panels/MarkedText.hpp"

#include <ostream>
#include <vector>


static std::ostream& operator<<(std::ostream& stream, const MarkedRun& run) {
  return stream << (run.isCode() ? "code " : "plain ") << "\"" << run.text() << "\"";
}

static std::ostream& operator<<(std::ostream& stream, const std::vector<MarkedRun>& runs) {
  for (const MarkedRun& run : runs) {
    stream << run << " ";
  }
  return stream;
}

TEST_CASE("MarkedText has no run for no text") {
  CHECK(MarkedText::runsOf("").empty());
}

TEST_CASE("MarkedText reads a text with no backticks as one plain run") {
  CHECK(MarkedText::runsOf("Boots the Executive.") == std::vector<MarkedRun>{ MarkedRun("Boots the Executive.", false) });
}

TEST_CASE("MarkedText reads the text between backticks as a command, in a run of code, which the web pages show in monospace") {
  const std::vector<MarkedRun> runs = {
    MarkedRun("Type ", false),
    MarkedRun("Pinball", true),
    MarkedRun(" and RETURN.", false)
  };
  CHECK(MarkedText::runsOf("Type `Pinball` and RETURN.") == runs);
}

TEST_CASE("MarkedText leaves out the empty runs around commands at either end or side by side") {
  const std::vector<MarkedRun> runs = {
    MarkedRun("ls", true),
    MarkedRun("dir", true)
  };
  CHECK(MarkedText::runsOf("`ls``dir`") == runs);
}

TEST_CASE("MarkedText reads the text after a backtick that is not closed as a command, as the web's split does") {
  const std::vector<MarkedRun> runs = {
    MarkedRun("Type ", false),
    MarkedRun("Bravo", true)
  };
  CHECK(MarkedText::runsOf("Type `Bravo") == runs);
}
