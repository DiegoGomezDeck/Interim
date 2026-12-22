#ifndef LaneThread_iOS_hpp
#define LaneThread_iOS_hpp

#include "RoomLane.hpp"
#include "room/CycledMachine.hpp"
#include "room/LaneTurns.hpp"
#include "room/SteppedMachine.hpp"
#include "session/MillisClock.hpp"

#include <dispatch/dispatch.h>
#include <mutex>
#include <vector>


class LaneThread_iOS {
private:
  LaneTurns               _turns;
  std::mutex* const       _mutex;
  const dispatch_queue_t  _queue;
  const dispatch_source_t _timer;

  void step();

public:
  LaneThread_iOS(const RoomLane& lane, const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, MillisClock* clock, std::mutex* mutex, int framesPerSecond);

  LaneThread_iOS(const LaneThread_iOS&) = delete;

  LaneThread_iOS& operator=(const LaneThread_iOS&) = delete;

  void start();

  void stop();

};


#endif
