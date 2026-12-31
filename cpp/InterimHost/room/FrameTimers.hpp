#ifndef FrameTimers_hpp
#define FrameTimers_hpp

#include "room/FrameTimer.hpp"

#include <functional>
#include <memory>


class FrameTimers {
public:
  virtual ~FrameTimers() {
  }

  virtual std::unique_ptr<FrameTimer> timerOf(const std::function<void()>& frame) = 0;

  virtual void raiseThisThread() = 0;

};


#endif
