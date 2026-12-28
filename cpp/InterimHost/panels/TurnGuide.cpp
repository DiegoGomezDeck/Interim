#include "TurnGuide.hpp"

#include <stdexcept>


const std::string TurnGuide::COMMANDS = "class=\"moreCommands\"";

TurnGuide::TurnGuide(const RunFolder* help, const Room& room, const std::string& demo) :
  TurnGuide(help, room, demo, "")
{
}

TurnGuide::TurnGuide(const RunFolder* help, const Room& room, const std::string& demo, const std::string& snapshotFile) :
  _page(help, snapshotFile),
  _room(room),
  _demo(demo),
  _turns(turnsOfTheRoom()),
  _order(_turns.order()),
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
  return hasSeveralAltos() && _order.turnOf(machine, _current).has_value();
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

int TurnGuide::turnOf(int machine) const {
  return _order.turnOf(machine, _current).value();
}

std::string TurnGuide::title(int machine) const {
  return _turns.titleOf(turnOf(machine));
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
