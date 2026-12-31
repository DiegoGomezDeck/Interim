#ifndef FrameTimers_iOS_hpp
#define FrameTimers_iOS_hpp

#include "room/FrameTimers.hpp"


class FrameTimers_iOS : public FrameTimers {
private:
  static const int FRAMES_PER_SECOND = 60;

public:
  std::unique_ptr<FrameTimer> timerOf(const std::function<void()>& frame) override;

  void raiseThisThread() override;

};


#endif
