#ifndef RunClock_hpp
#define RunClock_hpp

#include "session/MillisClock.hpp"


class RunClock : public MillisClock {
public:
  virtual ~RunClock() {
  }

  virtual void waitMillis(int millis) = 0;

};


#endif
