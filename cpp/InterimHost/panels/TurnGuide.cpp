#include "TurnGuide.hpp"

#include <stdexcept>


const std::string TurnGuide::COMMANDS = "class=\"moreCommands\"";

TurnGuide::TurnGuide(const RunFolder* help, const Room& room, const std::string& demo) :
  _page(help),
  _room(room),
  _demo(demo),
  _turns(turnsOfTheRoom()),
  _current(0)
{
}

HelpTurns TurnGuide::turnsOfTheRoom() const {
  try {
    return _page.turnsOf(_room, _demo);
  }
  catch (const std::runtime_error&) {
    return HelpTurns("", {});
  }
}

bool TurnGuide::hasSeveralAltos() const {
  return _room.size() > 1;
}

bool TurnGuide::has(int turn) const {
  return turn >= 0 && turn < _turns.size();
}

bool TurnGuide::guides(int machine) const {
  return hasSeveralAltos() && turnFrom(0, machine).has_value();
}

int TurnGuide::current() const {
  return _current;
}

int TurnGuide::machineOf(int turn) const {
  return _turns.machineOf(turn);
}

void TurnGuide::goTo(int turn) {
  _current = turn;
}

std::optional<int> TurnGuide::turnFrom(int first, int machine) const {
  for (int turn = first; turn < _turns.size(); turn++) {
    if (machineOf(turn) == machine) {
      return turn;
    }
  }
  return std::nullopt;
}

int TurnGuide::turnOf(int machine) const {
  const std::optional<int> next = turnFrom(_current, machine);
  return next.has_value() ? *next : turnFrom(0, machine).value();
}

std::string TurnGuide::title(int machine) const {
  return "Turn " + std::to_string(turnOf(machine) + 1) + " of " + std::to_string(_turns.size());
}

std::string TurnGuide::steps(int machine) const {
  return _page.stepsOf(_room, _demo, turnOf(machine));
}

std::string TurnGuide::moreCommands(int machine) const {
  if (!hasSeveralAltos()) {
    return "";
  }
  try {
    const std::string page = _page.moreCommandsOf(_room, _demo, machine);
    return page.find(COMMANDS) == std::string::npos ? "" : page;
  }
  catch (const std::runtime_error&) {
    return "";
  }
}
