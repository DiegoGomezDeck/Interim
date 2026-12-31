#ifndef FrameTimersFake_hpp
#define FrameTimersFake_hpp

#include "room/FrameTimer.hpp"
#include "room/FrameTimers.hpp"

#include <atomic>
#include <functional>
#include <memory>
#include <vector>


class FrameTimersFake : public FrameTimers {
private:
  struct Frames {
    std::function<void()> frame;
    bool                  isRunning;
  };

  class Timer : public FrameTimer {
  private:
    const std::shared_ptr<Frames> _frames;

  public:
    explicit Timer(const std::shared_ptr<Frames>& frames) :
      _frames(frames)
    {
    }

    void start() override {
      _frames->isRunning = true;
    }

    void stop() override {
      _frames->isRunning = false;
    }

  };

  std::vector<std::shared_ptr<Frames>> _timers;
  std::atomic<int>                     _raisedThreads;

public:
  FrameTimersFake() :
    _timers(),
    _raisedThreads(0)
  {
  }

  void raiseThisThread() override {
    _raisedThreads++;
  }

  int raisedThreads() const {
    return _raisedThreads;
  }

  std::unique_ptr<FrameTimer> timerOf(const std::function<void()>& frame) override {
    _timers.push_back(std::make_shared<Frames>(Frames{ frame, false }));
    return std::make_unique<Timer>(_timers.back());
  }

  int size() const {
    return (int) _timers.size();
  }

  void fire(int timer) const {
    const std::shared_ptr<Frames>& frames = _timers.at((size_t) timer);
    if (frames->isRunning) {
      frames->frame();
    }
  }

};


#endif
