#include "RunCommandsJSON.hpp"

#include "SharedConversions.hpp"

#include <stdexcept>


const std::string RunCommandsJSON::COMMANDS = "commands";
const std::string RunCommandsJSON::LABEL    = "label";
const std::string RunCommandsJSON::TEXT     = "text";

bool RunCommandsJSON::areIn(const FlatJSONObject& object) {
  return object.has(COMMANDS);
}

std::vector<RunCommand> RunCommandsJSON::read(const std::string& owner, const std::string& whose, const FlatJSONObject& object) {
  std::vector<RunCommand> commands;
  if (!areIn(object)) {
    return commands;
  }
  if (!object.isList(COMMANDS)) {
    throw std::invalid_argument(owner + " says " + whose + COMMANDS + " " + object.said(COMMANDS) + ": it is a list of commands, each with a label and a text");
  }
  const std::vector<FlatJSONObject>& listed = object.list(COMMANDS);
  for (int index = 0; index < SharedConversions::toInt(listed.size()); index++) {
    commands.push_back(command(owner, whose, listed[SharedConversions::toIndex(index)], index));
  }
  return commands;
}

RunCommand RunCommandsJSON::command(const std::string& owner, const std::string& whose, const FlatJSONObject& command, int index) {
  if (!command.hasText(LABEL) || !command.hasText(TEXT)) {
    throw std::invalid_argument(owner + " has " + whose + "command " + std::to_string(index + 1) + " without a label or a text: a command has both, as strings");
  }
  return RunCommand(command.text(LABEL), command.text(TEXT));
}
