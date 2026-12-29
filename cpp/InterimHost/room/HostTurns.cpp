#include "HostTurns.hpp"

#include "room/LaneMachines.hpp"


HostTurns::HostTurns(const std::vector<RoomLane>& lanes) :
  _lanes(lanes),
  _lock(),
  _turns()
{
}

HostTurns::~HostTurns() {
  for (LaneTurns* const turns : _turns) {
    delete turns;
  }
}

RoomLock* HostTurns::lock() {
  return &_lock;
}

void HostTurns::start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock) {
  for (const RoomLane& lane : _lanes) {
    _turns.push_back(new LaneTurns(lane, LaneMachines::stepped(lane, stepped), LaneMachines::cycled(lane, cycled), clock));
  }
}

void HostTurns::frame() {
  for (LaneTurns* const turns : _turns) {
    turns->step();
  }
}

void HostTurns::awaitSilence() {
  for (LaneTurns* const turns : _turns) {
    turns->awaitSilence();
  }
}

void HostTurns::stop() {
}
