#import "LaneThreads_iOS.hpp"


LaneThreads_iOS::LaneThreads_iOS(const std::vector<RoomLane>& lanes, int framesPerSecond) :
  _lanes(lanes),
  _locks((int) lanes.size()),
  _framesPerSecond(framesPerSecond),
  _threads()
{
}

std::vector<SteppedMachine*> LaneThreads_iOS::machinesOf(const RoomLane& lane, const std::vector<SteppedMachine*>& machines) {
  std::vector<SteppedMachine*> laneMachines;
  for (int index = 0; index < lane.size(); index++) {
    laneMachines.push_back(machines.at((size_t) lane.machine(index)));
  }
  return laneMachines;
}

RoomLock* LaneThreads_iOS::lock() {
  return &_locks;
}

void LaneThreads_iOS::start(const std::vector<SteppedMachine*>& machines) {
  for (int lane = 0; lane < (int) _lanes.size(); lane++) {
    _threads.push_back(std::make_unique<LaneThread_iOS>(machinesOf(_lanes.at((size_t) lane), machines), _locks.lane(lane), _framesPerSecond));
  }
  for (const std::unique_ptr<LaneThread_iOS>& thread : _threads) {
    thread->start();
  }
}

void LaneThreads_iOS::frame() {
}

void LaneThreads_iOS::stop() {
  for (const std::unique_ptr<LaneThread_iOS>& thread : _threads) {
    thread->stop();
  }
}
