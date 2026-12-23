#import "LaneThreads_iOS.hpp"

#import "room/LaneMachines.hpp"


LaneThreads_iOS::LaneThreads_iOS(const std::vector<RoomLane>& lanes, int framesPerSecond) :
  _lanes(lanes),
  _locks((int) lanes.size()),
  _framesPerSecond(framesPerSecond),
  _threads()
{
}

RoomLock* LaneThreads_iOS::lock() {
  return &_locks;
}

void LaneThreads_iOS::start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, MillisClock* clock) {
  for (int lane = 0; lane < (int) _lanes.size(); lane++) {
    const RoomLane& roomLane = _lanes.at((size_t) lane);
    _threads.push_back(std::make_unique<LaneThread_iOS>(roomLane, LaneMachines::of(roomLane, stepped), LaneMachines::of(roomLane, cycled), clock, _locks.lane(lane), _framesPerSecond));
  }
  for (const std::unique_ptr<LaneThread_iOS>& thread : _threads) {
    thread->start();
  }
}

void LaneThreads_iOS::frame() {
}

void LaneThreads_iOS::awaitSilence() {
  for (const std::unique_ptr<LaneThread_iOS>& thread : _threads) {
    thread->awaitSilence();
  }
}

void LaneThreads_iOS::stop() {
  for (const std::unique_ptr<LaneThread_iOS>& thread : _threads) {
    thread->stop();
  }
}
