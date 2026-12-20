#include "doctest.h"

#include "RunCommand.hpp"


TEST_CASE("RunCommand keeps its label and the text it types") {
  const RunCommand command("Start Smalltalk-76", "resume xmsmall.boot");
  CHECK(command.label() == "Start Smalltalk-76");
  CHECK(command.text() == "resume xmsmall.boot");
}

TEST_CASE("RunCommand types its text and then RETURN, a carriage return the pasted text turns into the Alto's RETURN key") {
  CHECK(RunCommand("Start Smalltalk-76", "resume xmsmall.boot").typed() == "resume xmsmall.boot\r");
}
