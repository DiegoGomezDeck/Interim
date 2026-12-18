#ifndef NoClockStopObserver_hpp
#define NoClockStopObserver_hpp

#include "cpu/ClockStopObserver.hpp"
#include "cpu/Task.hpp"


class NoClockStopObserver : public ClockStopObserver {
public:
  void clockStopCoincidesWithMemoryWait(Task task, int address);

};


#endif
