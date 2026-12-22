#ifndef RunClockFake_hpp
#define RunClockFake_hpp

#include "running/RunClock.hpp"


class RunClockFake : public RunClock {
private:
  double _nowMillis = 0;

public:
  double nowMillis() override {
    return _nowMillis;
  }

  void waitMillis(int millis) override {
    _nowMillis += millis;
  }

};


#endif
