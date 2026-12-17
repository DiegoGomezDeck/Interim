#ifndef ClockFake_hpp
#define ClockFake_hpp

#include "progress/Clock.hpp"


class ClockFake : public Clock {
private:
  double _seconds = 0.0;

public:
  double seconds() const override {
    return _seconds;
  }

  void advance(double seconds) {
    _seconds += seconds;
  }
};


#endif
