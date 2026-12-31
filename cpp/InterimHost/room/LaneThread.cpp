#include "LaneThread.hpp"

#include <mutex>


LaneThread::LaneThread(const RoomLane& lane, const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock, LaneLock* lock, FrameTimers* timers) :
  _altoThreads(AltoThreads::countFor(lane.size()), [timers]() {
    timers->raiseThisThread();
  }),
  _turns(lane, stepped, cycled, clock),
  _lock(lock),
  _timer(timers->timerOf([this]() {
    step();
  }))
{
  _turns.giveTurnsWith(&_altoThreads);
}

void LaneThread::step() {
  const std::lock_guard<LaneLock> locked(*_lock);
  _turns.step();
}

void LaneThread::start() {
  _timer->start();
}

void LaneThread::awaitSilence() {
  _turns.awaitSilence();
}

void LaneThread::stop() {
  _timer->stop();
}
