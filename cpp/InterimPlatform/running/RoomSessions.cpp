#include "RoomSessions.hpp"

#include <stdexcept>


RoomSessions::RoomSessions(const std::vector<RunSession*>& sessions) :
  _sessions(sessions)
{
}

std::vector<FocusableMachine*> RoomSessions::focusable() const {
  return machines<FocusableMachine>();
}

std::vector<SteppedMachine*> RoomSessions::stepped() const {
  return machines<SteppedMachine>();
}

std::vector<CycledMachine*> RoomSessions::cycled() const {
  return machines<CycledMachine>();
}

std::optional<int> RoomSessions::haltedOne() const {
  for (size_t index = 0; index < _sessions.size(); index++) {
    const InterimSession* session = _sessions[index]->session();
    if (session->isHalted() && !session->isOff()) {
      return (int) index;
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

RoomSnapshot RoomSessions::snapshot() const {
  std::vector<MachineSnapshot> machines;
  for (const RunSession* session : _sessions) {
    machines.push_back(session->snapshot());
  }
  return RoomSnapshot(machines);
}
