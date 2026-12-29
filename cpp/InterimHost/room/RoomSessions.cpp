#include "RoomSessions.hpp"

#include "SharedConversions.hpp"

#include <stdexcept>


RoomSessions::RoomSessions(const std::vector<InterimSession*>& sessions) :
  _sessions(sessions)
{
}

std::vector<FocusableMachine*> RoomSessions::focusable() const {
  std::vector<FocusableMachine*> machines;
  for (InterimSession* session : _sessions) {
    machines.push_back(session);
  }
  return machines;
}

std::vector<SteppedMachine*> RoomSessions::stepped() const {
  std::vector<SteppedMachine*> machines;
  for (InterimSession* session : _sessions) {
    machines.push_back(session);
  }
  return machines;
}

std::vector<CycledMachine*> RoomSessions::cycled() const {
  std::vector<CycledMachine*> machines;
  for (InterimSession* session : _sessions) {
    machines.push_back(session);
  }
  return machines;
}

std::optional<int> RoomSessions::haltedOne() const {
  for (size_t index = 0; index < _sessions.size(); index++) {
    const InterimSession* session = _sessions[index];
    if (session->isHalted() && !session->isOff()) {
      return SharedConversions::toInt(index);
    }
  }
  return std::nullopt;
}

void RoomSessions::requireNoneHalted(const Room& room) const {
  const std::optional<int> halted = haltedOne();
  if (halted.has_value()) {
    throw std::runtime_error(room.machine(*halted).label() + " has halted");
  }
}
