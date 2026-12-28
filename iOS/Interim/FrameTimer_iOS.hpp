#ifndef FrameTimer_iOS_hpp
#define FrameTimer_iOS_hpp

#include "room/FrameTimer.hpp"

#include <dispatch/dispatch.h>
#include <functional>


class FrameTimer_iOS : public FrameTimer {
private:
  const std::function<void()> _frame;
  const dispatch_queue_t      _queue;
  const dispatch_source_t     _timer;

public:
  FrameTimer_iOS(const std::function<void()>& frame, int framesPerSecond);

  FrameTimer_iOS(const FrameTimer_iOS&) = delete;

  FrameTimer_iOS& operator=(const FrameTimer_iOS&) = delete;

  void start() override;

  void stop() override;

};


#endif
