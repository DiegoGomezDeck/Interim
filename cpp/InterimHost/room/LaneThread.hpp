#ifndef LaneThread_hpp
#define LaneThread_hpp

#include "RoomLane.hpp"
#include "room/AltoThreads.hpp"
#include "room/CycledMachine.hpp"
#include "room/FrameTimer.hpp"
#include "room/FrameTimers.hpp"
#include "room/LaneLock.hpp"
#include "room/LaneTurns.hpp"
#include "room/RoomClock.hpp"
#include "room/SteppedMachine.hpp"

#include <memory>
#include <vector>


class LaneThread {
private:
  AltoThreads                       _altoThreads;
  LaneTurns                         _turns;
  LaneLock* const                   _lock;
  const std::unique_ptr<FrameTimer> _timer;

  void step();

public:
  LaneThread(const RoomLane& lane, const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock, LaneLock* lock, FrameTimers* timers);

  LaneThread(const LaneThread&) = delete;

  LaneThread& operator=(const LaneThread&) = delete;

  void start();

  void awaitSilence();

  void stop();

};


#endif
