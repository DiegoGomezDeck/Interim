#include "HelpText_Emscripten.hpp"

#include "RunCommand.hpp"
#include "help/HelpText.hpp"
#include "help/HelpTurns.hpp"
#include "help/MoreCommands.hpp"
#include "help/TurnOrder.hpp"

#include <map>
#include <vector>

using emscripten::val;


static HelpText wholeText(const std::string& fragment, const val& sections) {
  const HelpText                     text(fragment);
  std::map<std::string, std::string> contents;
  for (const std::string& name : text.sections()) {
    contents[name] = sections[name].as<std::string>();
  }
  return text.with(contents);
}

static std::vector<RunCommand> commandsFrom(const val& list) {
  std::vector<RunCommand> commands;
  const int               count = list["length"].as<int>();
  for (int index = 0; index < count; index++) {
    commands.push_back(RunCommand(list[index]["label"].as<std::string>(), list[index]["text"].as<std::string>()));
  }
  return commands;
}

static val objectOf(const HelpTurns& turns, int turn) {
  val object = val::object();
  object.set("machine", turns.machineOf(turn));
  object.set("title", turns.titleOf(turn));
  object.set("steps", turns.stepsOf(turn));
  return object;
}


val HelpText_Emscripten::sections(const std::string& fragment) {
  return val::array(HelpText(fragment).sections());
}

std::string HelpText_Emscripten::html(const std::string& fragment, const val& sections, const val& labels) {
  return wholeText(fragment, sections).html(emscripten::vecFromJSArray<std::string>(labels));
}

val HelpText_Emscripten::turns(const std::string& fragment, const val& sections, const val& labels, const val& commands, const std::string& snapshotFile) {
  const HelpTurns turns    = wholeText(fragment, sections).startedFrom(snapshotFile).turns(emscripten::vecFromJSArray<std::string>(labels));
  const int       machines = commands["length"].as<int>();
  val             list     = val::array();
  val             more     = val::array();
  for (int turn = 0; turn < turns.size(); turn++) {
    list.call<void>("push", objectOf(turns, turn));
  }
  for (int machine = 0; machine < machines; machine++) {
    more.call<void>("push", MoreCommands(commandsFrom(commands[machine]), (size_t) machine).missingIn(turns.whole()));
  }
  val help = val::object();
  help.set("room", turns.room());
  help.set("turns", list);
  help.set("moreCommands", more);
  return help;
}

int HelpText_Emscripten::turnOf(const val& machines, int machine, int current) {
  return TurnOrder(emscripten::vecFromJSArray<int>(machines)).turnOf(machine, current).value_or((int) NO_TURN);
}
