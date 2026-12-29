#include "LaneThreads.hpp"

#include "room/LaneMachines.hpp"


LaneThreads::LaneThreads(const std::vector<RoomLane>& lanes, FrameTimers* timers) :
  _lanes(lanes),
  _timers(timers),
  _locks((int) lanes.size()),
  _threads()
{
}

RoomLock* LaneThreads::lock() {
  return &_locks;
}

void LaneThreads::start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock) {
  for (int lane = 0; lane < (int) _lanes.size(); lane++) {
    const RoomLane& roomLane = _lanes.at((size_t) lane);
    _threads.push_back(std::make_unique<LaneThread>(roomLane, LaneMachines::stepped(roomLane, stepped), LaneMachines::cycled(roomLane, cycled), clock, _locks.lane(lane), _timers));
  }
  for (const std::unique_ptr<LaneThread>& thread : _threads) {
    thread->start();
  }
}

void LaneThreads::frame() {
}

void LaneThreads::awaitSilence() {
  for (const std::unique_ptr<LaneThread>& thread : _threads) {
    thread->awaitSilence();
  }
}

void LaneThreads::stop() {
  for (const std::unique_ptr<LaneThread>& thread : _threads) {
    thread->stop();
  }
}
