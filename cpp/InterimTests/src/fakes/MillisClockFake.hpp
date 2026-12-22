#ifndef MillisClockFake_hpp
#define MillisClockFake_hpp

#include "session/MillisClock.hpp"


class MillisClockFake : public MillisClock {
private:
  double _nowMillis;

public:
  MillisClockFake() :
    _nowMillis(0)
  {
  }

  void setNowMillis(double nowMillis) {
    _nowMillis = nowMillis;
  }

  double nowMillis() override {
    return _nowMillis;
  }

};


#endif
