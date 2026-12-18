#ifndef CycleClockFake_hpp
#define CycleClockFake_hpp

#include "timing/CycleClock.hpp"


class CycleClockFake : public CycleClock {
private:
  long long _cycles = 0;

public:
  long long cycles() const override {
    return _cycles;
  }

  void advance(long long cycles) {
    _cycles += cycles;
  }
};


#endif
