#ifndef RoomRunner_hpp
#define RoomRunner_hpp

#include "room/CycledMachine.hpp"
#include "room/RoomClock.hpp"
#include "room/RoomLock.hpp"
#include "room/SteppedMachine.hpp"

#include <vector>


class RoomRunner {
public:
  virtual ~RoomRunner() {
  }

  virtual RoomLock* lock() = 0;

  virtual void start(const std::vector<SteppedMachine*>& stepped, const std::vector<CycledMachine*>& cycled, RoomClock* clock) = 0;

  virtual void frame() = 0;

  virtual void awaitSilence() = 0;

  virtual void stop() = 0;

};


#endif
