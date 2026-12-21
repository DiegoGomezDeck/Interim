#ifndef LaneThread_iOS_hpp
#define LaneThread_iOS_hpp

#include "room/MachineTurns.hpp"
#include "room/SteppedMachine.hpp"

#include <dispatch/dispatch.h>
#include <mutex>
#include <vector>


class LaneThread_iOS {
private:
  MachineTurns            _turns;
  std::mutex* const       _mutex;
  const dispatch_queue_t  _queue;
  const dispatch_source_t _timer;

  void step();

public:
  LaneThread_iOS(const std::vector<SteppedMachine*>& machines, std::mutex* mutex, int framesPerSecond);

  LaneThread_iOS(const LaneThread_iOS&) = delete;

  LaneThread_iOS& operator=(const LaneThread_iOS&) = delete;

  void start();

  void stop();

};


#endif
