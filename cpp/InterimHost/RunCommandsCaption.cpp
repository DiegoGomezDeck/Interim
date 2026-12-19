#include "RunCommandsCaption.hpp"


static const std::string TITLE = "Type";

std::string RunCommandsCaption::title() {
  return TITLE;
}

std::string RunCommandsCaption::detail(const std::vector<RunCommand>& commands) {
  return isMenu(commands) ? std::to_string(commands.size()) + " commands" : commands.at(0).text();
}

bool RunCommandsCaption::isMenu(const std::vector<RunCommand>& commands) {
  return commands.size() > 1;
}
