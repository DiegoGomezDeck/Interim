#ifndef ClockStopObserver_hpp
#define ClockStopObserver_hpp

#include "microcode/Task.hpp"


class ClockStopObserver {
public:
  virtual ~ClockStopObserver() {
  }

  virtual void clockStopCoincidesWithMemoryWait(Task task, int address) = 0;

};


#endif
