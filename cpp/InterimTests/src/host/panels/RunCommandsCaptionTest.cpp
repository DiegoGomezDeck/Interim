#include "doctest.h"

#include "RunCommand.hpp"
#include "panels/RunCommandsCaption.hpp"

#include <vector>


static const std::vector<RunCommand> ONE_COMMAND    = { RunCommand("Start Smalltalk-76", "resume xmsmall.boot") };
static const std::vector<RunCommand> THREE_COMMANDS = { RunCommand("Answer the date", "12/18 1200"), RunCommand("Load the microcode and boot again", "@a"),
                                                        RunCommand("Start Animation Smalltalk", "resume asmall.sv") };

TEST_CASE("RunCommandsCaption titles the button of a run's commands Type") {
  CHECK(RunCommandsCaption::title() == "Type");
}

TEST_CASE("RunCommandsCaption details the button of one command with the text it types") {
  CHECK(RunCommandsCaption::detail(ONE_COMMAND) == "resume xmsmall.boot");
}

TEST_CASE("RunCommandsCaption details the button of several commands with how many there are to choose from") {
  CHECK(RunCommandsCaption::detail(THREE_COMMANDS) == "3 commands");
}

TEST_CASE("RunCommandsCaption types one command at once and offers several as a menu to choose one from") {
  CHECK_FALSE(RunCommandsCaption::isMenu(ONE_COMMAND));
  CHECK(RunCommandsCaption::isMenu(THREE_COMMANDS));
}
