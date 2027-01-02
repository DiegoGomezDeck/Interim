#include "TurnGuide_Emscripten.hpp"

#include "HelpText_Emscripten.hpp"
#include "RunCommand.hpp"
#include "help/HelpText.hpp"
#include "help/MoreCommands.hpp"

using emscripten::val;


static std::vector<RunCommand> commandsFrom(const val& list) {
  std::vector<RunCommand> commands;
  const int               count = list["length"].as<int>();
  for (int index = 0; index < count; index++) {
    commands.push_back(RunCommand(list[index]["label"].as<std::string>(), list[index]["text"].as<std::string>()));
  }
  return commands;
}


TurnGuide_Emscripten::TurnGuide_Emscripten() :
  TurnGuide_Emscripten("", val::object(), val::array(), val::array(), "")
{
}

TurnGuide_Emscripten::TurnGuide_Emscripten(const std::string& fragment, const val& sections, const val& labels, const val& commands, const std::string& snapshotFile) :
  _turns(HelpText_Emscripten::whole(fragment, sections).withoutDescription().startedFrom(snapshotFile).turns(emscripten::vecFromJSArray<std::string>(labels))),
  _moreCommands(moreCommandsOf(_turns.whole(), commands)),
  _cardCommands(moreCommandsOf(_turns.inTheCards(), commands)),
  _current(_turns.order())
{
}

std::vector<std::string> TurnGuide_Emscripten::moreCommandsOf(const std::string& told, const val& commands) {
  std::vector<std::string> more;
  const int                machines = commands["length"].as<int>();
  for (int machine = 0; machine < machines; machine++) {
    more.push_back(MoreCommands(commandsFrom(commands[machine]), (size_t) machine).missingIn(told));
  }
  return more;
}

std::string TurnGuide_Emscripten::room() const {
  return _turns.room();
}

std::string TurnGuide_Emscripten::moreCommands(int machine) const {
  return commandsOf(_moreCommands, machine);
}

std::string TurnGuide_Emscripten::cardCommands(int machine) const {
  return commandsOf(_cardCommands, machine);
}

std::string TurnGuide_Emscripten::commandsOf(const std::vector<std::string>& commands, int machine) {
  return machine < (int) commands.size() ? commands[(size_t) machine] : "";
}

void TurnGuide_Emscripten::goTo(int turn) {
  _current.goTo(turn);
}

bool TurnGuide_Emscripten::guides(int machine) const {
  return _current.of(machine).has_value();
}

int TurnGuide_Emscripten::turnOf(int machine) const {
  return _current.of(machine).value();
}

int TurnGuide_Emscripten::machineOf(int turn) const {
  return _turns.machineOf(turn);
}

std::string TurnGuide_Emscripten::titleOf(int turn) const {
  return _turns.titleOf(turn);
}

std::string TurnGuide_Emscripten::stepsOf(int turn) const {
  return _turns.stepsOf(turn);
}
