#import "HostTurns_iOS.hpp"

#import "room/LaneMachines.hpp"


HostTurns_iOS::HostTurns_iOS(const std::vector<RoomLane>& lanes) :
  _lanes(lanes),
  _lock(),
  _turns()
{
}

RoomLock* HostTurns_iOS::lock() {
  return &_lock;
}

void HostTurns_iOS::start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, MillisClock* clock) {
  for (const RoomLane& lane : _lanes) {
    _turns.push_back(std::make_unique<LaneTurns>(lane, LaneMachines::of(lane, stepped), LaneMachines::of(lane, cycled), clock));
  }
}

void HostTurns_iOS::frame() {
  for (const std::unique_ptr<LaneTurns>& turns : _turns) {
    turns->step();
  }
}

void HostTurns_iOS::awaitSilence() {
  for (const std::unique_ptr<LaneTurns>& turns : _turns) {
    turns->awaitSilence();
  }
}

void HostTurns_iOS::stop() {
}
