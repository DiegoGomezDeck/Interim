#include "HostTurns.hpp"

#include "room/LaneMachines.hpp"


HostTurns::HostTurns(const std::vector<RoomLane>& lanes) :
  _lanes(lanes),
  _lock(),
  _turns()
{
}

RoomLock* HostTurns::lock() {
  return &_lock;
}

void HostTurns::start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock) {
  for (const RoomLane& lane : _lanes) {
    _turns.push_back(std::make_unique<LaneTurns>(lane, LaneMachines::of(lane, stepped), LaneMachines::of(lane, cycled), clock));
  }
}

void HostTurns::frame() {
  for (const std::unique_ptr<LaneTurns>& turns : _turns) {
    turns->step();
  }
}

void HostTurns::awaitSilence() {
  for (const std::unique_ptr<LaneTurns>& turns : _turns) {
    turns->awaitSilence();
  }
}

void HostTurns::stop() {
}
