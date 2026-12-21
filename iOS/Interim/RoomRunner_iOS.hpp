#ifndef RoomRunner_iOS_hpp
#define RoomRunner_iOS_hpp

#include "room/RoomLock.hpp"
#include "room/SteppedMachine.hpp"

#include <vector>


class RoomRunner_iOS {
public:
  virtual ~RoomRunner_iOS() {
  }

  virtual RoomLock* lock() = 0;

  virtual void start(const std::vector<SteppedMachine*>& machines) = 0;

  virtual void frame() = 0;

  virtual void stop() = 0;

};


#endif
